#include "cellbutton.h"



CellButton::CellButton(int r, int c, QWidget *parent)
    : QPushButton(parent), row(r), col(c)
{
}


/*
 * void CellButton::mousePressEvent(QMouseEvent *event)
 * Qt does not handle right click events by default.
 * Catches mouseevents on this class which is our button class
 * checks for right click to handle a right click, otherwise sends the event on
 *
 */
void CellButton::mousePressEvent(QMouseEvent *event)
{
    qDebug() << "mouse event captured";
    if (event->button() == Qt::RightButton) {
        qDebug() << "mouse event was a right click";
        emit rightClicked(row, col);
        return;                              // don't let the button "press"
    }
    QPushButton::mousePressEvent(event);     // left click: normal behavior, so clicked still fires
}

/*
 * void CellButton::changeEvent(QEvent *event)
 * Diagnostic function
 */
void CellButton::changeEvent(QEvent *event)
{
    if (event->type() == QEvent::EnabledChange)
        qDebug() << "cell" << row << col << "enabled ->" << isEnabled();
    QPushButton::changeEvent(event);
}
