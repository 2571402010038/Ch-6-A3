// Người phụ trách: Nguyễn Gia Bảo - Báo cáo: Chương 4 (Kiểm thử và kết quả)
//
// Chương trình kiểm thử tự động cho phần logic (không cần gõ phím). Chạy:  make test
// Mỗi dòng in ra có dạng:  KTxx | Chức năng | Mô tả ca | ĐẠT / KHÔNG ĐẠT
// Các ca về nhập liệu qua menu (nhập chữ, nhập rỗng...) được kiểm thử bằng tệp trong tests/kich_ban/.
#include <cmath>
#include <functional>
#include <iostream>
#include <memory>
#include <string>

#include "BaiXe.h"
#include "BangGiaBacThang.h"
#include "BangGiaTheoGio.h"
#include "BangGiaTheoLuot.h"
#include "ChoDo.h"
#include "DinhDang.h"
#include "InputHelper.h"
#include "LoiBaiXe.h"
#include "PhuongTienFactory.h"
#include "ThoiGian.h"
#include "VeThang.h"
#include "XeMay.h"

namespace {

int g_tong = 0;
int g_dat = 0;

void ghi(const std::string& ma, const std::string& chucNang, const std::string& moTa, bool dat) {
    ++g_tong;
    if (dat) ++g_dat;
    std::cout << ma << " | " << chucNang << " | " << moTa << " | " << (dat ? "ĐẠT" : "KHÔNG ĐẠT") << "\n";
}

bool nemLoiBaiXe(const std::function<void()>& f) {
    try {
        f();
    } catch (const LoiBaiXe&) {
        return true;
    } catch (...) {
        return false;
    }
    return false;
}

bool nemInvalid(const std::function<void()>& f) {
    try {
        f();
    } catch (const std::invalid_argument&) {
        return true;
    } catch (...) {
        return false;
    }
    return false;
}

std::unique_ptr<PhuongTien> xe(LoaiXe loai, const std::string& bienSo) { return PhuongTienFactory::tao(loai, bienSo); }

bool gan(double a, double b) { return std::fabs(a - b) < 0.01; }

}  // namespace

