#include "Game.h"

#include <iostream>

Game::Game()
{
    board_.spawnRandomTile();
    board_.spawnRandomTile(); // 开局两块，胶水
}

int Game::run()
{
    printBoard();
    
    while(!isGameOver())
    {
        char inputKey;
        std::cin >> inputKey;
        if(!handleKey(inputKey))
        {
            break;
        }
        printBoard();
    }
    std::cout << "游戏结束\n";
    return 0;
}

bool Game::handleKey(char key)
{
    // TODO: 把 key 映射成 Direction → board_.move() → changed 才 spawnRandomTile()
    std::cout << "\033[2J\033[H";//清空屏幕
    switch (key)
    {
    case 'w':
        if(board_.move(Direction::kUp))
        {
            board_.spawnRandomTile();
        }
        return true;
    case 'a':
        if(board_.move(Direction::kLeft))
        {
            board_.spawnRandomTile();
        }
        return true;
    case 's':
        if(board_.move(Direction::kDown))
        {
            board_.spawnRandomTile();
        }
        return true;
    case 'd':
        if(board_.move(Direction::kRight))
        {
            board_.spawnRandomTile();
        }
        return true;
    case 'q':
        return false;
    default:
        std::cerr << "[错误] 未知按键: " << key << '\n';
        break;
    }
    return true;
}

bool Game::isGameOver() const
{
    return !board_.canMove(); // 转发，不是核心逻辑
}

void Game::printBoard() const
{
    board_.print();
    std::cout << "w/a/s/d 移动，q 退出\n";
    std::cout << "当前积分：" << board_.score() << "\n";
}
