// Người phụ trách: Nguyễn Gia Bảo
#include "DuLieuMau.h"

#include <string>

#include "PhuongTienFactory.h"

namespace {
// Gửi xe bằng vé lượt rồi cho ra ngay trong dữ liệu mẫu (lượt đã hoàn tất).
void luotDaHoanTat(BaiXe& bai, LoaiXe loai, const std::string& bienSo, const ThoiGian& vao, const ThoiGian& ra) {
    const std::string maVe = bai.xeVaoVeLuot(PhuongTienFactory::tao(loai, bienSo), vao);
    bai.xeRa(maVe, bienSo, ra);
}
}  // namespace

void napDuLieuMau(BaiXe& bai) {
    // 1. Vé tháng
    const KetQuaDangKyVeThang vt1 =
        bai.dangKyVeThang(PhuongTienFactory::tao(LoaiXe::XeMay, "29B1-111.11"), ThoiGian(2026, 12, 1, 8, 0), 1);
    bai.dangKyVeThang(PhuongTienFactory::tao(LoaiXe::OTo, "30A-222.22"), ThoiGian(2026, 10, 1, 8, 0), 1);  // hết hạn 31/10/2026
    bai.dangKyVeThang(PhuongTienFactory::tao(LoaiXe::XeDien, "29H1-333.33"), ThoiGian(2026, 12, 15, 8, 0), 1);

    // 2. Các lượt đã hoàn tất ngày 18/12/2026
    luotDaHoanTat(bai, LoaiXe::XeMay, "29B1-123.45", ThoiGian(2026, 12, 18, 7, 15), ThoiGian(2026, 12, 18, 9, 40));
    luotDaHoanTat(bai, LoaiXe::OTo, "30A-123.45", ThoiGian(2026, 12, 18, 7, 45), ThoiGian(2026, 12, 18, 11, 50));
    luotDaHoanTat(bai, LoaiXe::XeDien, "29E1-456.78", ThoiGian(2026, 12, 18, 8, 30), ThoiGian(2026, 12, 18, 10, 10));
    luotDaHoanTat(bai, LoaiXe::XeMay, "29B1-777.77", ThoiGian(2026, 12, 18, 12, 5), ThoiGian(2026, 12, 18, 13, 0));
    luotDaHoanTat(bai, LoaiXe::OTo, "30B-999.99", ThoiGian(2026, 12, 18, 17, 0), ThoiGian(2026, 12, 18, 19, 30));

    // 3. Các xe đang gửi
    bai.xeVaoVeLuot(PhuongTienFactory::tao(LoaiXe::XeMay, "29B1-555.55"), ThoiGian(2026, 12, 18, 8, 0));
    bai.xeVaoVeLuot(PhuongTienFactory::tao(LoaiXe::OTo, "30A-888.88"), ThoiGian(2026, 12, 18, 8, 30));
    bai.xeVaoVeThang(vt1.maVe, "29B1-111.11", ThoiGian(2026, 12, 18, 7, 50));
}
