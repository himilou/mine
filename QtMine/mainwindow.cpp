#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "Board.h"



MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    CreateMenuBar();

    //you only get one style sheet so set all colors here. Any additional calls to setStyleSheet overwrite this one completely.

    /*
     * Caution -
     * if you set background-color on a QPushButton without also setting a border,
     * Qt keeps drawing the native button and ignores your background color.
     * Setting the border switches the button over to fully style-sheet rendered.
     *
     */

    setStyleSheet("QMainWindow, QStatusBar{ background-color: #34ebe8; }" "QMenuBar"
                  "{ background-color: #29bcb9; }"
                  // unrevealed cells: raised gray
                  "QPushButton { background-color: #c8c8c8; border: 2px outset #eeeeee; font-weight: bold; }"
                  // revealed cells (disabled): flat, darker
                  "QPushButton:disabled { background-color: #a0a0a0; border: 1px solid #808080; }");

    //Gridlayout arranges widgets for you. A grid layout places them by (row, column).
    grid = new QGridLayout;
    grid->setSpacing(0);
    grid->setSizeConstraint(QLayout::SetFixedSize); //make window fit board buttons
    grid->setContentsMargins(12, 12, 12, 12);

    ui->centralwidget->setLayout(grid);
    //resize main window to grid size
    layout()->setSizeConstraint(QLayout::SetFixedSize);

    SmallBoard();
}


/*
 * void MainWindow::ButtonClicked()
 * Function receives the click signal.
 * Checks to see if its a button click and if so calls the Click Handler OnCellClicked(int,int)
 * */
void MainWindow::ButtonClicked()
{
    auto *btn = qobject_cast<QPushButton*>(sender());   // which button fired?
    if (!btn) return;

    int row = btn->property("row").toInt();
    int col = btn->property("col").toInt();
    OnCellClicked(row, col);
}



void MainWindow::OnCellClicked(int row, int col)
{
     QPushButton *btn = buttons[row][col];
    if(btn->text()=="F") return; //no left clicks on flagged buttons

    bool ismine = gameboard->CheckClick(row, col);
    qDebug() << "Clicked row" << row << "col" << col << (ismine ? " A mine!" : " ");

    if (ismine) {
        btn->setText("*");
        btn->setStyleSheet("background-color: red;");
        qDebug() << "BOOM at" << row << col;
        ShowMinesAndDisable();
    } else {
        int v = gameboard->ValueAt(row, col);
        btn->setText(v == 0 ? "" : QString::number(v));
        btn->setStyleSheet(QString("color: %1;").arg(numColors[v]));
    }
    btn->setEnabled(false);   // revealed cells can't be clicked again
}

/*
 *  void MainWindow::OnCellRightClicked(int row, int col)
 *  The MainWindow reciever of the emit RightClicked signal from CellButton() class.
 *  If unmarked sets the cell to a F for flag if its marked it unmarks it
 *
 */
 void MainWindow::OnCellRightClicked(int row, int col)
{
     QPushButton *btn = buttons[row][col];
     if (btn->text() == "F") {
         btn->setText("");
         btn->setStyleSheet("");
     } else {
         btn->setText("F");
         btn->setStyleSheet("color: red;");
     }
}

/*
 * void MainWindow::ShowMinesAndDisable()
 * Get a list of mines from the engine and set the buttons.
 * Disable further clicks
 */
void MainWindow::ShowMinesAndDisable()
{
    std::vector<std::vector<bool>> minelist = gameboard->RevealAll();
    QPushButton *btn = nullptr;
    for (int r = 0; r < board_rows; r++) {
        for (int c = 0; c < board_cols; c++){
            btn = buttons[r][c];
            if(minelist[r][c] == true){
                btn->setText("*");
                btn->setStyleSheet("background-color: red;");
            }
            else{
                btn->setText("");
            }
            btn->setEnabled(false);
        }
    }

}

/*
 * void MainWindow::InitializeButtons(QGridLayout* grid, unsigned rows, unsigned cols)
 * Progamatically creates the buttons for the playfield setting them up according to our grid
 * row and cols.
 *
 */

