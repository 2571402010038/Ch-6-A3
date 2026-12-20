// Người phụ trách: Bùi Tuấn Tài
#include "XeOTo.h"

#include <utility>

XeOTo::XeOTo(std::string bienSo) : PhuongTien(std::move(bienSo)) {}

int XeOTo::kichThuocChiem() const { return 4; }

long long XeOTo::tinhPhi(const BangGia& bangGia, long long phutGui) const {
    return bangGia.tinhTien(phutGui) * kichThuocChiem();
}

long long XeOTo::giaVeThang() const { return 1200000; }

std::string XeOTo::tenLoai() const { return "Ô tô"; }
