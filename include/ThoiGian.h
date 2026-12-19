// Người phụ trách: Bùi Kim Huệ - Báo cáo: mục 3.2 (Đóng gói, nạp chồng toán tử)
#pragma once
#include <iosfwd>
#include <string>

// Lớp ngày giờ TỰ VIẾT (không dùng <chrono>), có nạp chồng operator- và operator<.
// Mốc tính: 00:00 ngày 01/01/2000. Hỗ trợ năm 2000..2100, tự xử lý năm nhuận.
class ThoiGian {
public:
    static constexpr int NAM_NHO_NHAT = 2000;
    static constexpr int NAM_LON_NHAT = 2100;

    ThoiGian();  // 01/01/2000 00:00
    ThoiGian(int nam, int thang, int ngay, int gio = 0, int phut = 0);  // ném std::invalid_argument nếu sai

    static ThoiGian bayGio();                       // giờ hiện tại của máy
    static bool namNhuan(int nam);
    static int ngayTrongThang(int thang, int nam);  // thang trong 1..12
    static bool hopLe(int nam, int thang, int ngay, int gio, int phut);
    static ThoiGian tuTongPhut(long long tongPhut);

    int nam() const { return nam_; }
    int thang() const { return thang_; }
    int ngay() const { return ngay_; }
    int gio() const { return gio_; }
    int phut() const { return phut_; }

    long long tongPhut() const;              // số phút kể từ mốc 01/01/2000 00:00
    ThoiGian congPhut(long long phut) const;
    ThoiGian congNgay(int soNgay) const;
    int khoaNgay() const;                    // yyyymmdd, dùng làm khóa của map thống kê
    std::string chuoi() const;               // dd/mm/yyyy hh:mm
    std::string chuoiNgay() const;           // dd/mm/yyyy

    long long operator-(const ThoiGian& khac) const;  // chênh lệch tính bằng PHÚT (this - khac)
    bool operator<(const ThoiGian& khac) const;
    bool operator>(const ThoiGian& khac) const { return khac < *this; }
    bool operator<=(const ThoiGian& khac) const { return !(khac < *this); }
    bool operator>=(const ThoiGian& khac) const { return !(*this < khac); }
    bool operator==(const ThoiGian& khac) const;
    bool operator!=(const ThoiGian& khac) const { return !(*this == khac); }

private:
    int nam_, thang_, ngay_, gio_, phut_;
};

std::ostream& operator<<(std::ostream& os, const ThoiGian& t);
