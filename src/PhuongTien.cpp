// Người phụ trách: Bùi Tuấn Tài
#include "PhuongTien.h"

#include <utility>

PhuongTien::PhuongTien(std::string bienSo) : bienSo_(std::move(bienSo)) {}

std::string PhuongTien::moTa() const {
    return tenLoai() + " [" + bienSo_ + "], chiếm " + std::to_string(kichThuocChiem()) + " ô";
}
