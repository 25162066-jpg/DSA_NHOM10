#include "cli.h"
#include <iostream>
namespace clinic {
CLI::CLI(ClinicEngine& engine,Storage& storage):engine_(engine),storage_(storage){}
void CLI::showMenu() const {
    std::cout << "\n=== CLINIC DSA ===\n"
              << "1. Tra cuu benh nhan\n"
              << "2. Them luot kham thuong\n"
              << "3. Them luot cap cuu\n"
              << "4. Goi benh nhan tiep theo\n"
              << "0. Thoat\n";
}
void CLI::run() {
    // TODO(Nghĩa): hoàn thiện nhập/xuất; không truy cập DSA trực tiếp.
    showMenu();
}
}
