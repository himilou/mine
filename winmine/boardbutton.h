#pragma once

#include <windows.h>
#include <objidl.h>
#include <gdiplus.h>

// A push button that remembers which board cell it stands for
class BoardButton
{
    public:
        BoardButton(HWND parent, HINSTANCE instance, unsigned row, unsigned col, int x, int y, int size);
        ~BoardButton();

        // the window holds a pointer to this object, so it must not be copied
        BoardButton(const BoardButton&) = delete;
        BoardButton& operator=(const BoardButton&) = delete;

        HWND Handle() const;

        // returns the BoardButton that owns a board button window
        static BoardButton* FromHandle(HWND handle);

        void SetText(const wchar_t* text);
        void SetImage(Gdiplus::Image* newImage);    // nullptr removes it
        void SetBackColor(COLORREF color);
        void Reveal();      // shows the button pushed in and stops further clicks
        void Draw(const DRAWITEMSTRUCT& item) const;    // called for WM_DRAWITEM

        unsigned row = 0;
        unsigned col = 0;
        bool flagged = false;
        bool revealed = false;
        COLORREF textColor = RGB(0, 0, 0);
        COLORREF backColor = 0;
        bool hasBackColor = false;
        Gdiplus::Image* image = nullptr;    // owned by MainWindow

    private:
        HWND hwnd = nullptr;
};
