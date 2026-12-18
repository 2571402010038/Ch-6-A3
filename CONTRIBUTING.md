# Quy ước làm việc nhóm

## 1. Mô hình nhánh

| Nhánh | Vai trò | Ai được đẩy trực tiếp |
|---|---|---|
| `main` | Bản ổn định, biên dịch được, dùng để nộp | Chỉ nhóm trưởng, qua merge từ `dev` |
| `dev` | Nhánh tích hợp của cả nhóm | Không ai đẩy trực tiếp, chỉ merge qua Pull Request |
| `feature/...`, `fix/...`, `docs/...` | Nhánh làm việc của từng người | Chủ nhánh |

Đặt tên nhánh: `feature/<tên>-<nội-dung>`, ví dụ `feature/tai-cay-phuongtien`, `feature/hue-thoigian-ve-banggia`,
`feature/my-menu-input`, `feature/bao-thongke`, `feature/hieu-baixe-chodo`.

## 2. Quy ước commit

Cú pháp: `<loại>(<phạm vi>): <mô tả ngắn>`

| Loại | Dùng khi |
|---|---|
| `feat` | thêm chức năng hoặc lớp mới |
| `fix` | sửa lỗi |
| `refactor` | sửa cấu trúc mã, không đổi hành vi |
| `test` | thêm hoặc sửa kiểm thử |
| `docs` | sửa tài liệu, README, báo cáo |
| `chore` | việc lặt vặt (cấu hình, .gitignore…) |

Ví dụ: `feat(BaiXe): kiểm tra chỗ trống qua kichThuocChiem()`, `fix(ThoiGian): sửa operator- khi qua nửa đêm`.

Mỗi commit chỉ chứa một thay đổi trọn vẹn, biên dịch được.

## 3. Quy trình cho từng thành viên

```
git switch dev
git pull origin dev
git switch -c feature/<tên>-<nội-dung>
# ... code, biên dịch thử ...
git add <các tệp>
git commit -m "feat(<phạm vi>): <mô tả>"
git push -u origin feature/<tên>-<nội-dung>
```

Sau đó mở Pull Request trên GitHub: **base = `dev`**, compare = nhánh của bạn, điền mẫu PR, gán nhóm trưởng làm reviewer.
Nhận góp ý thì sửa tiếp trên cùng nhánh rồi push lại, không mở PR mới.

## 4. Cấu hình git (bắt buộc)

```
git config user.name  "Họ và tên"
git config user.email "email đã thêm trong tài khoản GitHub của bạn"
```

Nếu email commit không khớp với email của tài khoản GitHub, commit sẽ không được tính cho bạn trong Insights → Contributors.

## 5. Quy ước mã nguồn

- Mỗi lớp một cặp `include/TenLop.h` và `src/TenLop.cpp`; riêng `main.cpp` nằm trong `src/`.
- Dùng `#pragma once`. Không đặt `using namespace std;` trong tệp `.h`.
- Lớp cơ sở có hàm hủy ảo. Hàm không đổi trạng thái đối tượng khai báo `const`. Hàm ghi đè dùng `override`.
- Quản lý đối tượng bằng `std::unique_ptr`, không dùng `new`/`delete` trần.
- Chỗ cần phân biệt loại phương tiện, vé, bảng giá thì gọi hàm ảo, không dò loại bằng if/switch.
- Biên dịch bằng `-std=c++17`, không để lại warning do mình gây ra.

## 6. Phân công tệp (để tránh xung đột merge)

| Thành viên | Phụ trách |
|---|---|
| Trần Trung Hiếu | `BaiXe`, `ChoDo`, tích hợp hệ thống |
| Bùi Tuấn Tài | `PhuongTien`, `XeHaiBanh`, `XeMay`, `XeDien`, `XeOTo`, `PhuongTienFactory` |
| Bùi Kim Huệ | `ThoiGian`, `Ve`, `VeLuot`, `VeThang`, `BangGia`, `BangGiaTheoGio`, `BangGiaTheoLuot`, `BangGiaBacThang` |
| Quách Trà My | `InputHelper`, `main.cpp` |
| Nguyễn Gia Bảo | thống kê doanh thu, mật độ sử dụng, dữ liệu mẫu, `tests/` (ghi tên tệp vào đây khi đã đặt) |

Cần sửa tệp của người khác thì báo họ trước, hoặc nhờ họ sửa.

## 7. Review Pull Request (nhóm trưởng)

Checklist khi review:

1. Mục "Build" của PR đã xanh (hoặc tự biên dịch được bằng `-std=c++17`).
2. PR trỏ vào `dev`, chỉ chứa tệp thuộc phần của người gửi.
3. Đúng yêu cầu của Chủ đề 6: hàm ảo `tinhPhi()`, `kichThuocChiem()`; `BaiXe` không dò loại xe bằng if; đối chiếu theo mã vé chứ không chỉ biển số.
4. Mã sạch: hàm hủy ảo, `const`, `unique_ptr`, không `using namespace std;` trong `.h`, danh sách khởi tạo ở hàm tạo.
5. Nhập liệu an toàn (nhập chữ, rỗng, ngoài phạm vi không làm treo chương trình), lỗi nghiệp vụ báo rõ rồi quay lại menu.
6. Commit đúng quy ước, AI_LOG.md đã được ghi nếu có dùng AI.
7. Góp ý cụ thể theo từng dòng mã. Đạt thì Approve và merge bằng **Create a merge commit** (không dùng Squash hoặc Rebase, để số commit của từng người được giữ nguyên). Xóa nhánh feature sau khi merge.

## 8. Đưa `dev` vào `main`

Khi `dev` biên dịch sạch và menu chạy ổn: mở PR `dev` → `main`, merge bằng merge commit.
Insights → Contributors của GitHub chỉ tính commit trên nhánh mặc định (`main`), nên phải merge `dev` vào `main` trước khi chụp ảnh nộp báo cáo.
