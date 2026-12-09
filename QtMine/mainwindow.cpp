#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "Board.h"



MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{

    flagIcon.addFile(":/icons/flag.png", QSize(), QIcon::Normal);
    flagIcon.addFile(":/icons/flag.png", QSize(), QIcon::Disabled);
    wrongIcon.addFile(":/icons/mine_wrong.png", QSize(), QIcon::Disabled);
    wrongIcon.addFile(":/icons/mine_wrong.png", QSize(), QIcon::Normal);
    mineIcon.addFile(":/icons/mine.png", QSize(), QIcon::Normal);
    mineIcon.addFile(":/icons/mine.png", QSize(), QIcon::Disabled);


    ui->setupUi(this);
    setWindowTitle("QtMine");
    CreateMenuBar();

    auto *mainLayout = new QVBoxLayout(ui->centralwidget);   // passing the parent = setLayout
    mainLayout->setContentsMargins(12, 12, 12, 12);
    mainLayout->setSpacing(8);

    //panel for score
    auto *panel = new QFrame;
    panel->setFrameStyle(QFrame::Panel | QFrame::Sunken);
    auto *panelLayout = new QHBoxLayout(panel);

    mineLabel   = new QLabel("010");
    panelLayout->addWidget(mineLabel);
    panelLayout->addStretch();

    timeLabel = new QLabel("0:4:12");
    panelLayout->addWidget(timeLabel);
    //panelLayout->addStretch();

    mainLayout->addWidget(panel);

    //Gridlayout arranges widgets for you. A grid layout places them by (row, column).
    boardWidget = new QWidget;
    grid = new QGridLayout(boardWidget);
    grid->setSpacing(0);
    grid->setContentsMargins(0, 0, 0, 0);
    grid->setAlignment(Qt::AlignCenter);

    mainLayout->addWidget(boardWidget, 0, Qt::AlignHCenter);

    ui->centralwidget->setLayout(grid);
    ui->centralwidget->setMinimumSize(340, 240);  //keep title from getting squished
    //resize main window to grid size
    layout()->setSizeConstraint(QLayout::SetFixedSize);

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
    if(btn->property("flagged") == true) return; //no left clicks on flagged buttons

    int cellval = gameboard->CheckClick(row, col, false);
    qDebug() << "Clicked row" << row << "col" << col << ((cellval == 1) ? " A mine!" : " ");

    if (cellval == 1) {
        btn->setIcon(mineIcon);;
        btn->setStyleSheet("background-color: red;");
        qDebug() << "BOOM at" << row << col;
        ShowMinesAndDisable();
        GameOver(false);
    } else {
        int v = gameboard->ValueAt(row, col);
        btn->setText(v == 0 ? "" : QString::number(v));
        btn->setStyleSheet(QString("color: %1;").arg(numColors[v]));
    }
    btn->setEnabled(false);   // revealed cells can't be clicked again
    if(cellval == 99){
        GameOver(true);
    }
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
    if (btn->property("flagged").toBool()) {
        btn->setIcon(QIcon()); //empty icon
        btn->setProperty("flagged", false);
        btn->setStyleSheet("");
        mines_marked--;
        QString s = QString::number(board_mines - mines_marked);
        mineLabel->setText(s);
     } else {
         btn->setIcon(flagIcon);
         btn->setProperty("flagged", true);
         btn->setStyleSheet("color: red;");
         mines_marked++;
         QString s = QString::number(board_mines - mines_marked);
         mineLabel->setText(s);
     }

     int cellval = gameboard->CheckClick(row, col, true);
     if(cellval == 99){
         GameOver(true);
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
                if(btn->property("flagged").toBool() == false){
                btn->setIcon(mineIcon);
                btn->setStyleSheet("background-color: red;");
                }
            }
            else{
                //not a mine but flagged
                if(btn->property("flagged").toBool()==true){
                    btn->setIcon(wrongIcon);
                    btn->setStyleSheet("background-color: #c8c8c8");
                }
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

    gameboard = std::make_unique<Board>(board_rows,board_cols);
    gameboard->InitializeBoard(board_mines);

    QString s = QString::number(board_mines);
    mineLabel->setText(s);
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

void MainWindow::GameOver(bool winner)
{
    QString txt = "";
    QString title = "";
    if(winner){
        title = "Winner :)";
        txt = "YOU WIN!";
    }
    else
    {
        txt = "You hit a mine. Play again?";
        title = "Looser :(";
    }
    auto answer = QMessageBox::question(this, title,
                                        txt,
                                        QMessageBox::Yes | QMessageBox::No);
    if (answer == QMessageBox::Yes)
        NewGame();
}

MainWindow::~MainWindow()
{
    if(gameboard != nullptr) gameboard.reset();
    delete ui;
}

