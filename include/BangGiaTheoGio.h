// Người phụ trách: Bùi Kim Huệ
#pragma once
#include "BangGia.h"

// Chiến lược 1: tính theo giờ, mỗi giờ (kể cả giờ lẻ) một đơn giá.
class BangGiaTheoGio : public BangGia {
public:
    explicit BangGiaTheoGio(long long giaMoiGio = 3000);
    long long tinhTien(long long phutGui) const override;
    std::string ten() const override;
    std::string moTa() const override;

private:
    long long giaMoiGio_;
};
