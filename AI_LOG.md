# Nhật ký sử dụng AI (AI_LOG)

Quy định của nhóm: mỗi lần dùng AI (giải thích lỗi biên dịch, gợi ý UML, sinh ca kiểm thử…) phải ghi đủ 4 thông tin dưới đây.
Nếu cả nhóm không dùng AI, ghi rõ vào cuối tệp: "Nhóm không sử dụng công cụ AI."
Mọi thành viên phải hiểu và giải thích được đoạn mã mình phụ trách.

| Ngày | Thành viên | (1) Công cụ | (2) Câu hỏi / mục đích | (3) Phần đã tham khảo | (4) Phần tự sửa hoặc bác bỏ và lý do |
|---|---|---|---|---|---|
| 19/12/2026 | Trần Trung Hiếu | Claude  | Sinh mã khung cho `LoiBaiXe`, `ChoDo`, `BaiXe`, Makefile, CI theo bảng phân công Chủ đề 6; hướng dẫn quy trình Git/GitHub (nhánh, Pull Request, merge theo đợt) | `LoiBaiXe.h`, `ChoDo.h/.cpp`, `BaiXe.h/.cpp`, `Makefile`, `build.yml`, `docs/PHAN_CONG_MA_NGUON.md` | Đã tự biên dịch và chạy `make test` (40/40 đạt) cùng chương trình `baixe.exe`, kiểm tra menu 0..6 hoạt động. Phát hiện CI đỏ khi gộp nhiều đợt vào một PR nên tách thành PR riêng cho từng đợt (đợt 0, ChoDo, BaiXe). Đã đọc và hiểu: `ChoDo` chỉ gọi hàm ảo `kichThuocChiem()` nên không dò loại xe bằng `if/switch`; `BaiXe` ném `LoiBaiXe` khi hết chỗ, sai vé, trùng biển số."Không sửa mã, vì đã đọc và chạy kiểm thử thấy đúng yêu cầu."|  
| 20/12/2026 | Bùi Tuấn Tài | Google Gemini | Xin gợi ý cách tạo cây kế thừa `PhuongTien` → `XeMay`/`XeOTo`/`XeDien`/`XeHaiBanh`; hỏi cách viết Factory tạo phương tiện và giải thích vì sao thiết kế như vậy | `PhuongTien.h/.cpp`, `XeMay.h/.cpp`, `XeOTo.h/.cpp`, `XeDien.h/.cpp`, `XeHaiBanh.h/.cpp`, `PhuongTienFactory.h/.cpp` |Đối chiếu code với yêu cầu của đề: PhuongTien là lớp trừu tượng (có hàm ảo thuần túy kichThuocChiem(), tinhPhi(), giaVeThang(), tenLoai()), mỗi lớp con tự định nghĩa. Không sửa, vì đã đọc và chạy kiểm thử thấy đúng yêu cầu. |
