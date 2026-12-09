#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPushButton>
#include <QGridLayout>
#include <QMenuBar>
#include <QAction>
#include <QMessageBox>
#include <QIcon>
#include <memory>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFrame>
#include <QLabel>
#include "cellbutton.h"
#include "../engine/Board.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

//definitions for board sizes and mine count
const unsigned SMALL_ROWS = 7;
const unsigned SMALL_COLS = 7;
const unsigned  SMAll_MINES = 7;

const unsigned MEDIUM_ROWS = 10;
const unsigned MEDIUM_COLS = 10;
const unsigned MEDIUM_MINES = 15;

const unsigned LARGE_ROWS = 20;
const unsigned LARGE_COLS = 20;
const unsigned LARGE_MINES = 30;

//mine identifier color array. Used in stylesheet to color mine closeness numbers.

static const char *numColors[] = { "", "blue", "green", "red", "navy",
                                  "maroon", "teal", "black", "gray" };

class MainWindow : public QMainWindow
{
    Q_OBJECT

private:
    Ui::MainWindow *ui;
    QGridLayout *grid = nullptr;
    QWidget     *boardWidget = nullptr;

    QLabel  *mineLabel   = nullptr;
    QLabel  *timeLabel = nullptr;

    QIcon flagIcon;
    QIcon mineIcon;
    QIcon wrongIcon;

    unsigned mines_marked = 0;

    unsigned board_rows = 0;
    unsigned board_cols = 0;
    unsigned board_mines = 0;

    std::unique_ptr<Board> gameboard =  nullptr;
    std::vector<std::vector<QPushButton*>> buttons;
public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    void InitializeButtons(QGridLayout* grid, unsigned rows, unsigned cols);
    void OnCellClicked(int row, int col);
    void OnCellRightClicked(int row, int col);
    void ShowMinesAndDisable();
    void CreateMenuBar();
    void NewGame();
    void SmallBoard();
    void MediumBoard();
    void LargeBoard();
    void ClearButtons();
    void GameOver(bool winner);


    //slots marks functions that response to signals
private slots:
    void ButtonClicked();
};
#endif // MAINWINDOW_H
