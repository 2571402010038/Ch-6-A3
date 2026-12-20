// Người phụ trách: Bùi Tuấn Tài
#include "XeMay.h"

#include <utility>

XeMay::XeMay(std::string bienSo) : XeHaiBanh(std::move(bienSo)) {}

long long XeMay::tinhPhi(const BangGia& bangGia, long long phutGui) const {
    return bangGia.tinhTien(phutGui);
}

long long XeMay::giaVeThang() const { return 100000; }

std::string XeMay::tenLoai() const { return "Xe máy"; }
