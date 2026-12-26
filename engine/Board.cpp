
#include <iostream>
#include <random>
#include "Board.h"

using namespace std;

Board::Board(unsigned int r, unsigned int c) : cols(c), rows(r),  minecount(0){ cout << "board initialized" << std::endl; }

Board::~Board(){ }

/*
bool Board::CheckClick(const unsigned row, const unsigned col)
returns MINE if the coodinates contained a mine. Returns WINNER if its the last mine to be marked.
*/
int Board::CheckClick(const unsigned row, const unsigned col, const bool rightclick)
{
    ++clicks;
    if(rightclick){
        return CheckRightClick(row, col);
    }

    if(theboard[row][col].value == MINE){
        return MINE;
    }

    --unplayed_squares;
    if(unplayed_squares <= 0){
        //winner
        return WINNER;
    }
    return 0;
}

/*
 * int Board::CheckRightClick(const unsigned row, const unsigned col)
 * Handles right clicks. If the square is not marked marks it. If previously marked unmarks it
 * if we mark a square and its the last one returns 99 for WINNER
 */
int Board::CheckRightClick(const unsigned row, const unsigned col)
{
    int ret_val = 0;
    if(theboard[row][col].marked == 'F'){
        //already marked, unmark
        theboard[row][col].marked = 0;
        theboard[row][col].correct = false;
        ++unplayed_squares;
    }
    else{
        theboard[row][col].marked = 'F';
        if(theboard[row][col].value == MINE)
            theboard[row][col].correct = true;
        --unplayed_squares;
    }
    if(unplayed_squares <= 0){
        ret_val = WINNER;
    }
    return ret_val;

}


unsigned Board::ValueAt(const unsigned row, const unsigned col)
{
    return theboard[row][col].value;
}

/*
int Board::CheckNeighbors(int row, int col)
public member to return the count of a board squares neighbors
*/
int Board::CheckNeighbors(int row, int col)
{
    return CountNeighbors(theboard, row, col);
}

/*
void Board::InitializeBoard(int mines)
Create an array of row and col size and then fill it with mines up to mine count
*/
void Board::InitializeBoard(int mines, unsigned row, unsigned col)
{
    minecount = mines;
    clicks = mines_flagged = 0;
    unplayed_squares = cols * rows;
    int initialvalue = 0;
    theboard.assign(rows, std::vector<BoardCell>(cols));

    std::random_device rd;                           // gets a seed from the OS
    std::mt19937 gen(rd());                          // generator: create once, reuse
    std::uniform_int_distribution<unsigned> randrow(0, rows -1);   // range, inclusive at both ends
    std::uniform_int_distribution<unsigned> randcol(0, cols -1);

    for(int i = 0; i < minecount; i++){
        while(true){
            unsigned r = randrow(gen);
            unsigned c = randcol(gen);
            if(r == row && c == col){
                continue;
            }

            if(theboard[r][c].value == 0){
                theboard[r][c].value = (MINE);
                break;
            }
        }
    }
    SetValues();
}

/*
void Board::SetValues()
Walks the board checking for mines. If a mine exists increments the values of all surounding spaces by 1.
*/
void Board::SetValues()
{
    for(unsigned row = 0; row < rows; row++){
        for (unsigned col = 0; col < cols; col++){
            if(theboard[row][col].value == MINE){
                SetValueArroundMine(row, col);
            }
        }
    }
}

/*
int CountNeighbors(const std::vector<std::vector<BoardCell>>& grid, int row, int col)
returns how many of the up-to-8 cells surrounding grid[row][col] contain the lookfor value.
Cells off the edge of the grid don't count, and neither does the cell itself.
Assume row and col are always inside the grid, and the grid is rectangular and non-empty.

*/
int Board::CountNeighbors(const std::vector<std::vector<BoardCell>>& grid, int row, int col, int lookfor/*lookfor default = MINE */)
{
    int count = 0;
    int max_row = grid.size() - 1;
    int max_col = grid[0].size() - 1;

    for(int r = (-1); r < 2; r++){
        //check out of bounds row
        int x = (row + r);
        if(x < 0 || x > max_row){
            continue;
        }
        unsigned cur_row = (unsigned)x;

        for(int c = (-1); c < 2; c++){
            int y = (col + c);
            if(y < 0 || y > max_col) {
                continue;
            }
            unsigned cur_col = (unsigned)y;

            //skip our location
            if((cur_row == (unsigned)row) && (cur_col == (unsigned)col)) continue;
            if(grid[cur_row][cur_col].value == lookfor) ++count;
        }
    }
    return count;
}

