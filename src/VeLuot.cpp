// Người phụ trách: Bùi Kim Huệ
#include "VeLuot.h"

#include <utility>

#include "LoiBaiXe.h"

VeLuot::VeLuot(std::string maVe, std::unique_ptr<PhuongTien> xe)
    : Ve(std::move(maVe), std::move(xe)), daDung_(false) {}

std::string VeLuot::loaiVe() const { return "Vé lượt"; }

// Đa hình: không dò loại xe bằng if/switch, chỉ gọi hàm ảo tinhPhi() của phương tiện.
long long VeLuot::tinhPhi(const BangGia& bangGia, const ThoiGian& ra) const {
    return xe_->tinhPhi(bangGia, ra - gioVao_);
}

bool VeLuot::conHieuLuc(const ThoiGian& /*luc*/) const { return !daDung_; }

bool VeLuot::dungLaiNhieuLan() const { return false; }

void VeLuot::kiemTraDuocVao(const ThoiGian& vao) const {
    Ve::kiemTraDuocVao(vao);
    if (daDung_) throw LoiBaiXe("Vé lượt " + maVe_ + " đã sử dụng, không thể dùng lại");
}

void VeLuot::ketThucGui() {
    Ve::ketThucGui();
    daDung_ = true;
}
