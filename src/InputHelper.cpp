// Người phụ trách: Quách Trà My
#include "InputHelper.h"

#include <cctype>
#include <iostream>

namespace InputHelper {

std::string catKhoangTrang(const std::string& s) {
    std::size_t dau = 0;
    std::size_t cuoi = s.size();
    while (dau < cuoi && std::isspace(static_cast<unsigned char>(s[dau]))) ++dau;
    while (cuoi > dau && std::isspace(static_cast<unsigned char>(s[cuoi - 1]))) --cuoi;
    return s.substr(dau, cuoi - dau);
}

std::string inHoa(const std::string& s) {
    std::string kq = s;
    for (char& c : kq) c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    return kq;
}

// Chấp nhận: dấu '-' tùy chọn ở đầu rồi toàn chữ số (tối đa 18 chữ số để không tràn long long).
bool laSoNguyen(const std::string& s, long long& giaTri) {
    if (s.empty()) return false;
    std::size_t i = 0;
    bool am = false;
    if (s[0] == '-') {
        am = true;
        i = 1;
    }
    if (i >= s.size() || s.size() - i > 18) return false;
    long long v = 0;
    for (; i < s.size(); ++i) {
        if (!std::isdigit(static_cast<unsigned char>(s[i]))) return false;
        v = v * 10 + (s[i] - '0');
    }
    giaTri = am ? -v : v;
    return true;
}

std::string docDong(const std::string& loiMoi) {
    std::cout << loiMoi << std::flush;
    std::string dong;
    if (!std::getline(std::cin, dong)) throw HetDuLieuNhap();
    return catKhoangTrang(dong);  // catKhoangTrang cũng bỏ '\r' nếu tệp nhập kiểu Windows
}

std::string docChuoiKhongRong(const std::string& loiMoi) {
    while (true) {
        const std::string s = docDong(loiMoi);
        if (!s.empty()) return s;
        std::cout << "[LỖI] Không được để trống. Vui lòng nhập lại.\n";
    }
}

int docSoNguyen(const std::string& loiMoi, int nhoNhat, int lonNhat) {
    while (true) {
        const std::string s = docDong(loiMoi);
        if (s.empty()) {
            std::cout << "[LỖI] Không được để trống. Vui lòng nhập một số nguyên.\n";
            continue;
        }
        long long v = 0;
        if (!laSoNguyen(s, v)) {
            std::cout << "[LỖI] \"" << s << "\" không phải là số nguyên. Vui lòng nhập lại.\n";
            continue;
        }
        if (v < nhoNhat || v > lonNhat) {
            std::cout << "[LỖI] Giá trị phải nằm trong khoảng từ " << nhoNhat << " đến " << lonNhat
                      << ". Vui lòng nhập lại.\n";
            continue;
        }
        return static_cast<int>(v);
    }
}

}  // namespace InputHelper
