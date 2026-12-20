// Người phụ trách: Quách Trà My - Báo cáo: mục 3.5 (Menu và kiểm tra dữ liệu nhập)
//
// Đáp ứng 4 quy định của đề:
//   1. Menu lặp đến khi chọn 0. Thoát.
//   2. Nhập chữ / nhập ngoài phạm vi / nhập rỗng không làm chương trình dừng (InputHelper đọc cả dòng bằng getline).
//   3. Mỗi lựa chọn là một hàm riêng (chucNangXeVao, chucNangXeRa, ...), main chỉ điều phối.
//   4. Lỗi nghiệp vụ (LoiBaiXe) được báo rõ ràng rồi quay lại menu.
#include <cstdio>
#include <iostream>
#include <memory>
#include <string>

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

#include "BaiXe.h"
#include "BangGiaBacThang.h"
#include "BangGiaTheoGio.h"
#include "BangGiaTheoLuot.h"
#include "DinhDang.h"
#include "DuLieuMau.h"
#include "InputHelper.h"
#include "LoiBaiXe.h"
#include "PhuongTienFactory.h"

namespace {

// ---------- Hàm đọc dữ liệu dùng chung ----------

bool phanTichThoiGian(const std::string& s, ThoiGian& kq) {
    int d = 0, m = 0, y = 0, h = 0, p = 0, n = 0;
    if (std::sscanf(s.c_str(), "%d/%d/%d %d:%d%n", &d, &m, &y, &h, &p, &n) == 5 &&
        static_cast<std::size_t>(n) == s.size() && ThoiGian::hopLe(y, m, d, h, p)) {
        kq = ThoiGian(y, m, d, h, p);
        return true;
    }
    return false;
}

bool phanTichNgay(const std::string& s, ThoiGian& kq) {
    int d = 0, m = 0, y = 0, n = 0;
    if (std::sscanf(s.c_str(), "%d/%d/%d%n", &d, &m, &y, &n) == 3 && static_cast<std::size_t>(n) == s.size() &&
        ThoiGian::hopLe(y, m, d, 0, 0)) {
        kq = ThoiGian(y, m, d, 0, 0);
        return true;
    }
    return false;
}

ThoiGian docThoiGian(const std::string& nhan) {
    std::cout << nhan << "\n  1. Dùng giờ hiện tại của máy\n  2. Nhập giờ thủ công (mô phỏng)\n";
    if (InputHelper::docSoNguyen("Chọn (1-2): ", 1, 2) == 1) {
        const ThoiGian bayGio = ThoiGian::bayGio();
        std::cout << "  -> " << bayGio << "\n";
        return bayGio;
    }
    while (true) {
        const std::string s = InputHelper::docChuoiKhongRong("Nhập giờ dạng dd/mm/yyyy hh:mm (VD 18/12/2026 08:30): ");
        ThoiGian kq;
        if (phanTichThoiGian(s, kq)) return kq;
        std::cout << "[LỖI] \"" << s << "\" không phải thời gian hợp lệ (năm 2000-2100). Vui lòng nhập lại.\n";
    }
}

ThoiGian docNgay() {
    std::cout << "Chọn ngày:\n  1. Hôm nay\n  2. Nhập ngày thủ công\n";
    if (InputHelper::docSoNguyen("Chọn (1-2): ", 1, 2) == 1) {
        const ThoiGian bayGio = ThoiGian::bayGio();
        const ThoiGian homNay(bayGio.nam(), bayGio.thang(), bayGio.ngay());
        std::cout << "  -> " << homNay.chuoiNgay() << "\n";
        return homNay;
    }
    while (true) {
        const std::string s = InputHelper::docChuoiKhongRong("Nhập ngày dạng dd/mm/yyyy (VD 18/12/2026): ");
        ThoiGian kq;
        if (phanTichNgay(s, kq)) return kq;
        std::cout << "[LỖI] \"" << s << "\" không phải ngày hợp lệ (năm 2000-2100). Vui lòng nhập lại.\n";
    }
}

LoaiXe docLoaiXe() {
    std::cout << "Loại xe:\n  1. Xe đạp điện\n  2. Xe máy\n  3. Ô tô\n";
    return static_cast<LoaiXe>(InputHelper::docSoNguyen("Chọn (1-3): ", 1, 3));
}

// Cho phép gõ AUTO để sinh biển số giả hợp lệ.
std::string docBienSoMoi(LoaiXe loai) {
    while (true) {
        const std::string s = PhuongTienFactory::chuanHoaBienSo(
            InputHelper::docChuoiKhongRong("Nhập biển số (VD 30A-123.45 / 29B1-123.45; gõ AUTO để sinh biển số giả): "));
        if (s == "AUTO") {
            const std::string giaLap = PhuongTienFactory::sinhBienSoGia(loai);
            std::cout << "  -> Biển số giả được sinh: " << giaLap << "\n";
            return giaLap;
        }
        if (PhuongTienFactory::hopLeBienSo(s)) return s;
        std::cout << "[LỖI] Biển số \"" << s << "\" sai định dạng (VD đúng: 30A-123.45 hoặc 29B1-123.45).\n";
    }
}

std::string docBienSoCoSan() {
    return PhuongTienFactory::chuanHoaBienSo(InputHelper::docChuoiKhongRong("Nhập biển số xe: "));
}

std::string docMaVe() { return InputHelper::inHoa(InputHelper::docChuoiKhongRong("Nhập mã vé (VD VL0001, VT0001): ")); }

// ---------- Các chức năng của menu (mỗi chức năng một hàm) ----------

void hienMenu(const BaiXe& bai) {
    std::cout << "\n==================== QUẢN LÝ BÃI ĐỖ XE (Chủ đề 6) ====================\n";
    std::cout << "Bảng giá: " << bai.bangGia().moTa() << "\n";
    std::cout << "Chỗ trống: " << bai.choDo().soOTrong() << "/" << bai.choDo().tongSoO() << " ô\n";
    std::cout << "  1. Xe vào\n"
              << "  2. Xe ra và tính phí\n"
              << "  3. Đăng ký vé tháng\n"
              << "  4. Xem sơ đồ chỗ đỗ\n"
              << "  5. Đổi bảng giá\n"
              << "  6. Thống kê doanh thu\n"
              << "  0. Thoát\n";
}

void chucNangXeVao(BaiXe& bai) {
    std::cout << "\n--- XE VÀO ---\nHình thức gửi:\n  1. Vé lượt (cấp vé mới)\n  2. Vé tháng (đã đăng ký)\n";
    const int hinhThuc = InputHelper::docSoNguyen("Chọn (1-2): ", 1, 2);
    if (hinhThuc == 1) {
        const LoaiXe loai = docLoaiXe();
        const std::string bienSo = docBienSoMoi(loai);
        std::unique_ptr<PhuongTien> xe = PhuongTienFactory::tao(loai, bienSo);
        const ThoiGian vao = docThoiGian("Thời điểm xe vào:");
        const std::string maVe = bai.xeVaoVeLuot(std::move(xe), vao);
        const Ve* ve = bai.timVe(maVe);
        std::cout << "[OK] Đã cấp vé: " << ve->thongTin() << "\n     Xe đỗ từ ô số " << bai.choDo().oBatDau(maVe)
                  << ", chiếm " << ve->xe().kichThuocChiem() << " ô.\n";
    } else {
        const std::string maVe = docMaVe();
        const std::string bienSo = docBienSoCoSan();
        const ThoiGian vao = docThoiGian("Thời điểm xe vào:");
        bai.xeVaoVeThang(maVe, bienSo, vao);
        const Ve* ve = bai.timVe(maVe);
        std::cout << "[OK] Xe vào bằng vé tháng: " << ve->thongTin() << "\n     Xe đỗ từ ô số "
                  << bai.choDo().oBatDau(maVe) << ", chiếm " << ve->xe().kichThuocChiem() << " ô.\n";
    }
}

void inHoaDon(const KetQuaRa& kq) {
    std::cout << "\n---------------- HÓA ĐƠN GỬI XE ----------------\n"
              << "Mã vé      : " << kq.maVe << " (" << kq.loaiVe << ")\n"
              << "Biển số    : " << kq.bienSo << " - " << kq.loaiXe << "\n"
              << "Giờ vào    : " << kq.vao << "\n"
              << "Giờ ra     : " << kq.ra << "\n"
              << "Thời gian  : " << kq.phutGui / 60 << " giờ " << kq.phutGui % 60 << " phút\n"
              << "Bảng giá   : " << kq.tenBangGia << "\n"
              << "PHÍ PHẢI TRẢ: " << dinhDangTien(kq.phi) << "\n"
              << "------------------------------------------------\n";
}

void chucNangXeRa(BaiXe& bai) {
    std::cout << "\n--- XE RA VÀ TÍNH PHÍ ---\n";
    const std::string maVe = docMaVe();
    const std::string bienSo = docBienSoCoSan();
    const ThoiGian ra = docThoiGian("Thời điểm xe ra:");
    inHoaDon(bai.xeRa(maVe, bienSo, ra));
}

void chucNangDangKyVeThang(BaiXe& bai) {
    std::cout << "\n--- ĐĂNG KÝ VÉ THÁNG ---\n";
    const LoaiXe loai = docLoaiXe();
    const std::string bienSo = docBienSoMoi(loai);
    std::unique_ptr<PhuongTien> xe = PhuongTienFactory::tao(loai, bienSo);
    const int soThang = InputHelper::docSoNguyen("Số tháng đăng ký (1-12): ", 1, 12);
    const ThoiGian ngay = docThoiGian("Ngày bắt đầu hiệu lực:");
    const KetQuaDangKyVeThang kq = bai.dangKyVeThang(std::move(xe), ngay, soThang);
    std::cout << "[OK] Đã đăng ký vé tháng " << kq.maVe << " cho xe " << bienSo << "\n     Phí đăng ký: "
              << dinhDangTien(kq.phi) << ", hiệu lực đến " << kq.hetHan << "\n";
}

void chucNangXemSoDo(const BaiXe& bai) {
    std::cout << "\n--- SƠ ĐỒ CHỖ ĐỖ ---\n";
    bai.inSoDo(std::cout);
}

void chucNangDoiBangGia(BaiXe& bai) {
    std::cout << "\n--- ĐỔI BẢNG GIÁ ---\nHiện tại: " << bai.bangGia().moTa()
              << "\n  1. Theo giờ\n  2. Theo lượt\n  3. Bậc thang (giờ đầu đắt hơn)\n  0. Hủy\n";
    const int chon = InputHelper::docSoNguyen("Chọn (0-3): ", 0, 3);
    std::unique_ptr<BangGia> moi;
    if (chon == 1) {
        moi = std::make_unique<BangGiaTheoGio>(InputHelper::docSoNguyen("Giá mỗi giờ (đồng, 1-1000000): ", 1, 1000000));
    } else if (chon == 2) {
        moi = std::make_unique<BangGiaTheoLuot>(InputHelper::docSoNguyen("Giá mỗi lượt (đồng, 1-1000000): ", 1, 1000000));
    } else if (chon == 3) {
        const int dau = InputHelper::docSoNguyen("Giá giờ đầu (đồng, 1-1000000): ", 1, 1000000);
        const int sau = InputHelper::docSoNguyen("Giá mỗi giờ tiếp theo (đồng, 1-1000000): ", 1, 1000000);
        moi = std::make_unique<BangGiaBacThang>(dau, sau);  // ném invalid_argument nếu giờ đầu rẻ hơn giờ sau
    } else {
        std::cout << "Đã hủy, giữ nguyên bảng giá.\n";
        return;
    }
    bai.doiBangGia(std::move(moi));
    std::cout << "[OK] Đã đổi sang: " << bai.bangGia().moTa() << "\n";
}

void chucNangThongKe(const BaiXe& bai) {
    while (true) {
        std::cout << "\n--- THỐNG KÊ ---\n  1. Doanh thu theo ngày\n  2. Mức độ sử dụng bãi theo giờ\n  0. Quay lại menu chính\n";
        const int chon = InputHelper::docSoNguyen("Chọn (0-2): ", 0, 2);
        if (chon == 0) return;
        if (chon == 1) {
            bai.thongKe().inDoanhThuTheoNgay(std::cout);
        } else {
            const ThoiGian ngay = docNgay();
            bai.thongKe().inMatDoTheoGio(std::cout, ngay, bai.choDo().tongSoO());
        }
    }
}

void chayChuongTrinh(bool napMau) {
    BaiXe bai(40);
    if (napMau) {
        napDuLieuMau(bai);
        std::cout << "Đã nạp dữ liệu mẫu (biển số giả). Chạy với tham số --trong để bắt đầu bãi rỗng.\n";
    }
    while (true) {
        hienMenu(bai);
        const int chon = InputHelper::docSoNguyen("Chọn chức năng (0-6): ", 0, 6);
        if (chon == 0) {
            std::cout << "Tạm biệt!\n";
            return;
        }
        try {
            switch (chon) {
                case 1: chucNangXeVao(bai); break;
                case 2: chucNangXeRa(bai); break;
                case 3: chucNangDangKyVeThang(bai); break;
                case 4: chucNangXemSoDo(bai); break;
                case 5: chucNangDoiBangGia(bai); break;
                case 6: chucNangThongKe(bai); break;
                default: break;
            }
        } catch (const LoiBaiXe& loi) {
            std::cout << "[LỖI NGHIỆP VỤ] " << loi.what() << "\n";
        } catch (const std::invalid_argument& loi) {
            std::cout << "[LỖI DỮ LIỆU] " << loi.what() << "\n";
        }
    }
}

}  // namespace

int main(int argc, char* argv[]) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);  // hiển thị đúng tiếng Việt trong cmd/PowerShell
#endif
    bool napMau = true;
    for (int i = 1; i < argc; ++i) {
        if (std::string(argv[i]) == "--trong") napMau = false;
    }
    try {
        chayChuongTrinh(napMau);
    } catch (const HetDuLieuNhap&) {
        std::cout << "\n[!] Không còn dữ liệu nhập. Chương trình kết thúc.\n";
    }
    return 0;
}
