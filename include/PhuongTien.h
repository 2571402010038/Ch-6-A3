// Người phụ trách: Bùi Tuấn Tài - Báo cáo: mục 2.4 (Cây kế thừa), 3.2, 3.3, 3.4
#pragma once
#include <string>

#include "BangGia.h"

// Lớp TRỪU TƯỢNG gốc của cây phương tiện.
// Cây: PhuongTien -> XeHaiBanh -> XeMay -> XeDien   và nhánh   PhuongTien -> XeOTo
class PhuongTien {
public:
    explicit PhuongTien(std::string bienSo);
    virtual ~PhuongTien() = default;  // hàm hủy ảo: xóa qua con trỏ lớp cơ sở vẫn đúng

    // Đối tượng đa hình không được sao chép (tránh "cắt lát" đối tượng); dùng unique_ptr để chuyển quyền sở hữu.
    PhuongTien(const PhuongTien&) = delete;
    PhuongTien& operator=(const PhuongTien&) = delete;

    const std::string& bienSo() const { return bienSo_; }

    // Các phương thức ảo thuần túy: mỗi nhánh của cây BẮT BUỘC tự định nghĩa.
    virtual int kichThuocChiem() const = 0;  // số ô đỗ xe chiếm (xe máy 1, ô tô 4)
    virtual long long tinhPhi(const BangGia& bangGia, long long phutGui) const = 0;
    virtual long long giaVeThang() const = 0;
    virtual std::string tenLoai() const = 0;

    virtual std::string moTa() const;  // ảo thường: lớp con có thể ghi đè hoặc dùng lại

protected:
    std::string bienSo_;  // protected: lớp con đọc được, bên ngoài chỉ đọc qua bienSo()
};
