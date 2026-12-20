// Người phụ trách: Bùi Kim Huệ
#include "BangGiaTheoGio.h"

#include <stdexcept>

#include "DinhDang.h"

BangGiaTheoGio::BangGiaTheoGio(long long giaMoiGio) : giaMoiGio_(giaMoiGio) {
    if (giaMoiGio <= 0) throw std::invalid_argument("Giá mỗi giờ phải lớn hơn 0");
}

long long BangGiaTheoGio::tinhTien(long long phutGui) const {
    return soGioTinhPhi(phutGui) * giaMoiGio_;
}

std::string BangGiaTheoGio::ten() const { return "Theo giờ"; }

std::string BangGiaTheoGio::moTa() const {
    return "Theo giờ: " + dinhDangTien(giaMoiGio_) + "/giờ (làm tròn lên, tối thiểu 1 giờ)";
}
