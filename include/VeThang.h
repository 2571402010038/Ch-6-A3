// Người phụ trách: Bùi Kim Huệ
#pragma once
#include "VeLuot.h"

// Vé tháng "là một" vé lượt (vẫn ghi giờ vào/ra từng lần gửi) nhưng dùng lại được nhiều lần
// trong thời hạn và miễn phí gửi. Một tháng quy ước 30 ngày.
class VeThang : public VeLuot {
public:
    VeThang(std::string maVe, std::unique_ptr<PhuongTien> xe, const ThoiGian& ngayDangKy, int soThang);

    long long phiDangKy() const;  // = giá vé tháng của loại xe x số tháng
    const ThoiGian& ngayDangKy() const { return ngayDangKy_; }
    const ThoiGian& hetHan() const { return hetHan_; }

    std::string loaiVe() const override;
    long long tinhPhi(const BangGia& bangGia, const ThoiGian& ra) const override;
    bool conHieuLuc(const ThoiGian& luc) const override;
    bool dungLaiNhieuLan() const override;
    void kiemTraDuocVao(const ThoiGian& vao) const override;
    void ketThucGui() override;
    std::string thongTin() const override;

private:
    ThoiGian ngayDangKy_;
    ThoiGian hetHan_;
    int soThang_;
};
