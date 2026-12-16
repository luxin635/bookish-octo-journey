// 第六章拓展 B：用二维数组表示两行三列座位。
// 编译标准：C++17
// 示例编译：g++ -std=c++17 -Wall -Wextra -pedantic extension_seats.cpp -o extension_seats
// 0 表示空闲，1 表示占用；显示座位图并统计空位。

#include <iostream>

namespace {
constexpr int kRows = 2;
constexpr int kCols = 3;

void showSeatMap(const int seats[kRows][kCols]) {
    std::cout << "座位图（0 = 空闲，1 = 占用）\n";
    std::cout << "        列1  列2  列3\n";
    for (int row = 0; row < kRows; ++row) {
        std::cout << "行" << (row + 1) << "      ";
        for (int col = 0; col < kCols; ++col) {
            std::cout << " " << seats[row][col] << "   ";
        }
        std::cout << "\n";
    }
}

int countFreeSeats(const int seats[kRows][kCols]) {
    int freeCount = 0;
    for (int row = 0; row < kRows; ++row) {
        for (int col = 0; col < kCols; ++col) {
            if (seats[row][col] == 0) {
                ++freeCount;
            }
        }
    }
    return freeCount;
}
}  // namespace

int main() {
    // 两行三列：第一行 1 个占用，第二行 2 个占用，共 3 个空闲。
    int seats[kRows][kCols] = {
        {1, 0, 1},
        {0, 1, 0},
    };

    std::cout << "自习室计费单 —— 第六章拓展 B（二维座位数组）\n";
    showSeatMap(seats);
    std::cout << "空闲座位数：" << countFreeSeats(seats) << "\n";
    std::cout << "占用座位数：" << (kRows * kCols - countFreeSeats(seats))
              << "\n";

    return 0;
}
