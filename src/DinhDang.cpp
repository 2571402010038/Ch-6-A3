// Người phụ trách: Quách Trà My
#include "DinhDang.h"

#include <algorithm>

std::string dinhDangTien(long long soTien) {
    const bool am = soTien < 0;
    const std::string so = std::to_string(am ? -soTien : soTien);
    std::string kq;
    int dem = 0;
    for (auto it = so.rbegin(); it != so.rend(); ++it) {
        if (dem > 0 && dem % 3 == 0) kq.push_back('.');
        kq.push_back(*it);
        ++dem;
    }
    std::reverse(kq.begin(), kq.end());
    return (am ? "-" : "") + kq + " đ";
}

std::size_t doDaiHienThi(const std::string& s) {
    std::size_t n = 0;
    for (unsigned char c : s) {
        if ((c & 0xC0) != 0x80) ++n;  // bỏ qua byte tiếp theo của ký tự UTF-8
    }
    return n;
}

std::string canTrai(const std::string& s, std::size_t doRong) {
    const std::size_t d = doDaiHienThi(s);
    return d >= doRong ? s : s + std::string(doRong - d, ' ');
}

std::string canPhai(const std::string& s, std::size_t doRong) {
    const std::size_t d = doDaiHienThi(s);
    return d >= doRong ? s : std::string(doRong - d, ' ') + s;
}

std::string gachNgang(std::size_t n, char c) { return std::string(n, c); }
