// Người phụ trách: Bùi Kim Huệ
#pragma once
#include "Ve.h"

// Vé lượt: dùng MỘT lần. Phí = phí của phương tiện (gọi hàm ảo của xe) theo thời gian gửi.
class VeLuot : public Ve {
public:
    VeLuot(std::string maVe, std::unique_ptr<PhuongTien> xe);

    std::string loaiVe() const override;
    long long tinhPhi(const BangGia& bangGia, const ThoiGian& ra) const override;
    bool conHieuLuc(const ThoiGian& luc) const override;
    bool dungLaiNhieuLan() const override;
    void kiemTraDuocVao(const ThoiGian& vao) const override;
    void ketThucGui() override;

protected:
    bool daDung_;  // protected: VeThang (lớp con) cần biết/điều khiển trạng thái này
};
