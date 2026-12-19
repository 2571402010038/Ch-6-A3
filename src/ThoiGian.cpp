// Người phụ trách: Bùi Kim Huệ
#include "ThoiGian.h"

#include <ctime>
#include <iomanip>
#include <ostream>
#include <sstream>
#include <stdexcept>

ThoiGian::ThoiGian() : nam_(NAM_NHO_NHAT), thang_(1), ngay_(1), gio_(0), phut_(0) {}

ThoiGian::ThoiGian(int nam, int thang, int ngay, int gio, int phut)
    : nam_(nam), thang_(thang), ngay_(ngay), gio_(gio), phut_(phut) {
    if (!hopLe(nam, thang, ngay, gio, phut)) {
        throw std::invalid_argument("Thời gian không hợp lệ");
    }
}

// Năm nhuận: chia hết cho 4 nhưng không chia hết cho 100, hoặc chia hết cho 400.
bool ThoiGian::namNhuan(int nam) { return (nam % 4 == 0 && nam % 100 != 0) || nam % 400 == 0; }

int ThoiGian::ngayTrongThang(int thang, int nam) {
    static const int soNgay[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (thang == 2 && namNhuan(nam)) return 29;
    return soNgay[thang - 1];
}

bool ThoiGian::hopLe(int nam, int thang, int ngay, int gio, int phut) {
    if (nam < NAM_NHO_NHAT || nam > NAM_LON_NHAT) return false;
    if (thang < 1 || thang > 12) return false;
    if (ngay < 1 || ngay > ngayTrongThang(thang, nam)) return false;
    if (gio < 0 || gio > 23) return false;
    if (phut < 0 || phut > 59) return false;
    return true;
}

ThoiGian ThoiGian::bayGio() {
    const std::time_t t = std::time(nullptr);
    const std::tm* lt = std::localtime(&t);
    if (lt == nullptr) throw std::runtime_error("Không đọc được giờ hệ thống");
    return ThoiGian(lt->tm_year + 1900, lt->tm_mon + 1, lt->tm_mday, lt->tm_hour, lt->tm_min);
}

// Đếm số ngày từ mốc 01/01/2000 bằng cách cộng từng năm, từng tháng (năm nhuận được tính đúng).
long long ThoiGian::tongPhut() const {
    long long soNgay = 0;
    for (int y = NAM_NHO_NHAT; y < nam_; ++y) soNgay += namNhuan(y) ? 366 : 365;
    for (int m = 1; m < thang_; ++m) soNgay += ngayTrongThang(m, nam_);
    soNgay += ngay_ - 1;
    return soNgay * 1440 + gio_ * 60 + phut_;
}

ThoiGian ThoiGian::tuTongPhut(long long tongPhut) {
    if (tongPhut < 0) throw std::invalid_argument("Thời gian nằm trước mốc 01/01/2000");
    long long soNgay = tongPhut / 1440;
    const int phutTrongNgay = static_cast<int>(tongPhut % 1440);
    ThoiGian kq;
    while (soNgay >= (namNhuan(kq.nam_) ? 366 : 365)) {
        soNgay -= namNhuan(kq.nam_) ? 366 : 365;
        ++kq.nam_;
    }
    while (soNgay >= ngayTrongThang(kq.thang_, kq.nam_)) {
        soNgay -= ngayTrongThang(kq.thang_, kq.nam_);
        ++kq.thang_;
    }
    kq.ngay_ = static_cast<int>(soNgay) + 1;
    kq.gio_ = phutTrongNgay / 60;
    kq.phut_ = phutTrongNgay % 60;
    return kq;
}

ThoiGian ThoiGian::congPhut(long long phut) const { return tuTongPhut(tongPhut() + phut); }
ThoiGian ThoiGian::congNgay(int soNgay) const { return congPhut(static_cast<long long>(soNgay) * 1440); }
int ThoiGian::khoaNgay() const { return nam_ * 10000 + thang_ * 100 + ngay_; }

std::string ThoiGian::chuoiNgay() const {
    std::ostringstream os;
    os << std::setfill('0') << std::setw(2) << ngay_ << '/' << std::setw(2) << thang_ << '/'
       << std::setw(4) << nam_;
    return os.str();
}

std::string ThoiGian::chuoi() const {
    std::ostringstream os;
    os << chuoiNgay() << ' ' << std::setfill('0') << std::setw(2) << gio_ << ':' << std::setw(2)
       << phut_;
    return os.str();
}

long long ThoiGian::operator-(const ThoiGian& khac) const { return tongPhut() - khac.tongPhut(); }
bool ThoiGian::operator<(const ThoiGian& khac) const { return tongPhut() < khac.tongPhut(); }
bool ThoiGian::operator==(const ThoiGian& khac) const { return tongPhut() == khac.tongPhut(); }

std::ostream& operator<<(std::ostream& os, const ThoiGian& t) { return os << t.chuoi(); }
