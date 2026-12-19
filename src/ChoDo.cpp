// Người phụ trách: Trần Trung Hiếu
#include "ChoDo.h"

#include <algorithm>
#include <ostream>
#include <stdexcept>

#include "DinhDang.h"
#include "LoiBaiXe.h"

ChoDo::ChoDo(int tongSoO) {
    if (tongSoO <= 0) throw std::invalid_argument("Tổng số ô đỗ phải lớn hơn 0");
    o_.assign(static_cast<std::size_t>(tongSoO), "");
}

int ChoDo::soODaDung() const {
    int dem = 0;
    for (const std::string& o : o_) {
        if (!o.empty()) ++dem;
    }
    return dem;
}

int ChoDo::timKhoiTrong(int soO) const {
    int lienTiep = 0;
    for (int i = 0; i < tongSoO(); ++i) {
        lienTiep = o_[static_cast<std::size_t>(i)].empty() ? lienTiep + 1 : 0;
        if (lienTiep == soO) return i - soO + 1;
    }
    return -1;
}

bool ChoDo::coTheChua(const PhuongTien& xe) const { return timKhoiTrong(xe.kichThuocChiem()) >= 0; }

int ChoDo::chiemCho(const PhuongTien& xe, const std::string& maVe) {
    const int can = xe.kichThuocChiem();  // đa hình: mỗi loại xe tự cho biết số ô cần
    const int viTri = timKhoiTrong(can);
    if (viTri < 0) {
        std::string lyDo = (soOTrong() < can) ? "bãi chỉ còn " + std::to_string(soOTrong()) + " ô trống"
                                              : "các ô trống không nằm liền nhau";
        throw LoiBaiXe("Không đủ chỗ cho " + xe.tenLoai() + ": cần " + std::to_string(can) +
                       " ô liên tiếp, " + lyDo);
    }
    for (int i = viTri; i < viTri + can; ++i) o_[static_cast<std::size_t>(i)] = maVe;
    return viTri + 1;
}

void ChoDo::traCho(const std::string& maVe) {
    bool coGiai = false;
    for (std::string& o : o_) {
        if (o == maVe) {
            o.clear();
            coGiai = true;
        }
    }
    if (!coGiai) throw LoiBaiXe("Vé " + maVe + " không đang giữ ô đỗ nào");
}

int ChoDo::oBatDau(const std::string& maVe) const {
    for (int i = 0; i < tongSoO(); ++i) {
        if (o_[static_cast<std::size_t>(i)] == maVe) return i + 1;
    }
    return 0;
}

void ChoDo::inSoDo(std::ostream& os, int soCot) const {
    os << "SƠ ĐỒ CHỖ ĐỖ (" << tongSoO() << " ô, đang dùng " << soODaDung() << ", còn trống "
       << soOTrong() << ")\n";
    os << "  [  ..  ] = ô trống;  [VL0001] = ô do vé đó chiếm (ô tô chiếm 4 ô liền nhau)\n";
    for (int i = 0; i < tongSoO(); ++i) {
        if (i % soCot == 0) {
            const int dau = i + 1;
            const int cuoi = std::min(i + soCot, tongSoO());
            os << "\n" << canPhai(std::to_string(dau), 3) << "-" << canTrai(std::to_string(cuoi), 3) << " ";
        }
        const std::string& o = o_[static_cast<std::size_t>(i)];
        os << (o.empty() ? "[  ..  ]" : "[" + o + "]");
    }
    os << "\n";
}
