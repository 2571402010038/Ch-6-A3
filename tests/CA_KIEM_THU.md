# Bảng ca kiểm thử – Chủ đề 6 (Chương 4 báo cáo)

- **KT01–KT40**: chạy tự động bằng `make test` (tệp `tests/test_main.cpp`). Kết quả khi chạy ngày 19/12/2026: **40/40 đạt**.
- **KT41–KT53**: chạy bằng tệp nhập trong `tests/kich_ban/`. Cách chạy:
  - Linux/macOS: `./baixe < tests/kich_ban/KB1_nhap_sai_menu.txt`
  - Windows PowerShell: `Get-Content tests\kich_ban\KB1_nhap_sai_menu.txt | .\baixe.exe`
- Cột "Kết quả thực tế" ghi theo lần chạy ngày 19/12/2026. **Nhóm chạy lại trên máy mình và chụp ảnh màn hình trước khi nộp.**
- Mọi ca dùng dữ liệu mẫu (`napDuLieuMau`) khi có ghi "dữ liệu mẫu": VT0001 (xe máy, còn hạn), VT0002 (ô tô, hết hạn 31/10/2026), VT0003; VL0006 (xe máy 29B1-555.55) và VL0007 (ô tô 30A-888.88) đang gửi; bảng giá mặc định theo giờ 3.000 đ.

