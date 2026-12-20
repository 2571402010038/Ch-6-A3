// Người phụ trách: Bùi Tuấn Tài
#pragma once
#include "PhuongTien.h"

// Mức 2. Mọi xe hai bánh đều chiếm 1 ô nên lớp này định nghĩa kichThuocChiem().
// Lớp vẫn TRỪU TƯỢNG vì chưa định nghĩa tinhPhi(), giaVeThang(), tenLoai().
class XeHaiBanh : public PhuongTien {
public:
    explicit XeHaiBanh(std::string bienSo);
    int kichThuocChiem() const override;
};
