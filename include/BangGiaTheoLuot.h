// Người phụ trách: Bùi Kim Huệ
#pragma once
#include "BangGia.h"

// Chiến lược 2: một mức phí cố định cho mỗi lượt gửi, bất kể gửi bao lâu.
class BangGiaTheoLuot : public BangGia {
public:
    explicit BangGiaTheoLuot(long long giaMoiLuot = 5000);
    long long tinhTien(long long phutGui) const override;
    std::string ten() const override;
    std::string moTa() const override;

private:
    long long giaMoiLuot_;
};
