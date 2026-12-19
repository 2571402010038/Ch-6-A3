// Người phụ trách: Quách Trà My - Báo cáo: mục 3.5 (Menu và kiểm tra dữ liệu nhập)
#pragma once
#include <stdexcept>
#include <string>

// Ném ra khi luồng nhập đã kết thúc (Ctrl+Z/Ctrl+D hoặc hết tệp nhập).
// Nhờ vậy chương trình không bao giờ lặp vô hạn khi không còn dữ liệu để đọc.
class HetDuLieuNhap : public std::runtime_error {
public:
    HetDuLieuNhap() : std::runtime_error("Het du lieu nhap") {}
};

// Bộ đọc dữ liệu an toàn: luôn đọc CẢ DÒNG bằng getline rồi mới chuyển đổi,
// nên nhập chữ, nhập rỗng, nhập ngoài phạm vi đều không làm chương trình dừng hay treo.
namespace InputHelper {
std::string catKhoangTrang(const std::string& s);
std::string inHoa(const std::string& s);
bool laSoNguyen(const std::string& s, long long& giaTri);

std::string docDong(const std::string& loiMoi);
std::string docChuoiKhongRong(const std::string& loiMoi);
int docSoNguyen(const std::string& loiMoi, int nhoNhat, int lonNhat);
}  // namespace InputHelper
