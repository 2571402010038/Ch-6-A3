# Tỷ lệ đóng góp của các thành viên – Nhóm 8, Chủ đề 6

Người phụ trách: Trần Trung Hiếu (nhóm trưởng).

Tài liệu này thay cho tỷ lệ ban đầu (24% / 19% / 19% / 19% / 19%) trong Kế hoạch phân công, theo cơ chế
"điều chỉnh tỷ lệ trước khi nộp báo cáo dựa trên khối lượng công việc thực tế và biểu đồ Contributors".

## 1. Số liệu (nhánh `main`, không tính merge commit, ngày 20/12/2026)

Tổng: **24 commit**, **2.381 dòng mã được thêm**.

| Thành viên | Tài khoản GitHub | Commit | % commit | Dòng thêm | % dòng | Tỷ lệ đóng góp |
|---|---|---|---|---|---|---|
| Trần Trung Hiếu (NT) | 2571402010038 | 9 | 37,5% | 666 | 28,0% | 33% |
| Bùi Tuấn Tài | daghsagt | 5 | 20,8% | 240 | 10,1% | 15% |
| Bùi Kim Huệ | kimhue081027-glitch | 3 | 12,5% | 472 | 19,8% | 16% |
| Quách Trà My | tramihjhj | 3 | 12,5% | 413 | 17,3% | 15% |
| Nguyễn Gia Bảo | nguyenbao29107 | 4 | 16,7% | 590 | 24,8% | 21% |
| **Tổng** | | **24** | 100% | **2.381** | 100% | **100%** |

## 2. Cách tính

Tỷ lệ đóng góp = trung bình cộng của (% số commit) và (% số dòng mã thêm), làm tròn sao cho tổng bằng 100%.

Lệnh tái lập số liệu (chạy trên nhánh `main`):

```
git log --no-merges --format="%an" | sort | uniq -c
git log --no-merges --numstat --format="A:%an"
```

Lưu ý: một số commit đầu tiên ghi tên tài khoản (`2571402010038`, `Tuấn tài`) thay cho họ tên; số liệu trên đã gộp về đúng người.

## 3. Xác nhận của nhóm

Tỷ lệ này cần được cả nhóm thống nhất trước khi nộp. Nếu có thay đổi, sửa bảng ở mục 1 và ghi lý do bên dưới.

- Ngày thống nhất: 21/12/2026
- Ý kiến thành viên: Cả nhóm đồng ý với tỷ lệ trên.
