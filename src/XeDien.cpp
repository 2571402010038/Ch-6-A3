// Người phụ trách: Bùi Tuấn Tài
#include "XeDien.h"

#include <utility>

XeDien::XeDien(std::string bienSo) : XeMay(std::move(bienSo)) {}

// Dùng lại phí của xe máy rồi giảm 20% (làm tròn đến đồng).
long long XeDien::tinhPhi(const BangGia& bangGia, long long phutGui) const {
    const long long phiXeMay = XeMay::tinhPhi(bangGia, phutGui);
    return (phiXeMay * 80 + 50) / 100;
}

long long XeDien::giaVeThang() const { return 80000; }

std::string XeDien::tenLoai() const { return "Xe đạp điện"; }

std::string XeDien::moTa() const { return XeMay::moTa() + " - ưu đãi giảm 20% phí gửi"; }
