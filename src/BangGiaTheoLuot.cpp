// Người phụ trách: Bùi Kim Huệ
#include "BangGiaTheoLuot.h"

#include <stdexcept>

#include "DinhDang.h"

BangGiaTheoLuot::BangGiaTheoLuot(long long giaMoiLuot) : giaMoiLuot_(giaMoiLuot) {
    if (giaMoiLuot <= 0) throw std::invalid_argument("Giá mỗi lượt phải lớn hơn 0");
}

long long BangGiaTheoLuot::tinhTien(long long /*phutGui*/) const { return giaMoiLuot_; }

std::string BangGiaTheoLuot::ten() const { return "Theo lượt"; }

std::string BangGiaTheoLuot::moTa() const {
    return "Theo lượt: " + dinhDangTien(giaMoiLuot_) + "/lượt (cố định)";
}
