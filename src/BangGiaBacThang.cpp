// Người phụ trách: Bùi Kim Huệ
#include "BangGiaBacThang.h"

#include <stdexcept>

#include "DinhDang.h"

BangGiaBacThang::BangGiaBacThang(long long giaGioDau, long long giaGioSau)
    : giaGioDau_(giaGioDau), giaGioSau_(giaGioSau) {
    if (giaGioDau <= 0 || giaGioSau <= 0) throw std::invalid_argument("Giá phải lớn hơn 0");
    if (giaGioDau < giaGioSau) {
        throw std::invalid_argument("Bậc thang: giá giờ đầu phải đắt hơn hoặc bằng giá các giờ sau");
    }
}

long long BangGiaBacThang::tinhTien(long long phutGui) const {
    const long long soGio = soGioTinhPhi(phutGui);
    return giaGioDau_ + (soGio - 1) * giaGioSau_;
}

std::string BangGiaBacThang::ten() const { return "Bậc thang"; }

std::string BangGiaBacThang::moTa() const {
    return "Bậc thang: giờ đầu " + dinhDangTien(giaGioDau_) + ", mỗi giờ tiếp theo " +
           dinhDangTien(giaGioSau_);
}
