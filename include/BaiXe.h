// Người phụ trách: Trần Trung Hiếu (Nhóm trưởng) - Báo cáo: mục 2.2, 2.5, 3.4
#pragma once
#include <iosfwd>
#include <memory>
#include <string>
#include <vector>

#include "BangGia.h"
#include "ChoDo.h"
#include "ThoiGian.h"
#include "ThongKe.h"
#include "Ve.h"

// Kết quả khi xe ra khỏi bãi (dùng để in hóa đơn).
struct KetQuaRa {
    std::string maVe, bienSo, loaiXe, loaiVe, tenBangGia;
    ThoiGian vao, ra;
    long long phutGui = 0;
    long long phi = 0;
};

struct KetQuaDangKyVeThang {
    std::string maVe;
    long long phi = 0;
    ThoiGian hetHan;
};

// Lớp trung tâm: tích hợp ChoDo (ô đỗ), Ve (vector<unique_ptr<Ve>>), BangGia (Strategy), ThongKe.
// BaiXe không dùng if/switch để dò loại xe, loại vé hay loại bảng giá: mọi khác biệt đi qua hàm ảo.
class BaiXe {
public:
    explicit BaiXe(int tongSoO = 40);

    // Xe vào bằng vé lượt: cấp vé mới, trả về mã vé. Ném LoiBaiXe nếu trùng biển số hoặc hết chỗ.
    std::string xeVaoVeLuot(std::unique_ptr<PhuongTien> xe, const ThoiGian& vao);
    // Xe vào bằng vé tháng đã đăng ký (đối chiếu cả mã vé lẫn biển số).
    void xeVaoVeThang(const std::string& maVe, const std::string& bienSo, const ThoiGian& vao);
    // Xe ra: đối chiếu theo MÃ VÉ (và biển số), tính phí, giải phóng ô, ghi thống kê.
    KetQuaRa xeRa(const std::string& maVe, const std::string& bienSo, const ThoiGian& ra);
    KetQuaDangKyVeThang dangKyVeThang(std::unique_ptr<PhuongTien> xe, const ThoiGian& ngay, int soThang);

    void doiBangGia(std::unique_ptr<BangGia> bangGiaMoi);  // Strategy: đổi lúc chạy
    const BangGia& bangGia() const { return *bangGia_; }

    const ChoDo& choDo() const { return choDo_; }
    const ThongKe& thongKe() const { return thongKe_; }
    const Ve* timVe(const std::string& maVe) const;
    std::vector<const Ve*> veDangGui() const;

    void inSoDo(std::ostream& os) const;

private:
    Ve* timVeNoiBo(const std::string& maVe);
    void kiemTraBienSoChuaVao(const std::string& bienSo) const;
    static std::string taoMaVe(const std::string& tienTo, int so);

    ChoDo choDo_;
    std::vector<std::unique_ptr<Ve>> dsVe_;
    std::unique_ptr<BangGia> bangGia_;
    ThongKe thongKe_;
    int demVeLuot_;
    int demVeThang_;
};
