#include "Board.h"

#include <iostream>
#include <random>
#include <vector>
#include <array>
#include <utility>

Board::Board()
{
    for (int row = 0; row < kSize; ++row)
    {
        for (int col = 0; col < kSize; ++col)
        {
            cells_[row][col] = 0;
        }
    }
}

void Board::print() const
{
    for (int row = 0; row < kSize; ++row)
    {
        for (int col = 0; col < kSize; ++col)
        {
            std::cout << cells_[row][col] << " ";
        }
        std::cout << "\n";
    }
}

bool Board::spawnRandomTile()
{
    std::vector<std::pair<int, int>> emptyCells;
    for (int row = 0; row < kSize; ++row)
    {
        for (int col = 0; col < kSize; ++col)
        {
            if (cells_[row][col] == 0)
            {
                emptyCells.push_back({row, col});
            }
        }
    }

    if (emptyCells.empty())
    {
        return false;
    }

    int indexMax = static_cast<int>(emptyCells.size()) - 1;

    std::mt19937 engine(std::random_device{}()); // 启用随机数引擎

    std::uniform_int_distribution<int> cellDist(0, indexMax);
    int pick = cellDist(engine); // 随机坐标

    constexpr int kTwoTile = 2;
    constexpr int kFourTile = 4;
    constexpr int kPercentTotal = 100;
    constexpr int kTwoThreshold = 90;

    std::uniform_int_distribution<int> valueDist(1, kPercentTotal);
    int value = kTwoTile;
    if (valueDist(engine) > kTwoThreshold)
    {
        value = kFourTile;
    }
    // 随机数字，默认放2，有10%概率放4

    cells_[emptyCells[pick].first][emptyCells[pick].second] = value;
    return true;
}

bool Board::move(Direction direction)
{
    bool changed = false;
    for (int lineIndex = 0; lineIndex < kSize; ++lineIndex)
    {
        // TODO: extractLine → compressLine → 比较是否不同 → writeBackLine
        std::array<int, kSize> line = extractLine(direction, lineIndex);
        std::array<int, kSize> compressed = compressLine(line);
        if (line != compressed)
        {
            changed = true;
        }
        writeBackLine(direction, lineIndex, compressed);
    }

    return changed;
}

bool Board::SetCellAt(int row, int col, int value)
{
    if (row >= kSize || col >= kSize || row < 0 || col < 0)
    {
        return false;
    }
    cells_[row][col] = value;
    return true;
} // 自定义棋盘某个单元的数字

std::array<int, Board::kSize> Board::compressLine(const std::array<int, kSize> &line)
{
    std::array<int, kSize> result{}; // 全 0 新数组：line 是 const &，不能就地改

    int writePos = 0;
    // 第一趟 TODO：遍历 line，遇到非零就写进 result[writePos]，writePos++
    for (int element : line)
    {
        if (element != 0)
        {
            result[writePos++] = element;
        }
    }
    // 第二趟 TODO：遍历 result，相邻相等合并（注意跳过下一格）
    for (int position = 0; position < kSize; ++position)
    {
        if (position + 1 < kSize && result[position] != 0 && result[position] == result[position + 1])
        {
            result[position] *= 2;
            for (int replace = position + 1; replace + 1 < kSize; ++replace)
            {
                result[replace] = result[replace + 1];
            }
            result[kSize - 1] = 0;
        }
    }
    return result;
}

std::array<int, Board::kSize> Board::extractLine(Direction direction, int lineIndex) const
{
    std::array<int, kSize> line{}; // {}:初始化为0

    switch (direction)
    {
    case Direction::kLeft:
        for (int position = 0; position < kSize; ++position)
        {
            line[position] = cells_[lineIndex][position];
        }
        return line;
    case Direction::kRight:
        for (int position = 0; position < kSize; ++position)
        {
            line[position] = cells_[lineIndex][kSize - position - 1];
        }
        return line;
    case Direction::kUp:
        for (int position = 0; position < kSize; ++position)
        {
            line[position] = cells_[position][lineIndex];
        }
        return line;
    case Direction::kDown:
        for (int position = 0; position < kSize; ++position)
        {
            line[position] = cells_[kSize - position - 1][lineIndex];
        }
        return line;
    default:
        break;
    }
    return line;
}

void Board::writeBackLine(Direction direction, int lineIndex, const std::array<int, kSize> &line)
{
    switch (direction)
    {
    case Direction::kLeft:
        for (int position = 0; position < kSize; ++position)
        {
            cells_[lineIndex][position] = line[position];
        }
        break;
    case Direction::kRight:
        for (int position = 0; position < kSize; ++position)
        {
            cells_[lineIndex][kSize - position - 1] = line[position];
        }
        break;
    case Direction::kUp:
        for (int position = 0; position < kSize; ++position)
        {
            cells_[position][lineIndex] = line[position];
        }
        break;
    case Direction::kDown:
        for (int position = 0; position < kSize; ++position)
        {
            cells_[kSize - position - 1][lineIndex] = line[position];
        }
        break;
    default:
        break;
    }
    return;
}

bool Board::canMove() const
{
    // TODO: 遍历 cells_ —— 有 0 返回 true；有「右/下相邻相等」返回 true；否则 false
    for (int row = 0; row < kSize; ++row)
    {
        for (int col = 0; col < kSize; ++col)
        {
            if ((row > 0 && cells_[row][col] == cells_[row - 1][col]) || (col > 0 && cells_[row][col] == cells_[row][col - 1]) || cells_[row][col] == 0)
            {
                return true;
            }
        }
    }
    return false; 
}

int Board::score() const
{
    int scoreSum = 0;
    for (int row = 0; row < kSize; ++row)
    {
        for (int col = 0; col < kSize; ++col)
        {
            scoreSum += cells_[row][col];
        }
    }
    return scoreSum;
}