// Người phụ trách: Quách Trà My - Báo cáo: mục 3.5
#pragma once
#include <cstddef>
#include <string>

// Các hàm định dạng dùng chung cho toàn bộ chương trình.
// Chữ tiếng Việt có dấu là UTF-8 nhiều byte nên canh lề phải đếm KÝ TỰ, không đếm byte.
std::string dinhDangTien(long long soTien);                    // 12000 -> "12.000 đ"
std::size_t doDaiHienThi(const std::string& s);                 // số ký tự hiển thị
std::string canTrai(const std::string& s, std::size_t doRong);  // thêm khoảng trắng bên phải
std::string canPhai(const std::string& s, std::size_t doRong);  // thêm khoảng trắng bên trái
std::string gachNgang(std::size_t n, char c = '-');
