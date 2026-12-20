# Phân chia mã nguồn Chủ đề 6 – Nhóm 8

Tài liệu này ghi rõ **tệp nào do ai phụ trách**, tệp nào phụ thuộc tệp nào, và **thứ tự đưa vào nhánh `dev`**.
Mỗi tệp `.h`/`.cpp` đều có dòng đầu "Người phụ trách: …".

## 1. Bảng phân công tệp

| Thành viên | Tệp phụ trách | Mục báo cáo liên quan |
|---|---|---|
| **Trần Trung Hiếu** (nhóm trưởng) | `LoiBaiXe.h`, `ChoDo.h/.cpp`, `BaiXe.h/.cpp`; `Makefile`, `.gitignore`, `.github/workflows/build.yml` | 2.2, 2.3, 3.4, Chương 5, 6 |
| **Bùi Tuấn Tài** | `PhuongTien`, `XeHaiBanh`, `XeMay`, `XeDien`, `XeOTo`, `PhuongTienFactory` (mỗi lớp một cặp `.h/.cpp`) | Chương 1, 2.2, 2.4, 3.3, Phụ lục A |
| **Bùi Kim Huệ** | `ThoiGian`, `BangGia`, `BangGiaTheoGio`, `BangGiaTheoLuot`, `BangGiaBacThang`, `Ve`, `VeLuot`, `VeThang` | 2.3, 2.5, 3.2, 3.4 |
| **Quách Trà My** | `DinhDang`, `InputHelper`, `main.cpp` | 2.1, 2.6, 3.1, 3.5, 3.6 |
| **Nguyễn Gia Bảo** | `ThongKe`, `DuLieuMau`, `tests/` (`test_main.cpp`, `kich_ban/`, `CA_KIEM_THU.md`) | Chương 4, Tài liệu tham khảo, Phụ lục C |

## 2. Sơ đồ phụ thuộc (A → B nghĩa là A cần B để biên dịch)

```
main.cpp ───────────► BaiXe, DuLieuMau, InputHelper, DinhDang, PhuongTienFactory, BangGia*
DuLieuMau ──────────► BaiXe, PhuongTienFactory
BaiXe ──────────────► ChoDo, Ve*, BangGia*, ThongKe, LoiBaiXe, DinhDang
ChoDo ──────────────► PhuongTien, LoiBaiXe, DinhDang
Ve, VeLuot, VeThang ► PhuongTien, BangGia, ThoiGian, LoiBaiXe
PhuongTienFactory ──► XeDien, XeMay, XeOTo, LoiBaiXe
XeOTo / XeHaiBanh ──► PhuongTien ;  XeMay ► XeHaiBanh ;  XeDien ► XeMay
PhuongTien ─────────► BangGia
BangGia* ───────────► DinhDang
ThongKe ────────────► ThoiGian, DinhDang
```

## 3. Thứ tự đưa vào `dev` (để CI không báo đỏ vì thiếu tệp)

| Đợt | Ai – nội dung | Cần có sẵn trong `dev` |
|---|---|---|
| 0 | Hiếu: `Makefile`, `.gitignore`, `build.yml`, `LoiBaiXe.h` | – |
| 1 | My: `DinhDang`, `InputHelper`; Huệ: `ThoiGian` | đợt 0 |
| 2 | Huệ: `BangGia` + 3 chiến lược; Bảo: `ThongKe` | đợt 1 |
| 3 | Tài: cây phương tiện + `PhuongTienFactory` | đợt 2 |
| 4 | Huệ: cây vé; Hiếu: `ChoDo` | đợt 3 |
| 5 | Hiếu: `BaiXe` | đợt 4 |
| 6 | Bảo: `DuLieuMau`, `tests/`; My: `main.cpp` | đợt 5 |

Trong lúc chờ, mỗi người vẫn làm trên nhánh riêng và **tự biên dịch cục bộ** bằng cách chép sẵn các tệp phụ thuộc về máy (không commit chúng).
Nếu thấy chậm, nhóm có thể gộp đợt (ví dụ Đợt 1 + 2) miễn là PR sau không vào `dev` trước PR mà nó phụ thuộc.

## 4. Quy tắc thiết kế xuyên suốt (để giải thích khi vấn đáp)

- **Không dò loại bằng if/switch**: `ChoDo`, `BaiXe`, `Ve*` chỉ gọi hàm ảo `kichThuocChiem()`, `tinhPhi()`, `giaVeThang()`, `conHieuLuc()`, `dungLaiNhieuLan()`. Chỉ `PhuongTienFactory::tao` có `switch` (đúng vai trò Factory).
- **Strategy**: `BangGia` đổi được lúc chạy (`BaiXe::doiBangGia`), không sửa mã nơi khác.
- **Đối chiếu theo mã vé**: `BaiXe::xeRa` tìm vé theo mã, rồi so biển số khai báo với biển số ghi trên vé; trùng biển số đang gửi bị chặn.
- **An toàn lỗi**: mọi kiểm tra chạy xong rồi mới thay đổi trạng thái, nên khi ném `LoiBaiXe` bãi không bị "dở dang".
- **Quy ước nghiệp vụ tự đặt** (ghi vào Chương 1): 1 tháng vé = 30 ngày; ô tô chiếm 4 ô liền nhau; phí xe điện giảm 20%; phí ô tô = đơn giá × 4; giá vé tháng 100.000 / 80.000 / 1.200.000 đ; chỉ tính mật độ cho lượt đã hoàn tất.

## 5. Ghi AI_LOG.md

Phần mã này được tạo với sự hỗ trợ của AI (Claude). Theo quy định của nhóm, mỗi người **ghi vào AI_LOG.md** đủ 4 mục cho phần mình dùng:
(1) công cụ, (2) câu hỏi/mục đích, (3) phần đã tham khảo, (4) phần tự sửa hoặc bác bỏ và lý do. Ví dụ dòng cho một thành viên:

| Ngày | Thành viên | Công cụ | Câu hỏi / mục đích | Phần đã tham khảo | Phần tự sửa / bác bỏ và lý do |
|---|---|---|---|---|---|
| 19/12/2026 | (tên bạn) | Claude | Sinh mã khung cho phần … của Chủ đề 6 theo bảng phân công | Các tệp … | (tự điền sau khi đọc và chỉnh, ví dụ: đổi hệ số phí ô tô, đổi thông báo lỗi…) |

Mọi thành viên phải đọc, chạy thử và giải thích được từng dòng mã mình phụ trách trước khi commit.
