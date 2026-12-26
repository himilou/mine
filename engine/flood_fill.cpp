#include <iostream>
#include <vector>
#include <functional>
#include <unordered_set>



// grid:
// 0 0 1 0
// 1 0 1 0
// 0 0 1 1
// 1 1 0 0
//
//region_size(grid, 0, 0)   // 5  ((0,0) (0,1) (1,1) (2,1) (2,0))
//region_size(grid, 0, 3)   // 2  ((0,3) (1,3))
//region_size(grid, 3, 2)   // 2  ((3,2) (3,3))
//region_size(grid, 0, 2)   // 0  (it's a 1)


using namespace std;

// Enum for adjacent grid location direction
enum class Direction {
    North,
    East,
    South,
    West
};
//We need signed values to determine when we are off the grid. Vector<avalue> only works with unsigned values for location
//Thus we have GetR() and GetC() to return the unsigned equiv.
struct Loc{
    int row = 0;
    int col = 0;
    bool operator==(const Loc& other) const {
        return row == other.row && col == other.col;
    }
    unsigned GetR(){
        return (unsigned) row;
    }

    unsigned GetC() {
        return (unsigned) col;
    }
};

struct LocHash {
    std::size_t operator()(const Loc& l) const {
        size_t h1 = std::hash<int>{}(l.row);
        size_t h2 = std::hash<int>{}(l.col);

        // Combine hashes using a standard bit-shifting technique (from Boost)
        return h1 ^ (h2 + 0x9e3779b9 + (h1 << 6) + (h1 >> 2));
    }
};

//Static (kinda) class for operations on Loc structures
namespace Location
{
const Loc north {-1, 0};
const Loc east {0, 1};
const Loc south {1, 0};
const Loc west {0, -1};

Loc GetGridLocation(Loc current_loc, Direction dir)
{
    Loc new_coord{-1,-1};
    switch (dir)
    {
    case Direction::North:
        new_coord.row = current_loc.row + north.row;
        new_coord.col = current_loc.col + north.col;
        break;
    case Direction::East:
        new_coord.row = current_loc.row + east.row;
        new_coord.col = current_loc.col + east.col;
        break;
    case Direction::South:
        new_coord.row = current_loc.row + south.row;
        new_coord.col = current_loc.col + south.col;
        break;
    case Direction::West:
        new_coord.row = current_loc.row + west.row;
        new_coord.col = current_loc.col + west.col;
        break;
    }
    return new_coord;
}

bool is_valid(Loc loc, Loc oob)
{
    if((loc.row < 0) || (loc.col < 0)){
        return false;
    }
    if(loc.row >= oob.row || loc.col >= oob.col){
        return false;
    }
    return true;
}

bool operator ==(Loc loc1, Loc loc2)
{
    if(loc1.row == loc2.row && loc1.col == loc2.col){
        return true;
    }
    return false;
}

};

//A simple conversion function from unsigned to signed
inline int make_int(unsigned x)
{
    return (int) x;
}


unsigned walk_region(const vector<vector<int>> &grid, std::unordered_set<Loc, LocHash> &visited, const unsigned row, const unsigned col)
{
    unsigned blank_count = 0;
    //check out current location
    if(grid[row][col] != 0){
        return blank_count;
    }
    Loc current { (int)row, (int)col};
    if(visited.count(current)){
        return blank_count;
    }
    visited.insert(current);
    ++blank_count;

    Loc out_of_bounds = {make_int(grid.size()), make_int(grid[0].size())};
    Loc new_loc {};
    for(int i = 0; i < 4; ++i){
        // Try Noth, East, South, West
        switch(i)
        {
        case 0: //North
            new_loc = Location::GetGridLocation(current, Direction::North);
            break;
        case 1: //East
            new_loc = Location::GetGridLocation(current, Direction::East);
            break;

        case 2: //South
            new_loc = Location::GetGridLocation(current, Direction::South);
            break;

        case 3: //West
            new_loc = Location::GetGridLocation(current, Direction::West);
            break;

        default:
            break;
        }
        if(Location::is_valid(new_loc, out_of_bounds)){
            blank_count += walk_region(grid, visited, new_loc.GetR(), new_loc.GetC());
        }
    }
    return blank_count;
}

unsigned region_size(const vector<vector<int>> &grid, const unsigned start_row, const unsigned start_col)
{
    std::unordered_set<Loc, LocHash> visit_list;
    return  walk_region(grid, visit_list, start_row, start_col);
}

int main()
{
    std::vector<std::vector<int>> grid = {
        {0, 0, 1, 0},
        {1, 0, 1, 0},
        {0, 0, 1, 1},
        {1, 1, 0, 0}
    };

    cout << "region count: " << region_size(grid, 2 , 1);
    return 0;
}