/*
void Board::SetValueArroundMine(const unsigned rw, const unsigned cl)
Check all the squares around a mine. If a square is not another mine increment its close to value
*/
void Board::SetValueArroundMine(const unsigned rw, const unsigned cl)
{
    const int r = (int) rw;
    const int c = (int) cl;
    int rownum,colnum = 0;
    //North
    rownum = r - 1; colnum = c;
    if(CheckInbounds(rownum, colnum)){
        if (Cell(rownum,colnum) != MINE) {
            Cell(rownum,colnum) += 1;
        }
    }
    //NorthEast
    rownum = r - 1; colnum = c + 1;
    if(CheckInbounds(rownum, colnum)){
        if (Cell(rownum,colnum) != MINE) {
            Cell(rownum,colnum) += 1;
        }
    }
    //East
    rownum = r; colnum = c + 1;
    if(CheckInbounds(rownum, colnum)){
        if (Cell(rownum,colnum) != MINE) {
            Cell(rownum,colnum) += 1;
        }
    }
    //SouthEast
    rownum = r + 1; colnum = c + 1;
    if(CheckInbounds(rownum, colnum)){
        if (Cell(rownum,colnum) != MINE) {
            Cell(rownum,colnum) += 1;
        }
    }
    //South
    rownum = r + 1; colnum = c;
    if(CheckInbounds(rownum, colnum)){
        if (Cell(rownum,colnum) != MINE) {
            Cell(rownum,colnum) += 1;
        }
    }
    //SouthWest
    rownum = r + 1; colnum = c - 1;
    if(CheckInbounds(rownum, colnum)){
        if (Cell(rownum,colnum) != MINE) {
            Cell(rownum,colnum) += 1;
        }
    }
    //West
    rownum = r; colnum = c - 1;
    if(CheckInbounds(rownum, colnum)){
        if (Cell(rownum,colnum) != MINE) {
            Cell(rownum,colnum) += 1;
        }
    }
    //NorthWest
    rownum = r - 1; colnum = c - 1;
    if(CheckInbounds(rownum, colnum)){
        if (Cell(rownum,colnum) != MINE) {
            Cell(rownum,colnum) += 1;
        }
    }
}

/*
bool Board::CheckInbounds(const int row, const int col)
Check and make sure that a value is on the board. Returns false if outside the board array.
*/
bool Board::CheckInbounds(const int row, const int col)
{
    return  col>= 0 && col < (int)cols && row >= 0 && row < (int)rows;
}

/*
int& Board::Cell(int r, int c)
returns a reference to the cell so the ugly cast does not have to be everywhere
*/
int& Board::Cell(int r, int c)
{
    return theboard[static_cast<std::size_t>(r)][static_cast<std::size_t>(c)].value;
}

/*
 * std::vector<std::vector<int>> RevealAll()
 * Returns a vector of rows and colums stating if that position had a mine or not.
 * Called when the player hits a mine before the game is finished
 */

std::vector<std::vector<bool>> Board::RevealAll()
{
    std::vector<std::vector<bool>> minelist;
    minelist.assign(rows, std::vector<bool>(cols, false));

    for(unsigned row = 0; row < rows; row++){
        for (unsigned col = 0; col < cols; col++){
            if(theboard[row][col].value == MINE){
                minelist[row][col] = true;
            }
        }
    }
    return minelist;
}

/*
void Board::DumpBoard()
Output the board as a grid to the console
A mine is '*'
A number represents the number of mines that square is close to
*/
void Board::DumpBoard()
{
    cout << "Current Board:" << std::endl;
    for(unsigned row = 0; row < rows; row++){
        for (unsigned col = 0; col < cols; col++){
            char val = (theboard[row][col].value == MINE) ? '*' : static_cast<char>('0' + theboard[row][col].value);
            cout << val << " ";
        }
        cout << std::endl;
    }
}