void MainWindow::InitializeButtons(QGridLayout* grid, unsigned rows, unsigned cols)
{
    //size the array
    buttons.assign(rows, std::vector<QPushButton*>(cols, nullptr));

    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++){
            QString str = QChar('0' + r) + ' ' + QChar('0'+ c);
            auto *btn = new CellButton(r, c); //add str to QPushButton to name window
            btn->setFixedSize(32, 32);
            grid->addWidget(btn, r, c);
            buttons[r][c] = btn;
            //attach properties to each button so we know who it is.
            btn->setProperty("row", r);
            btn->setProperty("col", c);
            //wire the button click event to the handler this will pass through CellButton unchanged
            connect(btn, &CellButton::clicked, this, &MainWindow::ButtonClicked);
            //connect the button emit to the MainWindow handler
            connect(btn, &CellButton::rightClicked, this, &MainWindow::OnCellRightClicked);
        }
    }
}

void MainWindow::NewGame()
{
    qDebug() << "New game requested";
    ClearButtons();

    InitializeButtons(grid, board_rows, board_cols);

    if(gameboard != nullptr)
        delete gameboard;
    gameboard = new Board(board_rows,board_cols);
    gameboard->InitializeBoard(board_mines);
}

/*
 * void MainWindow::ClearButtons()
 * if we have buttons in the button array walk the array and remove them
 * deleteLater prevents a button from being deleted while we are in this funtion a click occurs.
 * emty the button array at the end
 *
 */
void MainWindow::ClearButtons()
{
    if(buttons.empty())
        return;
    QPushButton *btn;
    for (int r = 0; r < buttons.size(); r++) {
        for (int c = 0; c < buttons[r].size(); c++){
            btn = buttons[r][c];
            grid->removeWidget(btn);
            btn->hide();
            btn->deleteLater();
        }
    }
    buttons.clear();
}
/*
 * void MainWindow::SmallBoard()
 * Menu Item Handler
 * sets the class member variables to a small board
 *
 */
void MainWindow::SmallBoard()
{
    qDebug() << "small board requested";
    board_rows = SMALL_ROWS;
    board_cols = SMALL_COLS;
    board_mines = SMAll_MINES;
    NewGame();
}

/*
 * void MainWindow::MediumBoard()
 * Menu Item Handler
 * sets the class member variables to a small board
 *
 */
void MainWindow::MediumBoard()
{
    qDebug() << "medium board requested";
    board_rows = MEDIUM_ROWS;
    board_cols = MEDIUM_COLS;
    board_mines = MEDIUM_MINES;
    NewGame();
}

void MainWindow::LargeBoard()
{
    qDebug() << "large board requested";
    board_rows = LARGE_ROWS;
    board_cols = LARGE_COLS;
    board_mines = LARGE_MINES;
    NewGame();
}

void MainWindow::CreateMenuBar()
{
    QMenu *gameMenu = menuBar()->addMenu("&Game");

    QAction *newAct = gameMenu->addAction("&New Game");
    newAct->setShortcut(QKeySequence::New);            // Ctrl+N
    connect(newAct, &QAction::triggered, this, &MainWindow::NewGame);

    gameMenu->addSeparator();

    QAction *smallAct = gameMenu->addAction("Small Board");
    connect(smallAct, &QAction::triggered, this, &MainWindow::SmallBoard);

    QAction *medAct = gameMenu->addAction("Medium Board");
    connect(medAct, &QAction::triggered, this, &MainWindow::MediumBoard);

    QAction *largeAct = gameMenu->addAction("Large Board");
    connect(largeAct, &QAction::triggered, this, &MainWindow::LargeBoard);

    gameMenu->addSeparator();

    QAction *exitAct = gameMenu->addAction("E&xit");
    exitAct->setShortcut(QKeySequence::Quit);          // Ctrl+Q
    connect(exitAct, &QAction::triggered, this, &MainWindow::close);

}

MainWindow::~MainWindow()
{
    if(gameboard != nullptr) delete gameboard;
    delete ui;
}

