#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "Board.h"



MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    CreateMenuBar();


    setStyleSheet("QMainWindow, QStatusBar{ background-color: #34ebe8; }" "QMenuBar"
                  "{ background-color: #29bcb9; }");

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
    bool ismine = gameboard->CheckClick(row, col);
    qDebug() << "Clicked row" << row << "col" << col << (ismine ? " A mine!" : " ");

    QPushButton *btn = buttons[row][col];
    if (ismine) {
        btn->setText("*");
        btn->setStyleSheet("background-color: red;");
        qDebug() << "BOOM at" << row << col;
        ShowMinesAndDisable();
    } else {
        int v = gameboard->ValueAt(row, col);
        btn->setText(v == 0 ? "" : QString::number(v));
    }
    btn->setEnabled(false);   // revealed cells can't be clicked again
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
    for(int i = 0; i < 3; i++){
        char c = 65 + i;
        QString str;
        str += c;
        auto *btn = new QPushButton(str);
        btn->setFixedSize(32, 32);
        grid->addWidget(btn, 0, i);
    }

    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++){
            QString str = QChar('0' + r) + ' ' + QChar('0'+ c);
            auto *btn = new QPushButton(str);
            btn->setFixedSize(32, 32);
            grid->addWidget(btn, r, c);
            buttons[r][c] = btn;
            //attach properties to each button so we know who it is.
            btn->setProperty("row", r);
            btn->setProperty("col", c);
            //wire the button click event to the handler
            connect(btn, &QPushButton::clicked, this, &MainWindow::ButtonClicked);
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
    board_rows = 7;
    board_cols = 7;
    board_mines = 7;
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
    board_rows = 10;
    board_cols = 10;
    board_mines = 10;
    NewGame();
}

void MainWindow::LargeBoard()
{
    qDebug() << "large board requested";
    board_rows = 20;
    board_cols = 20;
    board_mines = 20;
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

