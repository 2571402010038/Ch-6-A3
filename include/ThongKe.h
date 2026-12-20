// Người phụ trách: Nguyễn Gia Bảo - Báo cáo: mục 2.3, 3.6 và Chương 4
#pragma once
#include <array>
#include <iosfwd>
#include <map>
#include <string>
#include <vector>

#include "ThoiGian.h"

// Một lượt gửi xe ĐÃ HOÀN TẤT (xe đã ra).
struct BanGhiLuot {
    std::string maVe;
    std::string bienSo;
    std::string loaiXe;
    std::string loaiVe;
    ThoiGian vao;
    ThoiGian ra;
    int soO = 1;          // số ô xe đã chiếm
    long long phi = 0;
};

class ThongKe {
public:
    void ghiDoanhThu(const ThoiGian& ngay, long long soTien);  // cộng vào doanh thu của NGÀY đó
    void ghiLuot(const BanGhiLuot& banGhi);

    long long doanhThuNgay(const ThoiGian& ngay) const;
    long long tongDoanhThu() const;
    std::size_t soLuot() const { return luot_.size(); }
    const std::map<int, long long>& doanhThuTheoNgay() const { return doanhThuNgay_; }

    // Mức độ sử dụng bãi (%) cho từng khung giờ 0..23 của một ngày:
    //   = tổng (số ô x số phút xe ở trong khung giờ) / (60 phút x tổng số ô) x 100.
    // Chỉ tính các lượt đã hoàn tất.
    std::array<double, 24> matDoTheoGio(const ThoiGian& ngay, int tongSoO) const;

    void inDoanhThuTheoNgay(std::ostream& os) const;
    void inMatDoTheoGio(std::ostream& os, const ThoiGian& ngay, int tongSoO) const;

private:
    std::map<int, long long> doanhThuNgay_;  // khóa yyyymmdd -> doanh thu; map tự sắp xếp theo ngày
    std::vector<BanGhiLuot> luot_;
};
