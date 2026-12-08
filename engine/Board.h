#ifndef BOARD_H

#include <vector>
#include <iostream>
#include <random>

#define BOARD_H


class Board
{
    public:
        Board(unsigned int rows, unsigned int cols);
        virtual ~Board();

    protected:

    private:
        unsigned int cols = 0;
        unsigned int rows = 0;
        int minecount = 0;
        int clicks = 0;

        std::vector<std::vector<int>> theboard = {};

        static constexpr int MINE = 9;

    public:
        void InitializeBoard(int mines);
        bool CheckClick(const unsigned row, const unsigned col);
        unsigned ValueAt(const unsigned row, const unsigned col);
        void DumpBoard();
        int CheckNeighbors(int row, int col);
        std::vector<std::vector<bool>> RevealAll();

    private:
        void SetValues();
        void SetValueArroundMine(const unsigned r, const unsigned c);
        int CountNeighbors(const std::vector<std::vector<int>>& grid, int row, int col, int lookfor = MINE);
        bool CheckInbounds(const int x, const int y);
        int& Cell(int x, int y);
};

#endif // BOARD_H