int main() {
    // ---------------- ThoiGian ----------------
    ghi("KT01", "ThoiGian", "Năm nhuận: 29/02/2024 và 29/02/2000 hợp lệ; 29/02/2025 và 29/02/2100 không hợp lệ",
        ThoiGian::hopLe(2024, 2, 29, 0, 0) && ThoiGian::hopLe(2000, 2, 29, 0, 0) &&
            !ThoiGian::hopLe(2025, 2, 29, 0, 0) && !ThoiGian::hopLe(2100, 2, 29, 0, 0));
    ghi("KT02", "ThoiGian", "operator-: 01/03/2024 - 28/02/2024 = 2880 phút (nhuận); năm 2025 = 1440 phút",
        (ThoiGian(2024, 3, 1) - ThoiGian(2024, 2, 28)) == 2880 && (ThoiGian(2025, 3, 1) - ThoiGian(2025, 2, 28)) == 1440);
    ghi("KT03", "ThoiGian", "operator<: 18/12/2026 23:59 < 19/12/2026 00:00; hai thời điểm bằng nhau thì không <",
        ThoiGian(2026, 12, 18, 23, 59) < ThoiGian(2026, 12, 19, 0, 0) &&
            !(ThoiGian(2026, 12, 18, 8, 0) < ThoiGian(2026, 12, 18, 8, 0)) &&
            ThoiGian(2026, 12, 18, 8, 0) == ThoiGian(2026, 12, 18, 8, 0));
    ghi("KT04", "ThoiGian", "Cộng 45 phút vào 31/12/2026 23:30 qua nửa đêm và qua năm mới -> 01/01/2027 00:15",
        ThoiGian(2026, 12, 31, 23, 30).congPhut(45).chuoi() == "01/01/2027 00:15");
    ghi("KT05", "ThoiGian", "Giá trị sai bị từ chối: tháng 13, ngày 31/04, giờ 24",
        nemInvalid([] { ThoiGian(2026, 13, 1); }) && nemInvalid([] { ThoiGian(2026, 4, 31); }) &&
            nemInvalid([] { ThoiGian(2026, 4, 30, 24, 0); }));

    // ---------------- BangGia (Strategy) ----------------
    ghi("KT06", "BangGiaTheoGio", "Biên: 0 phút và 60 phút đều tính 1 giờ = 3.000 đ",
        BangGiaTheoGio().tinhTien(0) == 3000 && BangGiaTheoGio().tinhTien(60) == 3000);
    ghi("KT07", "BangGiaTheoGio", "61 phút làm tròn lên 2 giờ = 6.000 đ", BangGiaTheoGio().tinhTien(61) == 6000);
    ghi("KT08", "BangGiaTheoLuot", "Phí cố định 5.000 đ dù gửi 1 phút hay 600 phút",
        BangGiaTheoLuot().tinhTien(1) == 5000 && BangGiaTheoLuot().tinhTien(600) == 5000);
    ghi("KT09", "BangGiaBacThang", "Giờ đầu 5.000, giờ sau 2.000: 60 phút=5.000; 180 phút=9.000; 150 phút=9.000",
        BangGiaBacThang().tinhTien(60) == 5000 && BangGiaBacThang().tinhTien(180) == 9000 &&
            BangGiaBacThang().tinhTien(150) == 9000);
    ghi("KT10", "BangGia", "Tham số sai bị từ chối: giá âm; bậc thang có giờ đầu rẻ hơn giờ sau",
        nemInvalid([] { BangGiaTheoGio(-1); }) && nemInvalid([] { BangGiaBacThang(2000, 5000); }));

    // ---------------- Cây phương tiện, Factory ----------------
    {
        const std::unique_ptr<PhuongTien> a = xe(LoaiXe::XeMay, "29B1-123.45");
        const std::unique_ptr<PhuongTien> b = xe(LoaiXe::XeDien, "29E1-123.45");
        const std::unique_ptr<PhuongTien> c = xe(LoaiXe::OTo, "30A-123.45");
        ghi("KT11", "PhuongTien", "Đa hình kichThuocChiem(): xe máy 1 ô, xe đạp điện 1 ô, ô tô 4 ô",
            a->kichThuocChiem() == 1 && b->kichThuocChiem() == 1 && c->kichThuocChiem() == 4);
        const BangGiaTheoGio bg;
        ghi("KT12", "PhuongTien", "Đa hình tinhPhi() 120 phút bảng theo giờ: xe máy 6.000; xe điện 4.800 (-20%); ô tô 24.000",
            a->tinhPhi(bg, 120) == 6000 && b->tinhPhi(bg, 120) == 4800 && c->tinhPhi(bg, 120) == 24000);
        ghi("KT13", "PhuongTien", "Giá vé tháng theo loại xe: xe máy 100.000; xe điện 80.000; ô tô 1.200.000",
            a->giaVeThang() == 100000 && b->giaVeThang() == 80000 && c->giaVeThang() == 1200000);
        ghi("KT40", "PhuongTien", "Bảng bậc thang, 61 phút (2 giờ=7.000): xe máy 7.000; xe điện 5.600; ô tô 28.000",
            a->tinhPhi(BangGiaBacThang(), 61) == 7000 && b->tinhPhi(BangGiaBacThang(), 61) == 5600 &&
                c->tinhPhi(BangGiaBacThang(), 61) == 28000);
    }
    ghi("KT14", "BienSo", "Hợp lệ: 29B1-123.45, 30A-999.99; không hợp lệ: abc, rỗng, chữ thường, thiếu dấu chấm",
        PhuongTienFactory::hopLeBienSo("29B1-123.45") && PhuongTienFactory::hopLeBienSo("30A-999.99") &&
            !PhuongTienFactory::hopLeBienSo("abc") && !PhuongTienFactory::hopLeBienSo("") &&
            !PhuongTienFactory::hopLeBienSo("29b1-123.45") && !PhuongTienFactory::hopLeBienSo("30A-12345") &&
            PhuongTienFactory::hopLeBienSo(PhuongTienFactory::chuanHoaBienSo("  29b1-123.45 ")));
    {
        bool tatCaHopLe = true;
        for (int i = 0; i < 60; ++i) {
            tatCaHopLe = tatCaHopLe && PhuongTienFactory::hopLeBienSo(PhuongTienFactory::sinhBienSoGia(LoaiXe::OTo)) &&
                         PhuongTienFactory::hopLeBienSo(PhuongTienFactory::sinhBienSoGia(LoaiXe::XeMay)) &&
                         PhuongTienFactory::hopLeBienSo(PhuongTienFactory::sinhBienSoGia(LoaiXe::XeDien));
        }
        ghi("KT15", "Factory", "Sinh 180 biển số giả (cả 3 loại xe): tất cả đều hợp lệ", tatCaHopLe);
    }
    ghi("KT16", "Factory", "Tạo xe với biển số sai định dạng -> ném LoiBaiXe",
        nemLoiBaiXe([] { PhuongTienFactory::tao(LoaiXe::XeMay, "BIENSOSAI"); }));

    // ---------------- ChoDo ----------------
    {
        ChoDo cd(8);
        const std::unique_ptr<PhuongTien> oto = xe(LoaiXe::OTo, "30A-123.45");
        const int viTri = cd.chiemCho(*oto, "VL0001");
        ghi("KT17", "ChoDo", "Ô tô chiếm 4 ô liên tiếp bắt đầu từ ô 1; còn trống 4 ô",
            viTri == 1 && cd.soODaDung() == 4 && cd.soOTrong() == 4 && cd.oBatDau("VL0001") == 1);
    }
    {
        ChoDo cd(8);
        for (int i = 1; i <= 5; ++i) cd.chiemCho(*xe(LoaiXe::XeMay, "29B1-100.0" + std::to_string(i)), "VL000" + std::to_string(i));
        const std::unique_ptr<PhuongTien> oto = xe(LoaiXe::OTo, "30A-123.45");
        ghi("KT18", "ChoDo", "Biên: còn 3 ô nhưng ô tô cần 4 ô -> LoiBaiXe, số ô đang dùng vẫn là 5",
            nemLoiBaiXe([&] { cd.chiemCho(*oto, "VL0009"); }) && cd.soODaDung() == 5 && !cd.coTheChua(*oto));
    }
    {
        ChoDo cd(2);
        cd.chiemCho(*xe(LoaiXe::XeMay, "29B1-100.01"), "VL0001");
        cd.chiemCho(*xe(LoaiXe::XeMay, "29B1-100.02"), "VL0002");
        ghi("KT19", "ChoDo", "Đầy bãi (2/2 ô): xe thứ 3 bị từ chối bằng LoiBaiXe",
            nemLoiBaiXe([&] { cd.chiemCho(*xe(LoaiXe::XeMay, "29B1-100.03"), "VL0003"); }) && cd.soOTrong() == 0);
    }
    {
        ChoDo cd(1);
        cd.chiemCho(*xe(LoaiXe::XeMay, "29B1-100.01"), "VL0001");
        cd.traCho("VL0001");
        const bool vaoLai = cd.soOTrong() == 1 && cd.chiemCho(*xe(LoaiXe::XeMay, "29B1-100.02"), "VL0002") == 1;
        ghi("KT20", "ChoDo", "Trả chỗ giải phóng ô để xe khác vào; trả chỗ cho vé không giữ ô -> LoiBaiXe",
            vaoLai && nemLoiBaiXe([&] { cd.traCho("VL9999"); }));
    }
    {
        ChoDo cd(8);
        for (int i = 1; i <= 8; ++i) cd.chiemCho(*xe(LoaiXe::XeMay, "29B1-100.0" + std::to_string(i)), "V" + std::to_string(i));
        cd.traCho("V2");
        cd.traCho("V4");
        cd.traCho("V6");
        cd.traCho("V8");
        const std::unique_ptr<PhuongTien> oto = xe(LoaiXe::OTo, "30A-123.45");
        ghi("KT21", "ChoDo", "Phân mảnh: 4 ô trống nhưng không liền nhau -> ô tô bị từ chối, xe máy vẫn vào được",
            cd.soOTrong() == 4 && !cd.coTheChua(*oto) && nemLoiBaiXe([&] { cd.chiemCho(*oto, "VL0020"); }) &&
                cd.coTheChua(*xe(LoaiXe::XeMay, "29B1-100.99")));
    }

    // ---------------- BaiXe: luồng nghiệp vụ ----------------
    {
        BaiXe bai(10);
        bai.doiBangGia(std::make_unique<BangGiaBacThang>());
        const std::string ma = bai.xeVaoVeLuot(xe(LoaiXe::XeMay, "29B1-123.45"), ThoiGian(2026, 12, 18, 8, 0));
        const bool dangDo = bai.choDo().soODaDung() == 1 && ma == "VL0001";
        const KetQuaRa kq = bai.xeRa(ma, "29B1-123.45", ThoiGian(2026, 12, 18, 9, 30));
        ghi("KT22", "BaiXe", "Xe máy vào 08:00, ra 09:30 (bậc thang, 2 giờ): phí 7.000 đ; ô đỗ được giải phóng",
            dangDo && kq.phi == 7000 && kq.phutGui == 90 && bai.choDo().soODaDung() == 0);
    }
    {
        BaiXe bai(10);
        bai.xeVaoVeLuot(xe(LoaiXe::XeMay, "29B1-123.45"), ThoiGian(2026, 12, 18, 8, 0));
        ghi("KT23", "BaiXe", "Xe đang ở trong bãi cố vào lần nữa với cùng biển số -> LoiBaiXe",
            nemLoiBaiXe([&] { bai.xeVaoVeLuot(xe(LoaiXe::XeMay, "29B1-123.45"), ThoiGian(2026, 12, 18, 8, 5)); }) &&
                bai.choDo().soODaDung() == 1);
    }
    {
        BaiXe bai(10);
        const std::string ma = bai.xeVaoVeLuot(xe(LoaiXe::OTo, "30A-123.45"), ThoiGian(2026, 12, 18, 8, 0));
        ghi("KT24", "BaiXe", "Đối chiếu mã vé: ra với biển số KHÔNG khớp vé -> LoiBaiXe, xe vẫn đang gửi",
            nemLoiBaiXe([&] { bai.xeRa(ma, "30A-999.99", ThoiGian(2026, 12, 18, 9, 0)); }) &&
                bai.veDangGui().size() == 1 && bai.choDo().soODaDung() == 4);
        ghi("KT25", "BaiXe", "Xe ra với mã vé không tồn tại (VL9999) -> LoiBaiXe",
            nemLoiBaiXe([&] { bai.xeRa("VL9999", "30A-123.45", ThoiGian(2026, 12, 18, 9, 0)); }));
        ghi("KT26", "BaiXe", "Biên: giờ ra sớm hơn giờ vào -> LoiBaiXe, xe vẫn đang gửi",
            nemLoiBaiXe([&] { bai.xeRa(ma, "30A-123.45", ThoiGian(2026, 12, 18, 7, 59)); }) && bai.veDangGui().size() == 1);
        bai.xeRa(ma, "30A-123.45", ThoiGian(2026, 12, 18, 9, 0));
        ghi("KT27", "BaiXe", "Dùng lại vé lượt đã ra (cho ra lần thứ 2) -> LoiBaiXe",
            nemLoiBaiXe([&] { bai.xeRa(ma, "30A-123.45", ThoiGian(2026, 12, 18, 9, 30)); }));
    }
    {
        BaiXe bai(10);
        const KetQuaDangKyVeThang dk = bai.dangKyVeThang(xe(LoaiXe::XeMay, "29B1-111.11"), ThoiGian(2026, 12, 1, 8, 0), 1);
        bai.xeVaoVeThang(dk.maVe, "29B1-111.11", ThoiGian(2026, 12, 18, 8, 0));
        const KetQuaRa lan1 = bai.xeRa(dk.maVe, "29B1-111.11", ThoiGian(2026, 12, 18, 12, 0));
        bai.xeVaoVeThang(dk.maVe, "29B1-111.11", ThoiGian(2026, 12, 19, 8, 0));
        const KetQuaRa lan2 = bai.xeRa(dk.maVe, "29B1-111.11", ThoiGian(2026, 12, 19, 17, 0));
        ghi("KT28", "VeThang", "Vé tháng còn hạn: gửi 4 giờ và 9 giờ đều miễn phí (0 đ); dùng lại được nhiều lần",
            dk.maVe == "VT0001" && lan1.phi == 0 && lan2.phi == 0 && bai.choDo().soODaDung() == 0);
        ghi("KT36", "VeThang", "Dùng mã vé tháng với biển số khác -> LoiBaiXe; dùng mã vé tháng làm vé lượt không hợp lệ",
            nemLoiBaiXe([&] { bai.xeVaoVeThang(dk.maVe, "29B1-999.99", ThoiGian(2026, 12, 20, 8, 0)); }) &&
                nemLoiBaiXe([&] { bai.xeVaoVeThang("VL0001", "29B1-111.11", ThoiGian(2026, 12, 20, 8, 0)); }));
    }
    {
        BaiXe bai(10);
        const KetQuaDangKyVeThang dk = bai.dangKyVeThang(xe(LoaiXe::OTo, "30A-222.22"), ThoiGian(2026, 10, 1, 8, 0), 1);
        ghi("KT29", "VeThang", "Biên: vé tháng ĐÃ HẾT HẠN (hết 31/10/2026) khi vào ngày 18/12/2026 -> LoiBaiXe, không chiếm ô",
            dk.hetHan.chuoiNgay() == "31/10/2026" &&
                nemLoiBaiXe([&] { bai.xeVaoVeThang(dk.maVe, "30A-222.22", ThoiGian(2026, 12, 18, 8, 0)); }) &&
                bai.choDo().soODaDung() == 0);
        ghi("KT30", "VeThang", "Đăng ký vé tháng trùng biển số khi vé cũ còn hạn -> LoiBaiXe; sau khi hết hạn đăng ký lại được",
            nemLoiBaiXe([&] { bai.dangKyVeThang(xe(LoaiXe::OTo, "30A-222.22"), ThoiGian(2026, 10, 15, 8, 0), 1); }) &&
                bai.dangKyVeThang(xe(LoaiXe::OTo, "30A-222.22"), ThoiGian(2026, 12, 1, 8, 0), 1).maVe == "VT0002");
    }
    {
        BaiXe bai(10);
        const std::string ma = bai.xeVaoVeLuot(xe(LoaiXe::XeMay, "29B1-123.45"), ThoiGian(2026, 12, 18, 8, 0));
        bai.doiBangGia(std::make_unique<BangGiaTheoLuot>(5000));
        const KetQuaRa kq = bai.xeRa(ma, "29B1-123.45", ThoiGian(2026, 12, 18, 10, 0));
        ghi("KT31", "Strategy", "Đổi bảng giá lúc chạy (theo giờ -> theo lượt) rồi cho xe ra sau 2 giờ: phí 5.000 đ",
            kq.phi == 5000 && kq.tenBangGia == "Theo lượt");
    }
    {
        BaiXe bai(10);
        const KetQuaDangKyVeThang dk = bai.dangKyVeThang(xe(LoaiXe::XeMay, "29B1-111.11"), ThoiGian(2026, 12, 1, 8, 0), 1);
        bai.xeVaoVeThang(dk.maVe, "29B1-111.11", ThoiGian(2026, 12, 31, 7, 0));
        const KetQuaRa kq = bai.xeRa(dk.maVe, "29B1-111.11", ThoiGian(2026, 12, 31, 10, 0));
        ghi("KT37", "VeThang", "Biên: vé tháng hết hạn lúc 08:00 trong khi xe đang gửi, ra 10:00 -> tính như vé lượt (3 giờ = 9.000 đ)",
            kq.phi == 9000);
    }

    // ---------------- Thống kê ----------------
    {
        BaiXe bai(10);
        const std::string a = bai.xeVaoVeLuot(xe(LoaiXe::XeMay, "29B1-100.01"), ThoiGian(2026, 12, 18, 8, 0));
        bai.xeRa(a, "29B1-100.01", ThoiGian(2026, 12, 18, 9, 0));  // 3.000
        const std::string b = bai.xeVaoVeLuot(xe(LoaiXe::XeMay, "29B1-100.02"), ThoiGian(2026, 12, 18, 9, 0));
        bai.xeRa(b, "29B1-100.02", ThoiGian(2026, 12, 18, 11, 0));  // 6.000
        const std::string c = bai.xeVaoVeLuot(xe(LoaiXe::XeMay, "29B1-100.03"), ThoiGian(2026, 12, 19, 9, 0));
        bai.xeRa(c, "29B1-100.03", ThoiGian(2026, 12, 19, 10, 0));  // 3.000
        const ThongKe& tk = bai.thongKe();
        ghi("KT32", "ThongKe", "Doanh thu theo ngày (map): 18/12 = 9.000; 19/12 = 3.000; tổng 12.000; 2 ngày; 3 lượt",
            tk.doanhThuNgay(ThoiGian(2026, 12, 18)) == 9000 && tk.doanhThuNgay(ThoiGian(2026, 12, 19)) == 3000 &&
                tk.tongDoanhThu() == 12000 && tk.doanhThuTheoNgay().size() == 2 && tk.soLuot() == 3 &&
                tk.doanhThuNgay(ThoiGian(2026, 12, 20)) == 0);
    }
    {
        BaiXe bai(10);
        const std::string a = bai.xeVaoVeLuot(xe(LoaiXe::XeMay, "29B1-100.01"), ThoiGian(2026, 12, 18, 8, 30));
        bai.xeRa(a, "29B1-100.01", ThoiGian(2026, 12, 18, 10, 30));
        const auto md = bai.thongKe().matDoTheoGio(ThoiGian(2026, 12, 18), 10);
        ghi("KT33", "ThongKe", "Mật độ theo giờ, bãi 10 ô, xe máy 08:30-10:30: giờ 8 = 5%; giờ 9 = 10%; giờ 10 = 5%; giờ 7, 11 = 0%",
            gan(md[8], 5.0) && gan(md[9], 10.0) && gan(md[10], 5.0) && gan(md[7], 0.0) && gan(md[11], 0.0));
    }
    {
        BaiXe bai(10);
        const std::string a = bai.xeVaoVeLuot(xe(LoaiXe::OTo, "30A-123.45"), ThoiGian(2026, 12, 18, 9, 0));
        bai.xeRa(a, "30A-123.45", ThoiGian(2026, 12, 18, 10, 0));
        const auto md = bai.thongKe().matDoTheoGio(ThoiGian(2026, 12, 18), 10);
        ghi("KT34", "ThongKe", "Mật độ theo giờ: ô tô (4 ô) gửi 09:00-10:00 trên bãi 10 ô -> giờ 9 = 40%",
            gan(md[9], 40.0) && gan(md[8], 0.0) && gan(md[10], 0.0));
    }
    {
        BaiXe bai(10);
        bai.dangKyVeThang(xe(LoaiXe::XeMay, "29B1-111.11"), ThoiGian(2026, 12, 18, 8, 0), 1);
        bai.dangKyVeThang(xe(LoaiXe::XeDien, "29E1-222.22"), ThoiGian(2026, 12, 18, 9, 0), 2);
        ghi("KT35", "ThongKe", "Phí đăng ký vé tháng tính vào doanh thu ngày đăng ký: 100.000 + 80.000 x 2 = 260.000 đ",
            bai.thongKe().doanhThuNgay(ThoiGian(2026, 12, 18)) == 260000);
    }

    // ---------------- Tiện ích ----------------
    ghi("KT38", "DinhDang", "dinhDangTien: 0 -> \"0 đ\"; 12000 -> \"12.000 đ\"; 1200000 -> \"1.200.000 đ\"",
        dinhDangTien(0) == "0 đ" && dinhDangTien(12000) == "12.000 đ" && dinhDangTien(1200000) == "1.200.000 đ");
    {
        long long v = 0;
        ghi("KT39", "InputHelper", "laSoNguyen: \"123\" và \"-5\" đúng; \"abc\", \"\", \"12a\", số 19 chữ số bị từ chối",
            InputHelper::laSoNguyen("123", v) && v == 123 && InputHelper::laSoNguyen("-5", v) && v == -5 &&
                !InputHelper::laSoNguyen("abc", v) && !InputHelper::laSoNguyen("", v) &&
                !InputHelper::laSoNguyen("12a", v) && !InputHelper::laSoNguyen("1234567890123456789", v));
    }

    std::cout << "\nTổng số ca: " << g_tong << " | Đạt: " << g_dat << " | Không đạt: " << (g_tong - g_dat) << "\n";
    return g_dat == g_tong ? 0 : 1;
}
