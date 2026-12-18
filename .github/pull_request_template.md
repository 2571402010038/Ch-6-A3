## Mô tả
<!-- Làm gì và vì sao? 1–3 câu. -->

## Phần phân công liên quan
<!-- Ví dụ: Cây phương tiện (Bùi Tuấn Tài) -->

## Các tệp thay đổi chính
-

## Checklist trước khi mở PR
- [ ] Đã `git pull origin dev` và giải quyết xung đột (nếu có)
- [ ] Biên dịch không lỗi: `g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -o baixe`
- [ ] Đã chạy thử, chức năng liên quan hoạt động
- [ ] Chỉ sửa tệp thuộc phần mình; nếu sửa tệp của người khác thì đã báo trong nhóm
- [ ] Lớp cơ sở có hàm hủy ảo; hàm không đổi trạng thái đối tượng được khai báo `const`
- [ ] Dùng `unique_ptr`, không `new`/`delete` trần
- [ ] Không có `using namespace std;` trong tệp `.h`
- [ ] Chỗ cần phân biệt loại đối tượng dùng hàm ảo, không dò loại bằng if/switch
- [ ] Commit đúng quy ước (xem CONTRIBUTING.md)
- [ ] Đã ghi AI_LOG.md nếu có dùng AI

## Ảnh chạy thử (nếu có)
