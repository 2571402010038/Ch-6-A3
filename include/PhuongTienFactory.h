// Người phụ trách: Bùi Tuấn Tài - Báo cáo: mục 2.5 (Factory)
#pragma once
#include <memory>
#include <string>

#include "PhuongTien.h"

enum class LoaiXe { XeDien = 1, XeMay = 2, OTo = 3 };

// Mẫu Factory: nơi DUY NHẤT biết cách tạo từng loại xe cụ thể. Phần còn lại của chương trình
// chỉ làm việc với con trỏ PhuongTien nên thêm loại xe mới chỉ cần sửa lớp này.
class PhuongTienFactory {
public:
    // Ném LoiBaiXe nếu biển số sai định dạng.
    static std::unique_ptr<PhuongTien> tao(LoaiXe loai, const std::string& bienSo);

    // Định dạng biển số GIẢ hợp lệ: 2 chữ số + chữ cái in hoa (+ 1 chữ cái/số) + '-' + 3 số + '.' + 2 số.
    // Ví dụ: 30A-123.45 (ô tô), 29B1-123.45 (xe máy).
    static bool hopLeBienSo(const std::string& bienSo);
    static std::string chuanHoaBienSo(const std::string& bienSo);  // cắt khoảng trắng, in hoa
    static std::string sinhBienSoGia(LoaiXe loai);                  // sinh biển số giả hợp lệ
};
