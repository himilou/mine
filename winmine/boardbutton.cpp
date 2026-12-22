#include "boardbutton.h"
#include "log.h"
#include "resource.h"

BoardButton::BoardButton(HWND parent, HINSTANCE instance, unsigned row, unsigned col, int x, int y, int size)
    : row(row), col(col)
{
    hwnd = CreateWindowW(L"BUTTON", L"", WS_CHILD | WS_VISIBLE | BS_OWNERDRAW,
                         x, y, size, size, parent,
                         reinterpret_cast<HMENU>(static_cast<INT_PTR>(IDC_BOARD_BUTTON)), instance, nullptr);
    if (!hwnd)
    {
        Log("ERROR") << "Failed to create button " << row << "," << col;
        return;
    }

    // lets code that only has the HWND get back to this object
    SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(this));
}

BoardButton::~BoardButton()
{
    if (hwnd)
    {
        DestroyWindow(hwnd);
    }
}

BoardButton* BoardButton::FromHandle(HWND handle)
{
    return reinterpret_cast<BoardButton*>(GetWindowLongPtrW(handle, GWLP_USERDATA));
}

void BoardButton::SetText(const wchar_t* text)
{
    SetWindowTextW(hwnd, text);
    InvalidateRect(hwnd, nullptr, TRUE);
}

void BoardButton::SetImage(Gdiplus::Image* newImage)
{
    image = newImage;
    InvalidateRect(hwnd, nullptr, TRUE);
}

void BoardButton::SetBackColor(COLORREF color)
{
    backColor = color;
    hasBackColor = true;
    InvalidateRect(hwnd, nullptr, TRUE);
}

void BoardButton::Reveal()
{
    revealed = true;
    EnableWindow(hwnd, FALSE);
    InvalidateRect(hwnd, nullptr, TRUE);
}

// An owner-drawn button, because a standard one ignores text colors
void BoardButton::Draw(const DRAWITEMSTRUCT& item) const
{
    RECT rect = item.rcItem;
    if (revealed || hasBackColor)
    {
        COLORREF fill = GetSysColor(COLOR_BTNFACE);
        if (hasBackColor)
        {
            fill = backColor;
        }
        SetDCBrushColor(item.hDC, fill);
        FillRect(item.hDC, &rect, static_cast<HBRUSH>(GetStockObject(DC_BRUSH)));
        DrawEdge(item.hDC, &rect, BDR_SUNKENOUTER, BF_RECT);
    }
    else
    {
        UINT state = DFCS_BUTTONPUSH;
        if (item.itemState & ODS_SELECTED)
        {
            state |= DFCS_PUSHED;
        }
        DrawFrameControl(item.hDC, &rect, DFC_BUTTON, state);
    }

    if (image)
    {
        const int margin = 3;
        Gdiplus::Graphics graphics(item.hDC);
        graphics.DrawImage(image, static_cast<INT>(rect.left) + margin, static_cast<INT>(rect.top) + margin,
                           static_cast<INT>(rect.right - rect.left) - 2 * margin,
                           static_cast<INT>(rect.bottom - rect.top) - 2 * margin);
        return;
    }

    wchar_t text[4] = {};
    GetWindowTextW(hwnd, text, 4);
    SetBkMode(item.hDC, TRANSPARENT);
    SetTextColor(item.hDC, textColor);
    DrawTextW(item.hDC, text, -1, &rect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
}

HWND BoardButton::Handle() const
{
    return hwnd;
}
