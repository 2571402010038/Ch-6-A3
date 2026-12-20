// Người phụ trách: Nguyễn Gia Bảo
#include "ThongKe.h"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <ostream>

#include "DinhDang.h"

void ThongKe::ghiDoanhThu(const ThoiGian& ngay, long long soTien) {
    doanhThuNgay_[ngay.khoaNgay()] += soTien;
}

void ThongKe::ghiLuot(const BanGhiLuot& banGhi) { luot_.push_back(banGhi); }

long long ThongKe::doanhThuNgay(const ThoiGian& ngay) const {
    const auto it = doanhThuNgay_.find(ngay.khoaNgay());
    return it == doanhThuNgay_.end() ? 0 : it->second;
}

long long ThongKe::tongDoanhThu() const {
    long long tong = 0;
    for (const auto& cap : doanhThuNgay_) tong += cap.second;
    return tong;
}

std::array<double, 24> ThongKe::matDoTheoGio(const ThoiGian& ngay, int tongSoO) const {
    std::array<double, 24> kq{};
    if (tongSoO <= 0) return kq;
    const long long dauNgay = ThoiGian(ngay.nam(), ngay.thang(), ngay.ngay()).tongPhut();
    for (int h = 0; h < 24; ++h) {
        const long long dauGio = dauNgay + h * 60;
        const long long cuoiGio = dauGio + 60;
        double oPhut = 0;
        for (const BanGhiLuot& b : luot_) {
            const long long tu = std::max(b.vao.tongPhut(), dauGio);
            const long long den = std::min(b.ra.tongPhut(), cuoiGio);
            if (den > tu) oPhut += static_cast<double>(b.soO) * static_cast<double>(den - tu);
        }
        kq[static_cast<std::size_t>(h)] = oPhut / (60.0 * tongSoO) * 100.0;
    }
    return kq;
}

void ThongKe::inDoanhThuTheoNgay(std::ostream& os) const {
    os << "DOANH THU THEO NGÀY\n";
    if (doanhThuNgay_.empty()) {
        os << "  (chưa có doanh thu)\n";
        return;
    }
    os << "  " << canTrai("Ngày", 12) << canPhai("Doanh thu", 16) << "\n";
    os << "  " << gachNgang(28) << "\n";
    for (const auto& cap : doanhThuNgay_) {
        const int k = cap.first;
        const ThoiGian ngay(k / 10000, (k / 100) % 100, k % 100);
        os << "  " << canTrai(ngay.chuoiNgay(), 12) << canPhai(dinhDangTien(cap.second), 16) << "\n";
    }
    os << "  " << gachNgang(28) << "\n";
    os << "  " << canTrai("Tổng cộng", 12) << canPhai(dinhDangTien(tongDoanhThu()), 16) << "\n";
}

void ThongKe::inMatDoTheoGio(std::ostream& os, const ThoiGian& ngay, int tongSoO) const {
    const std::array<double, 24> matDo = matDoTheoGio(ngay, tongSoO);
    os << "MỨC ĐỘ SỬ DỤNG BÃI THEO GIỜ - ngày " << ngay.chuoiNgay() << " (" << tongSoO << " ô)\n";
    os << "  (mỗi # ~ 5%; chỉ tính các lượt đã hoàn tất)\n";
    for (int h = 0; h < 24; ++h) {
        const double pt = matDo[static_cast<std::size_t>(h)];
        const int soCot = static_cast<int>(std::lround(pt / 5.0));
        os << "  " << std::setfill('0') << std::setw(2) << h << ":00-" << std::setw(2) << h << ":59 | "
           << std::setfill(' ') << std::left << std::setw(20) << std::string(static_cast<std::size_t>(soCot), '#')
           << std::right << " " << std::fixed << std::setprecision(1) << std::setw(5) << pt << "%\n";
    }
}
