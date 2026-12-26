#include "mainwindow.h"
#include "resource.h"
#include <string>


MainWindow::MainWindow(HINSTANCE instance) : instance(instance)
{
    Gdiplus::GdiplusStartupInput input;
    Gdiplus::GdiplusStartup(&gdiplusToken, &input, nullptr);

    images[IMAGE_FLAG] = LoadPng(IDR_FLAG);
    images[IMAGE_MINE] = LoadPng(IDR_MINE);
    images[IMAGE_MINE_WRONG] = LoadPng(IDR_MINE_WRONG);
}

MainWindow::~MainWindow()
{
    // images must be deleted before GDI+ is shut down
    for (Gdiplus::Image* image : images)
    {
        delete image;
    }
    Gdiplus::GdiplusShutdown(gdiplusToken);
}

bool MainWindow::Create(int nCmdShow)
{
    WNDCLASSW wc = {};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = instance;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_BTNFACE + 1);
    wc.lpszClassName = L"WinMine";
    RegisterClassW(&wc);

    // the last argument passes this object to WindowProc
    CreateWindowW(wc.lpszClassName, L"Mines", WS_OVERLAPPEDWINDOW,
                  CW_USEDEFAULT, CW_USEDEFAULT, 400, 450,
                  nullptr, CreateMenuBar(), instance, this);
    if (!hwnd){
        Log("ERROR") << "Failed to create the main window";
        return false;
    }

    NewGame();
    ShowWindow(hwnd, nCmdShow);
    return true;
}

