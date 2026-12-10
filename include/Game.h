#ifndef GAME_H
#define GAME_H

#include "Board.h"

class Game
{
public:
    Game();
    int run(); // 返回退出码给 main

private:
    Board board_;

    bool handleKey(char key); // 一次按键 → 一次回合；输入q返回 false
    bool isGameOver() const;  // 只问 board_.canMove()
    void printBoard() const;  // 棋盘 + 操作提示
    int score();
};

#endif
