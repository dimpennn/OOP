#include "pch.h"
#include "framework.h"
#include <commctrl.h>
#include "Resource.h"
#include "my_editor.h"

#pragma comment(lib, "comctl32.lib")

int ids[6] = {
        IDM_POINT,
        IDM_LINE,
        IDM_RECT,
        IDM_ELLIPSE,
        IDM_LINE00,
        IDM_CUBE
};

MyEditor::MyEditor()
{
    pshape = nullptr;
    pcurrent = nullptr;
    capacity = 0;
    count = 0;
    isDrawing = false;
    hWndToolbar = nullptr;
    currentMenu = 0;
}

MyEditor::~MyEditor()
{
    if (pcurrent) {
        delete pcurrent;
        pcurrent = nullptr;
    }

    if (pshape) {
        for (int i = 0; i < count; i++) {
            delete pshape[i];
        }
        delete[] pshape;
        pshape = nullptr;
    }
}

void MyEditor::AddShape(Shape* pShape)
{
    if (count >= capacity) {
        int newCapacity = (capacity == 0) ? 16 : capacity * 2;
        Shape** newArray = new Shape * [newCapacity];

        for (int i = 0; i < count; i++) {
            newArray[i] = pshape[i];
        }

        delete[] pshape;
        pshape = newArray;
        capacity = newCapacity;
    }

    pshape[count++] = pShape;
}

void MyEditor::Start(Shape* pShape, int menuId)
{
    if (pcurrent) {
        delete pcurrent;
    }

    pcurrent = pShape;
    isDrawing = false;

    if (menuId != 0) {
        currentMenu = menuId;
    }

    UpdateToolbarButtons();
}

void MyEditor::OnLBdown(HWND hWnd)
{
    if (!pcurrent) return;

    isDrawing = true;

    POINT pt;
    GetCursorPos(&pt);
    ScreenToClient(hWnd, &pt);
    xstart = xend = pt.x;
    ystart = yend = pt.y;
}

void MyEditor::OnMouseMove(HWND hWnd)
{
    if (!isDrawing || !pcurrent) return;

    HDC hdc = GetDC(hWnd);
    SetROP2(hdc, R2_NOTXORPEN);

    HPEN hPen = CreatePen(PS_DOT, 1, RGB(0, 0, 0));
    HPEN hPenOld = (HPEN)SelectObject(hdc, hPen);

    pcurrent->SetRubber(true);

    // Стираємо попередній "гумовий" слід
    pcurrent->Set(xstart, ystart, xend, yend);
    pcurrent->Show(hdc);

    // Зчитуємо нові координати курсора
    POINT pt;
    GetCursorPos(&pt);
    ScreenToClient(hWnd, &pt);
    xend = pt.x;
    yend = pt.y;

    // Малюємо новий "гумовий" слід
    pcurrent->Set(xstart, ystart, xend, yend);
    pcurrent->Show(hdc);

    SelectObject(hdc, hPenOld);
    DeleteObject(hPen);
    ReleaseDC(hWnd, hdc);
}

void MyEditor::OnLBup(HWND hWnd)
{
    if (!isDrawing || !pcurrent) return;

    isDrawing = false;

    POINT pt;
    GetCursorPos(&pt);
    ScreenToClient(hWnd, &pt);
    xend = pt.x;
    yend = pt.y;

    pcurrent->Set(xstart, ystart, xend, yend);
    pcurrent->SetRubber(false);

    // Зберігаємо фігуру у динамічний масив і створюємо новий екземпляр того ж типу для наступного вводу
    Shape* nextShape = pcurrent->Clone();
    AddShape(pcurrent);
    pcurrent = nextShape;

    InvalidateRect(hWnd, NULL, TRUE);
}

void MyEditor::OnPaint(HWND hWnd, HDC hdc)
{
    if (!pshape) return;

    for (int i = 0; i < count; i++) {
        if (pshape[i]) {
            pshape[i]->SetRubber(false);
            pshape[i]->Show(hdc);
        }
    }
}

void MyEditor::OnCreate(HWND hWnd)
{
    HINSTANCE hInstance = (HINSTANCE)GetWindowLongPtr(hWnd, GWLP_HINSTANCE);

    TBBUTTON tbb[6];
    ZeroMemory(tbb, sizeof(tbb));

    int commands[6] = {
        IDM_POINT,
        IDM_LINE,
        IDM_RECT,
        IDM_ELLIPSE,
        IDM_LINE00,
        IDM_CUBE
    };

    for (int i = 0; i < 6; i++) {
        tbb[i].iBitmap = i;
        tbb[i].fsState = TBSTATE_ENABLED;
        tbb[i].fsStyle = TBSTYLE_BUTTON;
        tbb[i].idCommand = commands[i];
    }

    hWndToolbar = CreateToolbarEx(
        hWnd,
        WS_CHILD | WS_VISIBLE | WS_BORDER | WS_CLIPSIBLINGS | CCS_TOP | TBSTYLE_TOOLTIPS,
        IDC_MY_TOOLBAR,
        6,
        hInstance,
        IDB_BITMAP1,
        tbb,
        6,
        24, 24, 24, 24,
        sizeof(TBBUTTON)
    );
}

void MyEditor::OnSize(HWND hWnd)
{
    RECT rc, rw;
    if (hWndToolbar) {
        GetClientRect(hWnd, &rc);
        GetWindowRect(hWndToolbar, &rw);
        MoveWindow(hWndToolbar, 0, 0, rc.right - rc.left, rw.bottom - rw.top, FALSE);
    }
}

void MyEditor::OnNotify(HWND hWnd, WPARAM wParam, LPARAM lParam)
{
    LPNMHDR pnmh = (LPNMHDR)lParam;

    if (pnmh->code == TTN_NEEDTEXT) {
        LPTOOLTIPTEXT lpttt = (LPTOOLTIPTEXT)lParam;
        switch (lpttt->hdr.idFrom) {
        case IDM_POINT:   lstrcpy(lpttt->szText, L"Point"); break;
        case IDM_LINE:    lstrcpy(lpttt->szText, L"Line"); break;
        case IDM_RECT:    lstrcpy(lpttt->szText, L"Rectangle"); break;
        case IDM_ELLIPSE: lstrcpy(lpttt->szText, L"Ellipse"); break;
        case IDM_LINE00:  lstrcpy(lpttt->szText, L"Line00"); break;
        case IDM_CUBE:    lstrcpy(lpttt->szText, L"Cube"); break;
        default:          lstrcpy(lpttt->szText, L"Unknown"); break;
        }
    }
}

void MyEditor::OnInitMenuPopup(HWND hWnd, WPARAM wParam)
{
    HMENU hMenu = GetMenu(hWnd);
    HMENU hSubMenu = GetSubMenu(hMenu, 1);

    if ((HMENU)wParam == hSubMenu) {
        for (int id : ids) {
            CheckMenuItem(hSubMenu, id, MF_UNCHECKED);
        }

        if (currentMenu) {
            CheckMenuItem(hSubMenu, currentMenu, MF_CHECKED);
        }
    }
}

void MyEditor::UpdateToolbarButtons()
{
    if (!hWndToolbar) return;

    for (int id : ids) {
        SendMessage(hWndToolbar, TB_PRESSBUTTON, id, (id == currentMenu) ? TRUE : FALSE);
    }
}