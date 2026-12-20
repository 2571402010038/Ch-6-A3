// Người phụ trách: Bùi Kim Huệ - Báo cáo: mục 2.4, 3.2, 3.3, 3.4
#pragma once
#include <memory>
#include <string>

#include "BangGia.h"
#include "PhuongTien.h"
#include "ThoiGian.h"

// Lớp TRỪU TƯỢNG gốc của cây vé:  Ve -> VeLuot -> VeThang
// Vé sở hữu phương tiện gắn với nó (unique_ptr) nên vé bị hủy thì xe cũng được giải phóng đúng cách.
class Ve {
public:
    Ve(std::string maVe, std::unique_ptr<PhuongTien> xe);
    virtual ~Ve() = default;
    Ve(const Ve&) = delete;
    Ve& operator=(const Ve&) = delete;

    const std::string& maVe() const { return maVe_; }
    const PhuongTien& xe() const { return *xe_; }
    bool dangGui() const { return dangGui_; }
    const ThoiGian& gioVao() const { return gioVao_; }

    virtual std::string loaiVe() const = 0;
    virtual long long tinhPhi(const BangGia& bangGia, const ThoiGian& ra) const = 0;
    virtual bool conHieuLuc(const ThoiGian& luc) const = 0;  // vé còn dùng được tại thời điểm luc?
    virtual bool dungLaiNhieuLan() const = 0;                // vé tháng: true, vé lượt: false

    // Ném LoiBaiXe nếu vé không được phép dùng để vào bãi.
    virtual void kiemTraDuocVao(const ThoiGian& vao) const;
    virtual void ketThucGui();
    virtual std::string thongTin() const;

    void batDauGui(const ThoiGian& vao);

protected:
    std::string maVe_;
    std::unique_ptr<PhuongTien> xe_;
    bool dangGui_;
    ThoiGian gioVao_;
};
