// Người phụ trách: Bùi Tuấn Tài
#include "XeHaiBanh.h"

#include <utility>

XeHaiBanh::XeHaiBanh(std::string bienSo) : PhuongTien(std::move(bienSo)) {}

int XeHaiBanh::kichThuocChiem() const { return 1; }
