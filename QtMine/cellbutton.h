#ifndef CELLBUTTON_H
#define CELLBUTTON_H

#include <QPushButton>
#include <QMouseEvent>

class CellButton : public QPushButton
{
    Q_OBJECT          // required for any class that declares signals or slots
public:
    CellButton(int row, int col, QWidget *parent = nullptr);
    int Row() const { return row; }
    int Col() const { return col; }

signals:
    void rightClicked(int row, int col);


protected:
    void mousePressEvent(QMouseEvent *event) override;
    void changeEvent(QEvent *event) override;

private:
    int row;
    int col;
};

#endif // CELLBUTTON_H