| Mã | Chức năng | Dữ liệu vào | Kết quả mong đợi | Kết quả thực tế | Đạt |
|---|---|---|---|---|---|
| KT01 | ThoiGian – năm nhuận | 29/02 của các năm 2024, 2000, 2025, 2100 | 2024 và 2000 hợp lệ; 2025 và 2100 không hợp lệ | Như mong đợi | ✓ |
| KT02 | ThoiGian – operator- | 01/03 trừ 28/02 của năm 2024 và 2025 | 2880 phút (năm nhuận); 1440 phút | Như mong đợi | ✓ |
| KT03 | ThoiGian – operator< | 18/12/2026 23:59 và 19/12/2026 00:00; hai thời điểm bằng nhau | Trước < sau đúng; bằng nhau thì < sai | Như mong đợi | ✓ |
| KT04 | ThoiGian – cộng phút | 31/12/2026 23:30 + 45 phút | 01/01/2027 00:15 | Như mong đợi | ✓ |
| KT05 | ThoiGian – lỗi | Tháng 13; ngày 31/04; giờ 24 | Ném `std::invalid_argument` | Như mong đợi | ✓ |
| KT06 | Giá theo giờ – biên | 0 phút; 60 phút | Cùng 3.000 đ (tối thiểu 1 giờ) | Như mong đợi | ✓ |
| KT07 | Giá theo giờ | 61 phút | 6.000 đ (làm tròn lên 2 giờ) | Như mong đợi | ✓ |
| KT08 | Giá theo lượt | 1 phút; 600 phút | Cùng 5.000 đ | Như mong đợi | ✓ |
| KT09 | Giá bậc thang | 60; 180; 150 phút | 5.000; 9.000; 9.000 đ | Như mong đợi | ✓ |
| KT10 | Bảng giá – lỗi | Giá −1; bậc thang giờ đầu 2.000, giờ sau 5.000 | Ném `std::invalid_argument` | Như mong đợi | ✓ |
| KT11 | Đa hình kichThuocChiem() | Xe máy, xe đạp điện, ô tô | 1; 1; 4 ô | Như mong đợi | ✓ |
| KT12 | Đa hình tinhPhi() | 120 phút, bảng theo giờ | Xe máy 6.000; xe điện 4.800; ô tô 24.000 đ | Như mong đợi | ✓ |
| KT13 | Giá vé tháng theo loại xe | Ba loại xe | 100.000; 80.000; 1.200.000 đ | Như mong đợi | ✓ |
| KT14 | Kiểm tra biển số | 29B1-123.45; 30A-999.99; abc; rỗng; 29b1-123.45; 30A-12345; "  29b1-123.45 " (sau chuẩn hóa) | Đúng; đúng; sai; sai; sai; sai; đúng | Như mong đợi | ✓ |
| KT15 | Sinh biển số giả | 180 biển số (3 loại xe) | Tất cả hợp lệ | Như mong đợi | ✓ |
| KT16 | Factory – lỗi | Biển số "BIENSOSAI" | Ném `LoiBaiXe` | Như mong đợi | ✓ |
| KT17 | ChoDo – ô tô | Bãi 8 ô, 1 ô tô | Chiếm ô 1–4, còn trống 4 | Như mong đợi | ✓ |
| KT18 | ChoDo – biên | Bãi 8 ô có 5 xe máy, thêm 1 ô tô (cần 4, còn 3) | `LoiBaiXe`; vẫn 5 ô đang dùng | Như mong đợi | ✓ |
| KT19 | ChoDo – đầy bãi | Bãi 2 ô, vào 3 xe máy | Xe thứ 3 bị từ chối | Như mong đợi | ✓ |
| KT20 | ChoDo – trả chỗ | Trả VL0001 rồi cho xe khác vào; trả VL9999 | Xe khác vào được; VL9999 ném `LoiBaiXe` | Như mong đợi | ✓ |
| KT21 | ChoDo – phân mảnh | Bãi 8 ô đầy, trả ô 2, 4, 6, 8 | 4 ô trống nhưng ô tô bị từ chối; xe máy vẫn vào | Như mong đợi | ✓ |
| KT22 | BaiXe – vào/ra | Xe máy 08:00–09:30, bảng bậc thang | 7.000 đ; ô được giải phóng | Như mong đợi | ✓ |
| KT23 | BaiXe – trùng biển số | Xe đang gửi vào lần nữa cùng biển số | `LoiBaiXe` | Như mong đợi | ✓ |
| KT24 | BaiXe – đối chiếu mã vé | Ra bằng mã vé đúng nhưng biển số khác | `LoiBaiXe`; xe vẫn đang gửi | Như mong đợi | ✓ |
| KT25 | BaiXe – vé không tồn tại | Mã vé VL9999 | `LoiBaiXe` | Như mong đợi | ✓ |
| KT26 | BaiXe – biên thời gian | Giờ ra 07:59, giờ vào 08:00 | `LoiBaiXe`; xe vẫn đang gửi | Như mong đợi | ✓ |
| KT27 | BaiXe – dùng lại vé lượt | Cho cùng một vé ra lần thứ 2 | `LoiBaiXe` | Như mong đợi | ✓ |
| KT28 | Vé tháng còn hạn | Vào/ra 2 lần (4 giờ, 9 giờ) | Phí 0 đ cả hai lần; dùng lại được | Như mong đợi | ✓ |
| KT29 | Vé tháng hết hạn | Vé hết hạn 31/10/2026, vào 18/12/2026 | `LoiBaiXe`; không chiếm ô | Như mong đợi | ✓ |
| KT30 | Đăng ký vé tháng trùng | Cùng biển số khi vé cũ còn hạn; sau khi hết hạn | Lần đầu `LoiBaiXe`; sau hết hạn đăng ký được (VT0002) | Như mong đợi | ✓ |
| KT31 | Strategy lúc chạy | Vào bảng theo giờ, đổi sang theo lượt, ra sau 2 giờ | 5.000 đ; tên bảng giá "Theo lượt" | Như mong đợi | ✓ |
| KT32 | Doanh thu theo ngày (map) | 2 lượt ngày 18/12 (3.000 + 6.000), 1 lượt ngày 19/12 (3.000) | 18/12 = 9.000; 19/12 = 3.000; tổng 12.000; ngày 20/12 = 0 | Như mong đợi | ✓ |
| KT33 | Mật độ theo giờ | Bãi 10 ô, xe máy 08:30–10:30 | Giờ 8 = 5%; giờ 9 = 10%; giờ 10 = 5%; giờ 7, 11 = 0% | Như mong đợi | ✓ |
| KT34 | Mật độ – ô tô | Bãi 10 ô, ô tô 09:00–10:00 | Giờ 9 = 40% | Như mong đợi | ✓ |
| KT35 | Doanh thu vé tháng | Đăng ký xe máy 1 tháng và xe điện 2 tháng cùng ngày | 100.000 + 2 × 80.000 = 260.000 đ | Như mong đợi | ✓ |
| KT36 | Vé tháng – khớp biển số | Mã vé tháng với biển số khác; mã vé lượt dùng ở cửa vé tháng | Cả hai ném `LoiBaiXe` | Như mong đợi | ✓ |
| KT37 | Vé tháng hết hạn khi đang gửi | Hết hạn 08:00, xe vào 07:00 ra 10:00 | Tính như vé lượt: 3 giờ = 9.000 đ | Như mong đợi | ✓ |
| KT38 | Định dạng tiền | 0; 12000; 1200000 | "0 đ"; "12.000 đ"; "1.200.000 đ" | Như mong đợi | ✓ |
| KT39 | Đọc số nguyên | "123"; "-5"; "abc"; rỗng; "12a"; số 19 chữ số | Đúng; đúng; sai; sai; sai; sai | Như mong đợi | ✓ |
| KT40 | Phí bậc thang theo loại xe | 61 phút (2 giờ = 7.000) | Xe máy 7.000; xe điện 5.600; ô tô 28.000 đ | Như mong đợi | ✓ |
| KT41 | Menu – nhập chữ (KB1) | Nhập `abc` ở menu chính | Báo "không phải là số nguyên", hiện lại câu hỏi | Như mong đợi | ✓ |
| KT42 | Menu – nhập rỗng (KB1) | Nhấn Enter không nhập gì | Báo "Không được để trống", không treo | Như mong đợi | ✓ |
| KT43 | Menu – ngoài phạm vi (KB1) | Nhập `99` rồi `-1`, sau đó `0` | Báo "từ 0 đến 6" cả hai lần; `0` thì "Tạm biệt!" | Như mong đợi | ✓ |
| KT44 | Xe vào – biển số sai/rỗng (KB2) | Loại xe máy; nhập `abc`, rỗng, rồi `29B1-999.99`; giờ vào 18/12/2026 20:00 | Báo sai định dạng; báo rỗng; cấp VL0008, đỗ từ ô số 7 | Như mong đợi | ✓ |
| KT45 | Xe ra – tính phí, hóa đơn (KB2) | Mã vé ` VL0008 ` (thừa dấu cách), biển số `29B1-999.99`, ra 22:10 | "2 giờ 10 phút", phí 9.000 đ; còn trống 34/40 ô | Như mong đợi | ✓ |
| KT46 | Xe ra – sai biển số (KB3) | VL0006 với biển số 30A-000.00 | `[LỖI NGHIỆP VỤ]` không khớp vé; quay lại menu | Như mong đợi | ✓ |
| KT47 | Xe ra – vé không tồn tại (KB3) | Mã vé VL9999 | `[LỖI NGHIỆP VỤ]` không tìm thấy vé | Như mong đợi | ✓ |
| KT48 | Xe ra – giờ ra sớm hơn giờ vào (KB3) | VL0006 ra 18/12/2026 07:00 (vào 08:00) | `[LỖI NGHIỆP VỤ]` giờ ra sớm hơn giờ vào | Như mong đợi | ✓ |
| KT49 | Xe vào – vé tháng hết hạn (KB3) | VT0002, biển số 30A-222.22, vào 18/12/2026 09:00 | `[LỖI NGHIỆP VỤ]` vé hết hạn ngày 31/10/2026 | Như mong đợi | ✓ |
| KT50 | Đổi bảng giá sai (KB4) | Bậc thang: giờ đầu 1.000, giờ sau 2.000 | `[LỖI DỮ LIỆU]`; giữ bảng giá cũ | Như mong đợi | ✓ |
| KT51 | Thống kê doanh thu (KB4) | Dữ liệu mẫu | 4 ngày; 18/12/2026 = 112.800 đ; tổng 1.492.800 đ | Như mong đợi | ✓ |
| KT52 | Mật độ theo giờ (KB4) | Ngày 18/12/2026, bãi 40 ô | Giờ 08 = 13,8%; giờ 09 = 14,2%; giờ 17–18 = 10,0% | Như mong đợi | ✓ |
| KT53 | Hết dữ liệu nhập (KB5) | Tệp nhập kết thúc giữa chừng | In "Không còn dữ liệu nhập", thoát, không treo | Như mong đợi | ✓ |

## Tự đánh giá chức năng theo đề

| Chức năng của đề | Mức độ |
|---|---|
| Xe vào (cấp vé, kiểm tra chỗ trống) | Hoàn thành |
| Xe ra và tính phí theo thời gian gửi | Hoàn thành |
| Đăng ký vé tháng | Hoàn thành |
| Xem sơ đồ chỗ đỗ | Hoàn thành |
| Đổi bảng giá (theo giờ / theo lượt / bậc thang) | Hoàn thành |
| Thống kê doanh thu theo ngày | Hoàn thành |
| Mức độ sử dụng bãi theo giờ | Hoàn thành (chỉ tính lượt đã hoàn tất) |
| Lưu dữ liệu ra tệp | Chưa làm (đề không bắt buộc) |
