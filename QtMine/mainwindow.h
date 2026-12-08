#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPushButton>
#include <QGridLayout>
#include <QMenuBar>
#include <QAction>
#include "Board.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

private:
    Ui::MainWindow *ui;
    unsigned board_rows = 7;
    unsigned board_cols = 7;
    unsigned board_mines = 7;

    Board* gameboard =  nullptr;

    std::vector<std::vector<QPushButton*>> buttons;
    QGridLayout *grid = nullptr;


public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    void InitializeButtons(QGridLayout* grid, unsigned rows, unsigned cols);
    void OnCellClicked(int row, int col);
    void ShowMinesAndDisable();
    void CreateMenuBar();
    void NewGame();
    void SmallBoard();
    void MediumBoard();
    void LargeBoard();
    void ClearButtons();


    //slots marks functions that response to signals
private slots:
    void ButtonClicked();
};
#endif // MAINWINDOW_H
