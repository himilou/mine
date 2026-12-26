#pragma once

#include <windows.h>
#include <objidl.h>
#include <gdiplus.h>
#include <memory>
#include <vector>
#include "Board.h"
#include "boardbutton.h"
#include "log.h"

const unsigned SMALL_ROWS = 7;
const unsigned SMALL_COLS = 7;
const unsigned  SMAll_MINES = 7;

const unsigned MEDIUM_ROWS = 10;
const unsigned MEDIUM_COLS = 10;
const unsigned MEDIUM_MINES = 15;

const unsigned LARGE_ROWS = 20;
const unsigned LARGE_COLS = 20;
const unsigned LARGE_MINES = 30;

const int HEADER_HEIGHT = 64;    // space between the menu bar and the divider
const int BUTTON_SIZE = 24;      // width and height of one board button
const int BOARD_MARGIN = 10;     // space around the grid of buttons
const int MIN_CLIENT_WIDTH = 220;  // keeps the two header boxes apart on small boards



// text color for each neighbor count, 0 to 8
// positions in MainWindow::images
const int IMAGE_FLAG = 0;
const int IMAGE_MINE = 1;
const int IMAGE_MINE_WRONG = 2;

const COLORREF MINE_BACK_COLOR = RGB(255, 0, 0);
const COLORREF WRONG_BACK_COLOR = RGB(200, 200, 200);

static const COLORREF numColors[] = {
    RGB(0, 0, 0),        // 0: no number is shown
    RGB(0, 0, 255),      // 1: blue
    RGB(0, 128, 0),      // 2: green
    RGB(255, 0, 0),      // 3: red
    RGB(0, 0, 128),      // 4: navy
    RGB(128, 0, 0),      // 5: maroon
    RGB(0, 128, 128),    // 6: teal
    RGB(0, 0, 0),        // 7: black
    RGB(128, 128, 128)   // 8: gray
};


class MainWindow
{
    public:
        explicit MainWindow(HINSTANCE instance);
        ~MainWindow();

        // the window holds a pointer to this object, so it must not be copied
        MainWindow(const MainWindow&) = delete;
        MainWindow& operator=(const MainWindow&) = delete;

        bool Create(int nCmdShow);

    private:
        HINSTANCE instance = nullptr;
        HWND hwnd = nullptr;
        ULONG_PTR gdiplusToken = 0;
        Gdiplus::Image* images[3] = {};

        //window handles to the score and timer boxes, and the divider between them.
        HWND leftBox = nullptr;
        HWND rightBox = nullptr;
        HWND divider = nullptr;
        std::unique_ptr<Board> board;
        std::vector<std::vector<BoardButton*>> buttons;   // buttons[row][col], freed by ClearButtons()

        bool game_started = false;
        int mines_marked = 0;
        unsigned rows = SMALL_ROWS;
        unsigned cols = SMALL_COLS; 
        unsigned mines = SMAll_MINES;

    private:
        static LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
        LRESULT HandleMessage(UINT msg, WPARAM wParam, LPARAM lParam);
        void OnPaint();
        void CreateHeader();
        void LayoutHeader(int width);
        bool OnCommand(int id);
        void OnLeftClick(BoardButton& button);
        void OnRightClick(BoardButton& button);
        void UpdateMineCounter();
        void ShowMinesAndDisable();
        void GameOver(bool winner);
        void NewGame();
        void SmallBoard();
        void MediumBoard();
        void LargeBoard();
        void CreateButtons();
        void ClearButtons();
        void ResizeToBoard();

        HMENU CreateMenuBar();
        Gdiplus::Image* LoadPng(int id);

      




};
