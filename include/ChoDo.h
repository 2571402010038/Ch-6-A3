// Người phụ trách: Trần Trung Hiếu (Nhóm trưởng) - Báo cáo: mục 2.3, 3.4 (kiểm tra chỗ qua hàm ảo)
#pragma once
#include <iosfwd>
#include <string>
#include <vector>

#include "PhuongTien.h"

// Quản lý các Ô ĐỖ của bãi. Mỗi ô lưu mã vé đang chiếm (chuỗi rỗng = ô trống).
// Một phương tiện chiếm kichThuocChiem() ô LIÊN TIẾP (ô tô 4 ô, xe máy 1 ô).
// ChoDo KHÔNG hề biết xe là loại gì: nó chỉ gọi hàm ảo xe.kichThuocChiem() (không if/switch dò loại xe).
class ChoDo {
public:
    explicit ChoDo(int tongSoO = 40);  // ném std::invalid_argument nếu tongSoO <= 0

    int tongSoO() const { return static_cast<int>(o_.size()); }
    int soODaDung() const;
    int soOTrong() const { return tongSoO() - soODaDung(); }

    bool coTheChua(const PhuongTien& xe) const;
    // Giữ chỗ cho xe; trả về số thứ tự (từ 1) của ô đầu tiên. Ném LoiBaiXe nếu không đủ chỗ.
    int chiemCho(const PhuongTien& xe, const std::string& maVe);
    void traCho(const std::string& maVe);  // ném LoiBaiXe nếu vé không giữ ô nào
    int oBatDau(const std::string& maVe) const;  // 0 nếu vé không giữ ô nào

    void inSoDo(std::ostream& os, int soCot = 8) const;

private:
    int timKhoiTrong(int soO) const;  // chỉ số (từ 0) của khối soO ô trống liên tiếp đầu tiên, -1 nếu không có
    std::vector<std::string> o_;
};
