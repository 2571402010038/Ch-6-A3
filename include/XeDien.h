// Người phụ trách: Bùi Tuấn Tài
#pragma once
#include "XeMay.h"

// Mức 4. Xe đạp điện "là một" xe hai bánh nhỏ nhưng được ưu đãi: giảm 20% phí gửi, vé tháng rẻ hơn.
class XeDien : public XeMay {
public:
    explicit XeDien(std::string bienSo);
    long long tinhPhi(const BangGia& bangGia, long long phutGui) const override;
    long long giaVeThang() const override;
    std::string tenLoai() const override;
    std::string moTa() const override;
};
