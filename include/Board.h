#ifndef BOARD_H
#define BOARD_H

#include <array>
#include <random>
#include <vector>
#include <utility>

class Board{
public:
    Board();
    void print() const;
    bool spawnRandomTile();

private:
    static constexpr int kSize = 4;
    //棋盘大小
    std::array<std::array<int, kSize>, kSize> cells_;
    //存储此时的棋盘状态
};

#endif