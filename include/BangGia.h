// Người phụ trách: Bùi Kim Huệ - Báo cáo: mục 2.5 (Strategy), 3.4 (Đa hình)
#pragma once
#include <string>

// Mẫu Strategy: mỗi bảng giá là một "chiến lược" tính tiền khác nhau.
// tinhTien() trả về phí cho MỘT xe máy tiêu chuẩn (đơn vị: đồng); lớp phương tiện
// tự quyết định cách quy đổi cho loại xe của mình (xe điện giảm giá, ô tô nhân theo số ô).
// BaiXe giữ con trỏ BangGia nên có thể đổi bảng giá lúc chạy mà không sửa mã.
class BangGia {
public:
    virtual ~BangGia() = default;

    virtual long long tinhTien(long long phutGui) const = 0;
    virtual std::string ten() const = 0;
    virtual std::string moTa() const = 0;

protected:
    // Số giờ tính phí: làm tròn LÊN theo giờ, tối thiểu 1 giờ.
    static long long soGioTinhPhi(long long phutGui);
};
