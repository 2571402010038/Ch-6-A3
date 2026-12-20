// Người phụ trách: Trần Trung Hiếu
#include "BaiXe.h"

#include <iomanip>
#include <ostream>
#include <sstream>
#include <utility>

#include "BangGiaTheoGio.h"
#include "DinhDang.h"
#include "LoiBaiXe.h"
#include "VeLuot.h"
#include "VeThang.h"

BaiXe::BaiXe(int tongSoO)
    : choDo_(tongSoO), bangGia_(std::make_unique<BangGiaTheoGio>()), demVeLuot_(0), demVeThang_(0) {}

std::string BaiXe::taoMaVe(const std::string& tienTo, int so) {
    std::ostringstream os;
    os << tienTo << std::setfill('0') << std::setw(4) << so;
    return os.str();
}

Ve* BaiXe::timVeNoiBo(const std::string& maVe) {
    for (const auto& ve : dsVe_) {
        if (ve->maVe() == maVe) return ve.get();
    }
    return nullptr;
}

const Ve* BaiXe::timVe(const std::string& maVe) const {
    for (const auto& ve : dsVe_) {
        if (ve->maVe() == maVe) return ve.get();
    }
    return nullptr;
}

void BaiXe::kiemTraBienSoChuaVao(const std::string& bienSo) const {
    for (const auto& ve : dsVe_) {
        if (ve->dangGui() && ve->xe().bienSo() == bienSo) {
            throw LoiBaiXe("Xe biển số " + bienSo + " đang ở trong bãi (vé " + ve->maVe() + ")");
        }
    }
}

std::string BaiXe::xeVaoVeLuot(std::unique_ptr<PhuongTien> xe, const ThoiGian& vao) {
    if (!xe) throw LoiBaiXe("Thiếu thông tin phương tiện");
    kiemTraBienSoChuaVao(xe->bienSo());

    const std::string maVe = taoMaVe("VL", demVeLuot_ + 1);
    auto ve = std::make_unique<VeLuot>(maVe, std::move(xe));
    ve->kiemTraDuocVao(vao);
    choDo_.chiemCho(ve->xe(), maVe);  // ném LoiBaiXe nếu hết chỗ: lúc đó chưa thay đổi gì
    ve->batDauGui(vao);
    ++demVeLuot_;
    dsVe_.push_back(std::move(ve));
    return maVe;
}

void BaiXe::xeVaoVeThang(const std::string& maVe, const std::string& bienSo, const ThoiGian& vao) {
    Ve* ve = timVeNoiBo(maVe);
    if (ve == nullptr) throw LoiBaiXe("Không tìm thấy vé " + maVe);
    if (!ve->dungLaiNhieuLan()) throw LoiBaiXe("Vé " + maVe + " không phải vé tháng");
    if (ve->xe().bienSo() != bienSo) {
        throw LoiBaiXe("Biển số " + bienSo + " không khớp với vé " + maVe);
    }
    kiemTraBienSoChuaVao(bienSo);
    ve->kiemTraDuocVao(vao);       // hết hạn, chưa hiệu lực, đang dùng...
    choDo_.chiemCho(ve->xe(), maVe);
    ve->batDauGui(vao);
}

KetQuaRa BaiXe::xeRa(const std::string& maVe, const std::string& bienSo, const ThoiGian& ra) {
    Ve* ve = timVeNoiBo(maVe);
    if (ve == nullptr) throw LoiBaiXe("Không tìm thấy vé " + maVe);
    // Đối chiếu theo mã vé: biển số khai báo phải khớp biển số ghi trên vé.
    if (ve->xe().bienSo() != bienSo) {
        throw LoiBaiXe("Biển số " + bienSo + " không khớp với vé " + maVe + " - từ chối cho xe ra");
    }
    if (!ve->dangGui()) {
        throw LoiBaiXe("Vé " + maVe + " không ở trạng thái đang gửi (xe chưa vào hoặc đã ra)");
    }
    if (ra < ve->gioVao()) {
        throw LoiBaiXe("Giờ ra (" + ra.chuoi() + ") sớm hơn giờ vào (" + ve->gioVao().chuoi() + ")");
    }

    KetQuaRa kq;  // tính xong mọi thứ trước khi thay đổi trạng thái
    kq.maVe = maVe;
    kq.bienSo = bienSo;
    kq.loaiXe = ve->xe().tenLoai();
    kq.loaiVe = ve->loaiVe();
    kq.tenBangGia = bangGia_->ten();
    kq.vao = ve->gioVao();
    kq.ra = ra;
    kq.phutGui = ra - ve->gioVao();
    kq.phi = ve->tinhPhi(*bangGia_, ra);  // đa hình: VeLuot/VeThang, XeMay/XeDien/XeOTo tự tính

    BanGhiLuot ghi;
    ghi.maVe = kq.maVe;
    ghi.bienSo = kq.bienSo;
    ghi.loaiXe = kq.loaiXe;
    ghi.loaiVe = kq.loaiVe;
    ghi.vao = kq.vao;
    ghi.ra = kq.ra;
    ghi.soO = ve->xe().kichThuocChiem();
    ghi.phi = kq.phi;

    choDo_.traCho(maVe);
    ve->ketThucGui();
    thongKe_.ghiLuot(ghi);
    thongKe_.ghiDoanhThu(ra, kq.phi);
    return kq;
}

KetQuaDangKyVeThang BaiXe::dangKyVeThang(std::unique_ptr<PhuongTien> xe, const ThoiGian& ngay, int soThang) {
    if (!xe) throw LoiBaiXe("Thiếu thông tin phương tiện");
    for (const auto& v : dsVe_) {
        if (v->dungLaiNhieuLan() && v->conHieuLuc(ngay) && v->xe().bienSo() == xe->bienSo()) {
            throw LoiBaiXe("Xe biển số " + xe->bienSo() + " đã có vé tháng còn hiệu lực (vé " + v->maVe() + ")");
        }
    }
    const std::string maVe = taoMaVe("VT", demVeThang_ + 1);
    auto ve = std::make_unique<VeThang>(maVe, std::move(xe), ngay, soThang);
    KetQuaDangKyVeThang kq;
    kq.maVe = maVe;
    kq.phi = ve->phiDangKy();
    kq.hetHan = ve->hetHan();
    thongKe_.ghiDoanhThu(ngay, kq.phi);  // phí đăng ký vé tháng tính vào doanh thu ngày đăng ký
    ++demVeThang_;
    dsVe_.push_back(std::move(ve));
    return kq;
}

void BaiXe::doiBangGia(std::unique_ptr<BangGia> bangGiaMoi) {
    if (!bangGiaMoi) throw LoiBaiXe("Bảng giá không hợp lệ");
    bangGia_ = std::move(bangGiaMoi);
}

std::vector<const Ve*> BaiXe::veDangGui() const {
    std::vector<const Ve*> kq;
    for (const auto& ve : dsVe_) {
        if (ve->dangGui()) kq.push_back(ve.get());
    }
    return kq;
}

void BaiXe::inSoDo(std::ostream& os) const {
    choDo_.inSoDo(os);
    const std::vector<const Ve*> dsGui = veDangGui();
    os << "\nXE ĐANG GỬI (" << dsGui.size() << "):\n";
    if (dsGui.empty()) os << "  (không có xe nào)\n";
    for (const Ve* ve : dsGui) {
        os << "  " << ve->thongTin() << " | ô số " << choDo_.oBatDau(ve->maVe()) << "\n";
    }
}
