#include "pch.h"
#include "framework.h"
#include <commctrl.h>
#include <cstdio>
#include <cstring>
#include <cctype>
#include "Resource.h"
#include "my_editor.h"

#pragma comment(lib, "comctl32.lib")

MyEditor* MyEditor::p_instance = nullptr;

MyEditor* MyEditor::getInstance()
{
    if (!p_instance)
    {
        p_instance = new MyEditor();
    }
    return p_instance;
}

void MyEditor::destroyInstance()
{
    if (p_instance)
    {
        delete p_instance;
        p_instance = nullptr;
    }
}

int ids[6] = {
        IDM_POINT,
        IDM_LINE,
        IDM_RECT,
        IDM_ELLIPSE,
        IDM_LINE00,
        IDM_CUBE
};

MyEditor::MyEditor() {}

MyEditor::~MyEditor()
{
    if (pcurrent) {
        delete pcurrent;
        pcurrent = nullptr;
    }

    ClearShapes();

    for (Shape* proto : prototypes)
    {
        delete proto;
    }
    prototypes.clear();
}

void MyEditor::RegisterPrototype(Shape* proto)
{
    if (proto)
    {
        prototypes.push_back(proto);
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

void MyEditor::ClearShapes()
{
    if (pshape)
    {
        for (int i = 0; i < count; i++)
        {
            delete pshape[i];
        }
        delete[] pshape;
        pshape = nullptr;
    }
    capacity = 0;
    count = 0;
    selectedIndex = -1;
}

void MyEditor::NewDocument()
{
    ClearShapes();
    currentFilePath.clear();
    isModified = false;
}

bool MyEditor::SaveToFile(const wchar_t* filename)
{
    if (!filename || filename[0] == L'\0')
    {
        return false;
    }

    FILE* fout = nullptr;
    if (_wfopen_s(&fout, filename, L"wt") != 0 || !fout)
    {
        return false;
    }

    for (int i = 0; i < count; i++)
    {
        if (pshape[i])
        {
            long x1, y1, x2, y2;
            pshape[i]->GetCoords(x1, y1, x2, y2);
            fprintf(fout, "%s\t%ld\t%ld\t%ld\t%ld\n",
                pshape[i]->GetClassName(), x1, y1, x2, y2);
        }
    }

    fclose(fout);
    currentFilePath = filename;
    isModified = false;
    return true;
}

bool MyEditor::LoadFromFile(const wchar_t* filename)
{
    if (!filename || filename[0] == L'\0')
    {
        return false;
    }

    FILE* fin = nullptr;
    if (_wfopen_s(&fin, filename, L"rt") != 0 || !fin)
    {
        return false;
    }

    std::vector<Shape*> loaded;
    int nonEmptyLines = 0;
    char buf[256];
    char className[64];
    long x1, y1, x2, y2;

    while (fgets(buf, sizeof(buf), fin))
    {
        bool hasContent = false;
        for (const char* p = buf; *p != '\0'; ++p)
        {
            if (!std::isspace(static_cast<unsigned char>(*p)))
            {
                hasContent = true;
                break;
            }
        }
        if (!hasContent) continue;

        nonEmptyLines++;
        if (sscanf_s(buf, "%63[^\t\r\n]\t%ld\t%ld\t%ld\t%ld",
            className, static_cast<unsigned>(_countof(className)),
            &x1, &y1, &x2, &y2) == 5)
        {
            for (Shape* proto : prototypes)
            {
                if (strcmp(className, proto->GetClassName()) == 0)
                {
                    Shape* obj = proto->Clone();
                    obj->Set(x1, y1, x2, y2);
                    loaded.push_back(obj);
                    break;
                }
            }
        }
    }

    fclose(fin);
    
    if (nonEmptyLines > 0 && loaded.empty())
    {
        return false;
    }

    ClearShapes();
    for (Shape* obj : loaded)
    {
        AddShape(obj);
    }

    currentFilePath = filename;
    isModified = false;
    return true;
}

const Shape* MyEditor::GetShape(int index) const
{
    if (index >= 0 && index < count) return pshape[index];
    return nullptr;
}

const Shape* MyEditor::GetLastShape() const
{
    if (count > 0) return pshape[count - 1];
    return nullptr;
}

void MyEditor::SelectShape(int index)
{
    selectedIndex = (index >= 0 && index < count) ? index : -1;
}

void MyEditor::RemoveShape(int index)
{
    if (index < 0 || index >= count) return;

    delete pshape[index];
    for (int i = index; i < count - 1; i++)
    {
        pshape[i] = pshape[i + 1];
    }
    pshape[count - 1] = nullptr;
    count--;

    if (selectedIndex == index)
        selectedIndex = -1;
    else if (selectedIndex > index)
        selectedIndex--;

    isModified = true;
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
    SetCapture(hWnd);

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

bool MyEditor::OnLBup(HWND hWnd)
{
    if (!isDrawing || !pcurrent) return false;

    isDrawing = false;
    ReleaseCapture();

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
    isModified = true;

    InvalidateRect(hWnd, NULL, TRUE);
    return true;
}

void MyEditor::OnPaint(HWND hWnd, HDC hdc)
{
    if (!pshape) return;

    for (int i = 0; i < count; i++) {
        if (pshape[i]) {
            bool isSel = (i == selectedIndex);
            pshape[i]->SetRubber(false);
            pshape[i]->SetSelected(isSel);

            if (isSel)
            {
                HPEN hSelPen = CreatePen(PS_SOLID, 3, RGB(220, 0, 0));
                HPEN hOldPen = (HPEN)SelectObject(hdc, hSelPen);
                pshape[i]->Show(hdc);
                SelectObject(hdc, hOldPen);
                DeleteObject(hSelPen);
            }
            else
            {
                pshape[i]->Show(hdc);
            }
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

    int ids[6] = {
        IDM_POINT,
        IDM_LINE,
        IDM_RECT,
        IDM_ELLIPSE,
        IDM_LINE00,
        IDM_CUBE
    };

    for (int id : ids) {
        SendMessage(hWndToolbar, TB_PRESSBUTTON, id, (id == currentMenu) ? TRUE : FALSE);
    }
}
