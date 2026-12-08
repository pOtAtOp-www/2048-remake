#include "Board.h"

#include <iostream>
#include <random>
#include <vector>
#include <utility>

Board::Board()
{
    for (int row = 0; row < kSize; row++)
    {
        for (int col = 0; col < kSize; col++)
        {
            cells_[row][col] = 0;
        }
    }
}

void Board::print() const
{
    for (int row = 0; row < kSize; row++)
    {
        for (int col = 0; col < kSize; col++)
        {
            std::cout << cells_[row][col] << " ";
        }
        std::cout << "\n";
    }
}

bool Board::spawnRandomTile()
{
    std::vector<std::pair<int, int>> emptyCells;
    for (int row = 0; row < kSize; row++)
    {
        for (int col = 0; col < kSize; col++)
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