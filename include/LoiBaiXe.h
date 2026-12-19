// Người phụ trách: Trần Trung Hiếu (Nhóm trưởng) - Báo cáo: mục 3.5 (xử lý lỗi nghiệp vụ)
#pragma once
#include <stdexcept>
#include <string>

// Ngoại lệ dùng cho MỌI lỗi nghiệp vụ của bãi xe (hết chỗ, sai vé, trùng biển số...).
// Menu bắt ngoại lệ này, in thông điệp rõ ràng rồi quay lại menu (không làm chương trình dừng).
class LoiBaiXe : public std::runtime_error {
public:
    explicit LoiBaiXe(const std::string& thongDiep) : std::runtime_error(thongDiep) {}
};
