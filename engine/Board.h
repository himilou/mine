#ifndef BOARD_H

#include <vector>
#include <iostream>
#include <random>

#define BOARD_H

struct BoardCell
{
    int value = 0;
    char marked = 0;
    bool correct = false;
};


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
        int mines_flagged = 0;
        int unplayed_squares = 0;

        std::vector<std::vector<BoardCell>> theboard = {};

        static constexpr int MINE = 9;
        static constexpr int WINNER = 99;

    public:
        void InitializeBoard(int mines);
        int CheckClick(const unsigned row, const unsigned col, const bool rightclick);
        unsigned ValueAt(const unsigned row, const unsigned col);
        void DumpBoard();
        int CheckNeighbors(int row, int col);
        std::vector<std::vector<bool>> RevealAll();

    private:
        void SetValues();
        void SetValueArroundMine(const unsigned r, const unsigned c);
        int CountNeighbors(const std::vector<std::vector<BoardCell>>& grid, int row, int col, int lookfor = MINE);
        bool CheckInbounds(const int x, const int y);
        int& Cell(int x, int y);
        int CheckRightClick(const unsigned row, const unsigned col);
};

#endif // BOARD_H
