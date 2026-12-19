// Người phụ trách: Bùi Kim Huệ
#include "BangGia.h"

long long BangGia::soGioTinhPhi(long long phutGui) {
    if (phutGui <= 0) return 1;
    return (phutGui + 59) / 60;
}
