#include <iostream>

#include "Board.h"

int main()
{
    Board board;
    board.SetCellAt(0, 0, 2);
    board.SetCellAt(0, 1, 2);
    board.move(Direction::kDown);
    board.print();
    return 0;
}