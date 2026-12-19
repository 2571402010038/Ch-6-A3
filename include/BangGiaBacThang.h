// Người phụ trách: Bùi Kim Huệ
#pragma once
#include "BangGia.h"

// Chiến lược 3: bậc thang - giờ đầu đắt hơn, các giờ sau rẻ hơn.
class BangGiaBacThang : public BangGia {
public:
    BangGiaBacThang(long long giaGioDau = 5000, long long giaGioSau = 2000);
    long long tinhTien(long long phutGui) const override;
    std::string ten() const override;
    std::string moTa() const override;

private:
    long long giaGioDau_;
    long long giaGioSau_;
};
