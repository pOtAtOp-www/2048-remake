#include <iostream>

#include "Board.h"

int main()
{
    Board board;
    board.spawnRandomTile();
    board.spawnRandomTile();
    board.print();
    return 0;
}