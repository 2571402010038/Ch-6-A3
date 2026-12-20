// Người phụ trách: Bùi Tuấn Tài
#include "PhuongTienFactory.h"

#include <cctype>
#include <random>

#include "LoiBaiXe.h"
#include "XeDien.h"
#include "XeMay.h"
#include "XeOTo.h"

std::unique_ptr<PhuongTien> PhuongTienFactory::tao(LoaiXe loai, const std::string& bienSo) {
    if (!hopLeBienSo(bienSo)) {
        throw LoiBaiXe("Biển số \"" + bienSo + "\" không hợp lệ. Dạng đúng: 30A-123.45 hoặc 29B1-123.45");
    }
    switch (loai) {
        case LoaiXe::XeDien: return std::make_unique<XeDien>(bienSo);
        case LoaiXe::XeMay: return std::make_unique<XeMay>(bienSo);
        case LoaiXe::OTo: return std::make_unique<XeOTo>(bienSo);
    }
    throw LoiBaiXe("Loại xe không hợp lệ");
}

namespace {
bool laSo(char c) { return std::isdigit(static_cast<unsigned char>(c)) != 0; }
bool laChuHoa(char c) { return c >= 'A' && c <= 'Z'; }
}  // namespace

bool PhuongTienFactory::hopLeBienSo(const std::string& s) {
    const std::size_t n = s.size();
    if (n != 10 && n != 11) return false;
    if (!laSo(s[0]) || !laSo(s[1])) return false;
    if (!laChuHoa(s[2])) return false;
    std::size_t i = 3;
    if (n == 11) {
        if (!laChuHoa(s[3]) && !laSo(s[3])) return false;
        i = 4;
    }
    if (s[i] != '-') return false;
    ++i;
    if (!laSo(s[i]) || !laSo(s[i + 1]) || !laSo(s[i + 2])) return false;
    if (s[i + 3] != '.') return false;
    return laSo(s[i + 4]) && laSo(s[i + 5]);
}

std::string PhuongTienFactory::chuanHoaBienSo(const std::string& bienSo) {
    std::size_t dau = 0;
    std::size_t cuoi = bienSo.size();
    while (dau < cuoi && std::isspace(static_cast<unsigned char>(bienSo[dau]))) ++dau;
    while (cuoi > dau && std::isspace(static_cast<unsigned char>(bienSo[cuoi - 1]))) --cuoi;
    std::string kq = bienSo.substr(dau, cuoi - dau);
    for (char& c : kq) c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    return kq;
}

std::string PhuongTienFactory::sinhBienSoGia(LoaiXe loai) {
    static std::mt19937 rng{std::random_device{}()};
    static const char* const maTinh[] = {"29", "30", "31", "33", "88", "98"};
    std::uniform_int_distribution<int> chonTinh(0, 5);
    std::uniform_int_distribution<int> chonChu(0, 7);   // A..H
    std::uniform_int_distribution<int> chonSo(0, 9);
    std::uniform_int_distribution<int> chonSoSeri(1, 9);

    std::string s = maTinh[chonTinh(rng)];
    s.push_back(static_cast<char>('A' + chonChu(rng)));
    if (loai != LoaiXe::OTo) s.push_back(static_cast<char>('0' + chonSoSeri(rng)));  // xe máy có thêm số seri
    s.push_back('-');
    for (int i = 0; i < 3; ++i) s.push_back(static_cast<char>('0' + chonSo(rng)));
    s.push_back('.');
    for (int i = 0; i < 2; ++i) s.push_back(static_cast<char>('0' + chonSo(rng)));
    return s;
}
