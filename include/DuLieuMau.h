// Người phụ trách: Nguyễn Gia Bảo - Báo cáo: mục 2.6 và Phụ lục C (dữ liệu mẫu)
#pragma once
#include "BaiXe.h"

// Nạp bộ dữ liệu mẫu (toàn bộ biển số là GIẢ) bằng chính các hàm nghiệp vụ của BaiXe:
//   - 3 vé tháng: VT0001 (xe máy, còn hạn), VT0002 (ô tô, ĐÃ HẾT HẠN), VT0003 (xe đạp điện, còn hạn)
//   - 5 lượt gửi đã hoàn tất trong ngày 18/12/2026 (dùng cho thống kê doanh thu, mật độ theo giờ)
//   - 3 xe đang gửi: VL0006 (xe máy), VL0007 (ô tô), VT0001 (xe máy dùng vé tháng)
void napDuLieuMau(BaiXe& bai);
