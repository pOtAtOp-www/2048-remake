#ifndef BOARD_H
#define BOARD_H

#include <array>
#include <random>
#include <vector>
#include <utility>

enum class Direction
{
    kLeft,
    kRight,
    kUp,
    kDown
};

class Board
{
public:
    Board();
    void print() const;
    bool spawnRandomTile();
    bool move(Direction direction);
    bool canMove() const; // 是否还有空格或相邻可合并的格子
    // for tesing
    bool SetCellAt(int row, int col, int value);
    int score() const;

private:
    static constexpr int kSize = 4;
    // 棋盘大小
    std::array<std::array<int, kSize>, kSize> cells_;
    // 存储此时的棋盘状态

    static std::array<int, kSize> compressLine(const std::array<int, kSize> &line); // 压缩行
    std::array<int, kSize> extractLine(Direction direction, int lineIndex) const;   // 读取行
    void writeBackLine(Direction direction, int lineIndex, const std::array<int, kSize> &line); // 写回cells_
};

#endif