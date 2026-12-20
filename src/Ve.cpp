// Người phụ trách: Bùi Kim Huệ
#include "Ve.h"

#include <stdexcept>
#include <utility>

#include "LoiBaiXe.h"

Ve::Ve(std::string maVe, std::unique_ptr<PhuongTien> xe)
    : maVe_(std::move(maVe)), xe_(std::move(xe)), dangGui_(false), gioVao_() {
    if (!xe_) throw std::invalid_argument("Vé phải gắn với một phương tiện");
}

void Ve::kiemTraDuocVao(const ThoiGian& /*vao*/) const {
    if (dangGui_) {
        throw LoiBaiXe("Vé " + maVe_ + " đang được sử dụng (xe đang ở trong bãi)");
    }
}

void Ve::batDauGui(const ThoiGian& vao) {
    dangGui_ = true;
    gioVao_ = vao;
}

void Ve::ketThucGui() { dangGui_ = false; }

std::string Ve::thongTin() const {
    std::string s = maVe_ + " | " + xe_->bienSo() + " | " + xe_->tenLoai() + " | " + loaiVe();
    if (dangGui_) s += " | vào " + gioVao_.chuoi();
    return s;
}
