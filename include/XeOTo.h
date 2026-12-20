// Người phụ trách: Bùi Tuấn Tài
#pragma once
#include "PhuongTien.h"

// Nhánh ô tô: chiếm 4 ô quy ước, phí = đơn giá bảng giá nhân số ô chiếm.
class XeOTo : public PhuongTien {
public:
    explicit XeOTo(std::string bienSo);
    int kichThuocChiem() const override;
    long long tinhPhi(const BangGia& bangGia, long long phutGui) const override;
    long long giaVeThang() const override;
    std::string tenLoai() const override;
};
