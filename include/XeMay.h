// Người phụ trách: Bùi Tuấn Tài
#pragma once
#include "XeHaiBanh.h"

// Mức 3. Xe máy: phí gửi theo đúng đơn giá bảng giá (hệ số 1).
class XeMay : public XeHaiBanh {
public:
    explicit XeMay(std::string bienSo);
    long long tinhPhi(const BangGia& bangGia, long long phutGui) const override;
    long long giaVeThang() const override;
    std::string tenLoai() const override;
};
