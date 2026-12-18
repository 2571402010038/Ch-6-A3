# Quản lý bãi đỗ xe (Chủ đề 6)

Bài tập lớn học phần **Lập trình hướng đối tượng (INF211)** – Trường ĐHSP Hà Nội 2, Viện Công nghệ thông tin.
Nhóm 8 – Giảng viên hướng dẫn: Trần Tuấn Vinh.

## Thành viên

| Họ và tên | Mã SV | Vai trò |
|---|---|---|
| Trần Trung Hiếu | 257140210038 | Nhóm trưởng (kiến trúc, GitHub, `BaiXe`, `ChoDo`) |
| Bùi Tuấn Tài | 257140210126 | Cây phương tiện, `PhuongTienFactory` |
| Bùi Kim Huệ | 257140210040 | `ThoiGian`, cây vé, `BangGia` (Strategy) |
| Quách Trà My | 257140210076 | `InputHelper`, menu `main.cpp` |
| Nguyễn Gia Bảo | 257480201014 | Thống kê, dữ liệu mẫu, kiểm thử |

## Cấu trúc thư mục

```
include/   các tệp tiêu đề (.h), mỗi lớp một tệp, tên tệp trùng tên lớp
src/       các tệp cài đặt (.cpp) và main.cpp
data/      dữ liệu mẫu
docs/      sơ đồ UML, ảnh chụp màn hình, tài liệu
tests/     kịch bản và kết quả kiểm thử
```

## Biên dịch và chạy

Yêu cầu: trình biên dịch g++ hỗ trợ C++17.

**Dòng lệnh**

```
g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -o baixe
./baixe          (Windows: baixe.exe)
```

**Make**

```
make
make run
```

**Dev-C++**: Tools → Compiler Options → Settings → Code Generation → Language standard (-std) chọn ISO C++17
(hoặc thêm `-std=c++17` vào ô "Add the following commands when calling the compiler"), rồi thêm đường dẫn `include` vào Include Directories.

## Chức năng (menu lặp, 0. Thoát)

1. Xe vào
2. Xe ra và tính phí
3. Đăng ký vé tháng
4. Xem sơ đồ chỗ đỗ
5. Đổi bảng giá
6. Thống kê doanh thu

<!-- TODO (Bùi Tuấn Tài – Phụ lục A): bổ sung ví dụ chạy và dữ liệu mẫu khi code hoàn thiện. -->

## Làm việc nhóm

Quy ước nhánh, commit và quy trình Pull Request: xem [CONTRIBUTING.md](CONTRIBUTING.md).
Nhật ký dùng AI: xem [AI_LOG.md](AI_LOG.md).