// Windows calls a plain function, so this forwards each message to the object
LRESULT CALLBACK MainWindow::WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    if (msg == WM_NCCREATE)
    {
        CREATESTRUCTW* create = reinterpret_cast<CREATESTRUCTW*>(lParam);
        MainWindow* window = static_cast<MainWindow*>(create->lpCreateParams);
        window->hwnd = hwnd;
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(window));
    }

    MainWindow* window = reinterpret_cast<MainWindow*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    if (window)
    {
        return window->HandleMessage(msg, wParam, lParam);
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

LRESULT MainWindow::HandleMessage(UINT msg, WPARAM wParam, LPARAM lParam)
{
    switch (msg)
    {
    case WM_CREATE:
        CreateHeader();
        return 0;
    case WM_SIZE:
        LayoutHeader(LOWORD(lParam));
        return 0;
    case WM_PAINT:
        OnPaint();
        return 0;
    case WM_COMMAND:
        // left click: lParam is the window of the button that was clicked
        if (LOWORD(wParam) == IDC_BOARD_BUTTON && HIWORD(wParam) == BN_CLICKED)
        {
            BoardButton* button = BoardButton::FromHandle(reinterpret_cast<HWND>(lParam));
            if (button)
            {
                OnLeftClick(*button);
            }
            return 0;
        }
        if (OnCommand(LOWORD(wParam)))
        {
            return 0;
        }
        break;
    case WM_CONTEXTMENU:
    {
        // right click: wParam is the window that was clicked
        HWND clicked = reinterpret_cast<HWND>(wParam);
        if (GetDlgCtrlID(clicked) == IDC_BOARD_BUTTON)
        {
            BoardButton* button = BoardButton::FromHandle(clicked);
            if (button)
            {
                OnRightClick(*button);
            }
            return 0;
        }
        break;
    }
    case WM_DRAWITEM:
    {
        const DRAWITEMSTRUCT* item = reinterpret_cast<const DRAWITEMSTRUCT*>(lParam);
        if (item->CtlID == IDC_BOARD_BUTTON)
        {
            BoardButton* button = BoardButton::FromHandle(item->hwndItem);
            if (button)
            {
                button->Draw(*item);
            }
            return TRUE;
        }
        break;
    }
    case WM_DESTROY:
        ClearButtons();
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

void MainWindow::OnPaint()
{
    PAINTSTRUCT ps;
    BeginPaint(hwnd, &ps);
    EndPaint(hwnd, &ps);
}

// Creates the two read-only text boxes and the divider. LayoutHeader() places them.
void MainWindow::CreateHeader()
{
    std::wstring  minesText = std::to_wstring(mines);
    leftBox = CreateWindowW(L"EDIT", minesText.c_str(), WS_CHILD | WS_VISIBLE | WS_BORDER | ES_READONLY | ES_LEFT,
                            0, 0, 0, 0, hwnd, nullptr, instance, nullptr);
    rightBox = CreateWindowW(L"EDIT", L"0", WS_CHILD | WS_VISIBLE | WS_BORDER | ES_READONLY | ES_RIGHT,
                             0, 0, 0, 0, hwnd, nullptr, instance, nullptr);
    divider = CreateWindowW(L"STATIC", nullptr, WS_CHILD | WS_VISIBLE | SS_ETCHEDHORZ,
                            0, 0, 0, 0, hwnd, nullptr, instance, nullptr);

    HFONT font = static_cast<HFONT>(GetStockObject(DEFAULT_GUI_FONT));
    SendMessageW(leftBox, WM_SETFONT, reinterpret_cast<WPARAM>(font), TRUE);
    SendMessageW(rightBox, WM_SETFONT, reinterpret_cast<WPARAM>(font), TRUE);
}

// Runs on every resize so the right box stays against the right edge
void MainWindow::LayoutHeader(int width)
{
    const int margin = 10;
    const int boxWidth = 80;
    const int boxHeight = 24;
    const int boxTop = (HEADER_HEIGHT - boxHeight) / 2;

    MoveWindow(leftBox, margin, boxTop, boxWidth, boxHeight, TRUE);
    MoveWindow(rightBox, width - margin - boxWidth, boxTop, boxWidth, boxHeight, TRUE);
    MoveWindow(divider, 0, HEADER_HEIGHT, width, 2, TRUE);
}

// Returns true if the menu command was handled
bool MainWindow::OnCommand(int id)
{
    switch (id)
    {
    case IDM_NEW_GAME:
        NewGame();
        return true;
    case IDM_SMALL:
        SmallBoard();
        return true;
    case IDM_MEDIUM:
        MediumBoard();
        return true;
    case IDM_LARGE:
        LargeBoard();
        return true;
    case IDM_EXIT:
        DestroyWindow(hwnd);
        return true;
    }
    return false;
}


void MainWindow::OnLeftClick(BoardButton& button)
{
    if (!board || button.flagged)
    {
        return;
    }

    // mines are placed on the first click, so it can never hit one
    if (!game_started)
    {
        board->InitializeBoard(mines, button.row, button.col);
        game_started = true;
    }

    const int result = board->CheckClick(button.row, button.col, false);
    Log() << "Left click row " << button.row << " col " << button.col;

    if (result == MINE)
    {
        button.SetImage(images[IMAGE_MINE]);
        button.SetBackColor(MINE_BACK_COLOR);
        button.Reveal();
        GameOver(false);
        return;
    }

    const unsigned value = board->ValueAt(button.row, button.col);
    if (value != 0)
    {
        button.textColor = numColors[value];
        button.SetText(std::to_wstring(value).c_str());
    }
    button.Reveal();

    if (result == WINNER)
    {
        GameOver(true);
    }
}

void MainWindow::OnRightClick(BoardButton& button)
{
    // no flags before the first left click, or on a revealed button
    if (!board || !game_started || !IsWindowEnabled(button.Handle()))
    {
        return;
    }

    button.flagged = !button.flagged;
    if (button.flagged)
    {
        button.SetImage(images[IMAGE_FLAG]);
        ++mines_marked;
    }
    else
    {
        button.SetImage(nullptr);
        --mines_marked;
    }
    UpdateMineCounter();
    Log() << "Right click row " << button.row << " col " << button.col;

    if (board->CheckClick(button.row, button.col, true) == WINNER)
    {
        GameOver(true);
    }
}

void MainWindow::UpdateMineCounter()
{
    const int remaining = static_cast<int>(mines) - mines_marked;
    SetWindowTextW(leftBox, std::to_wstring(remaining).c_str());
}

// Shows the unflagged mines and the wrong flags, then disables the board
void MainWindow::ShowMinesAndDisable()
{
    const std::vector<std::vector<bool>> minelist = board->RevealAll();
    for (unsigned row = 0; row < rows; ++row)
    {
        for (unsigned col = 0; col < cols; ++col)
        {
            BoardButton* button = buttons[row][col];
            if (minelist[row][col] && !button->flagged)
            {
                button->SetImage(images[IMAGE_MINE]);
                button->SetBackColor(MINE_BACK_COLOR);
            }
            else if (!minelist[row][col] && button->flagged)
            {
                button->SetImage(images[IMAGE_MINE_WRONG]);
                button->SetBackColor(WRONG_BACK_COLOR);
            }
            EnableWindow(button->Handle(), FALSE);
        }
    }
}

void MainWindow::GameOver(bool winner)
{
    ShowMinesAndDisable();

    const wchar_t* title = L"Loser :(";
    const wchar_t* text = L"You hit a mine. Play again?";
    if (winner)
    {
        title = L"Winner :)";
        text = L"YOU WIN! Play again?";
    }

    if (MessageBoxW(hwnd, text, title, MB_YESNO | MB_ICONQUESTION) == IDYES)
    {
        // posted, so the buttons are not deleted while one is still handling its click
        PostMessageW(hwnd, WM_COMMAND, IDM_NEW_GAME, 0);
    }
}

void MainWindow::NewGame()
{
    Log() << "Starting new game with " << rows << " rows, " << cols << " cols, and " << mines << " mines";
    board = std::make_unique<Board>(rows, cols);
    game_started = false;
    mines_marked = 0;
    UpdateMineCounter();
    SetWindowTextW(rightBox, L"0");                            // timer
    ResizeToBoard();
    CreateButtons();
    InvalidateRect(hwnd, nullptr, TRUE);
}

// Sizes the window so the whole grid of buttons fits below the header
void MainWindow::ResizeToBoard()
{
    int width = static_cast<int>(cols) * BUTTON_SIZE + 2 * BOARD_MARGIN;
    if (width < MIN_CLIENT_WIDTH)
    {
        width = MIN_CLIENT_WIDTH;
    }
    const int height = HEADER_HEIGHT + static_cast<int>(rows) * BUTTON_SIZE + 2 * BOARD_MARGIN;

    // convert the client area size to a window size, allowing for the title and menu bars
    RECT rect = { 0, 0, width, height };
    AdjustWindowRectEx(&rect, WS_OVERLAPPEDWINDOW, TRUE, 0);
    SetWindowPos(hwnd, nullptr, 0, 0, rect.right - rect.left, rect.bottom - rect.top,
                 SWP_NOMOVE | SWP_NOZORDER);
}

// Deletes every button, which also removes it from the window
void MainWindow::ClearButtons()
{
    for (const std::vector<BoardButton*>& buttonRow : buttons)
    {
        for (BoardButton* button : buttonRow)
        {
            delete button;
        }
    }
    buttons.clear();
}

// Replaces any existing buttons with a rows x cols grid
void MainWindow::CreateButtons()
{
    ClearButtons();
    buttons.assign(rows, std::vector<BoardButton*>(cols, nullptr));

    RECT client = {};
    GetClientRect(hwnd, &client);
    const int left = (client.right - static_cast<int>(cols) * BUTTON_SIZE) / 2;
    const int top = HEADER_HEIGHT + BOARD_MARGIN;

    for (unsigned row = 0; row < rows; ++row)
    {
        for (unsigned col = 0; col < cols; ++col)
        {
            const int x = left + static_cast<int>(col) * BUTTON_SIZE;
            const int y = top + static_cast<int>(row) * BUTTON_SIZE;
            buttons[row][col] = new BoardButton(hwnd, instance, row, col, x, y, BUTTON_SIZE);
        }
    }
}

void MainWindow::SmallBoard()
{
    rows = SMALL_ROWS;
    cols = SMALL_COLS;
    mines = SMAll_MINES;
    NewGame();
}

void MainWindow::MediumBoard()
{
    rows = MEDIUM_ROWS;
    cols = MEDIUM_COLS;
    mines = MEDIUM_MINES;
    NewGame();
}

void MainWindow::LargeBoard()
{
    rows = LARGE_ROWS;
    cols = LARGE_COLS;
    mines = LARGE_MINES;
    NewGame();
}

HMENU MainWindow::CreateMenuBar()
{
    HMENU menuBar = CreateMenu();
    HMENU gameMenu = CreatePopupMenu();

    AppendMenuW(gameMenu, MF_STRING, IDM_NEW_GAME, L"&New");
    AppendMenuW(gameMenu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(gameMenu, MF_STRING, IDM_SMALL, L"&Small");
    AppendMenuW(gameMenu, MF_STRING, IDM_MEDIUM, L"&Medium");
    AppendMenuW(gameMenu, MF_STRING, IDM_LARGE, L"&Large");
    AppendMenuW(gameMenu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(gameMenu, MF_STRING, IDM_EXIT, L"E&xit");

    AppendMenuW(menuBar, MF_POPUP, reinterpret_cast<UINT_PTR>(gameMenu), L"&Game");
    return menuBar;
}

// Loads a PNG that winmine.rc embedded in the exe
Gdiplus::Image* MainWindow::LoadPng(int id)
{
    Log() << "Loading PNG resource " << id;
    HRSRC res = FindResourceW(instance, MAKEINTRESOURCEW(id), MAKEINTRESOURCEW(10)); // 10 = RCDATA
    if (!res)
    {
        Log("ERROR") << "Failed to find PNG resource " << id;
        return nullptr;
    }
    const void* data = LockResource(LoadResource(instance, res));
    DWORD size = SizeofResource(instance, res);

    HGLOBAL mem = GlobalAlloc(GMEM_MOVEABLE, size);
    memcpy(GlobalLock(mem), data, size);
    GlobalUnlock(mem);

    IStream* stream = nullptr;
    if (FAILED(CreateStreamOnHGlobal(mem, TRUE, &stream)))
    {
        Log("ERROR") << "Failed to create stream for PNG resource " << id;
        return nullptr;
    }
    // GDI+ reads from the stream later, so it stays open for the life of the app
    return Gdiplus::Image::FromStream(stream);
}
