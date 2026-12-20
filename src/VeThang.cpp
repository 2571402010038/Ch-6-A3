// Người phụ trách: Bùi Kim Huệ
#include "VeThang.h"

#include <stdexcept>
#include <utility>

#include "LoiBaiXe.h"

VeThang::VeThang(std::string maVe, std::unique_ptr<PhuongTien> xe, const ThoiGian& ngayDangKy,
                 int soThang)
    : VeLuot(std::move(maVe), std::move(xe)), ngayDangKy_(ngayDangKy), hetHan_(ngayDangKy), soThang_(soThang) {
    if (soThang < 1 || soThang > 12) throw std::invalid_argument("Số tháng đăng ký phải từ 1 đến 12");
    hetHan_ = ngayDangKy.congNgay(30 * soThang);
}

long long VeThang::phiDangKy() const { return xe_->giaVeThang() * soThang_; }

std::string VeThang::loaiVe() const { return "Vé tháng"; }

// Còn hạn: miễn phí. Hết hạn trong lúc đang gửi: tính như vé lượt.
long long VeThang::tinhPhi(const BangGia& bangGia, const ThoiGian& ra) const {
    if (conHieuLuc(ra)) return 0;
    return VeLuot::tinhPhi(bangGia, ra);
}

bool VeThang::conHieuLuc(const ThoiGian& luc) const { return !(luc < ngayDangKy_) && !(hetHan_ < luc); }

bool VeThang::dungLaiNhieuLan() const { return true; }

void VeThang::kiemTraDuocVao(const ThoiGian& vao) const {
    VeLuot::kiemTraDuocVao(vao);  // vé đang dùng? (daDung_ của vé tháng luôn false)
    if (vao < ngayDangKy_) {
        throw LoiBaiXe("Vé tháng " + maVe_ + " chưa có hiệu lực (bắt đầu " + ngayDangKy_.chuoi() + ")");
    }
    if (hetHan_ < vao) {
        throw LoiBaiXe("Vé tháng " + maVe_ + " đã hết hạn ngày " + hetHan_.chuoiNgay() +
                       ". Vui lòng đăng ký lại hoặc gửi theo lượt");
    }
}

// Bỏ qua VeLuot::ketThucGui() (nó sẽ đánh dấu "đã dùng") vì vé tháng được dùng lại nhiều lần.
void VeThang::ketThucGui() { Ve::ketThucGui(); }

std::string VeThang::thongTin() const {
    return Ve::thongTin() + " | hết hạn " + hetHan_.chuoiNgay();
}
