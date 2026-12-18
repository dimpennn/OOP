// Lab2.cpp : Defines the entry point for the application.
//

#include "pch.h"
#include "framework.h"
#include "Lab2.h"
#include "my_editor.h"
#include "my_table.h"

#include "point.h"
#include "line.h"
#include "rectangle.h"
#include "ellipse.h"
#include "line00.h"
#include "cube.h"

#include <commctrl.h> 
#include <commdlg.h>
#include <string>
#pragma comment(lib, "comctl32.lib")
#pragma comment(lib, "comdlg32.lib")

MyTable g_Table;

// Global Variables:
HINSTANCE hInst;                                // current instance
HWND hWndMain = nullptr;
WCHAR szTitle[MAX_LOADSTRING];                  // The title bar text
WCHAR szWindowClass[MAX_LOADSTRING];            // the main window class name

void UpdateWindowTitle(HWND hWnd)
{
    const std::wstring& path = MyEditor::getInstance()->GetCurrentFilePath();
    if (path.empty())
    {
        SetWindowTextW(hWnd, szTitle);
        return;
    }

    size_t pos = path.find_last_of(L"\\/");
    std::wstring fileName = (pos == std::wstring::npos) ? path : path.substr(pos + 1);
    std::wstring fullTitle = std::wstring(szTitle) + L" - " + fileName;
    SetWindowTextW(hWnd, fullTitle.c_str());
}

void OnTableRowSelected(int index)
{
    MyEditor::getInstance()->SelectShape(index);
    if (hWndMain)
    {
        InvalidateRect(hWndMain, NULL, TRUE);
    }
}

void OnTableRowDeleted(int index)
{
    MyEditor::getInstance()->RemoveShape(index);
    if (hWndMain)
    {
        InvalidateRect(hWndMain, NULL, TRUE);
    }
}

bool SaveShapesAsDialog(HWND hWnd)
{
    MyEditor* ped = MyEditor::getInstance();
    wchar_t filePath[MAX_PATH] = L"drawing.txt";

    if (ped->HasFilePath())
    {
        wcsncpy_s(filePath, ped->GetCurrentFilePath().c_str(), _TRUNCATE);
    }

    OPENFILENAMEW ofn{};
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = hWnd;
    ofn.lpstrFilter = L"Text files (*.txt)\0*.txt\0Other files (*.*)\0*.*\0";
    ofn.lpstrFile = filePath;
    ofn.nMaxFile = MAX_PATH;
    ofn.lpstrDefExt = L"txt";
    ofn.Flags = OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;

    if (GetSaveFileNameW(&ofn))
    {
        if (ped->SaveToFile(filePath))
        {
            UpdateWindowTitle(hWnd);
            return true;
        }
        MessageBoxW(hWnd, L"Can`t save file", L"Saving error", MB_OK | MB_ICONERROR);
    }
    return false;
}

void SaveShapes(HWND hWnd)
{
    MyEditor* ped = MyEditor::getInstance();
    if (ped->HasFilePath())
    {
        if (ped->SaveToFile(ped->GetCurrentFilePath().c_str()))
        {
            UpdateWindowTitle(hWnd);
        }
        else
        {
            MessageBoxW(hWnd, L"Can`t rewrite file", L"Saving error", MB_OK | MB_ICONERROR);
        }
    }
    else
    {
        SaveShapesAsDialog(hWnd);
    }
}

void LoadShapesFromDialog(HWND hWnd)
{
    wchar_t filePath[MAX_PATH] = L"";

    OPENFILENAMEW ofn{};
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = hWnd;
    ofn.lpstrFilter = L"Text files (*.txt)\0*.txt\0Other files (*.*)\0*.*\0";
    ofn.lpstrFile = filePath;
    ofn.nMaxFile = MAX_PATH;
    ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;

    if (GetOpenFileNameW(&ofn))
    {
        MyEditor* ped = MyEditor::getInstance();
        if (ped->LoadFromFile(filePath))
        {
            g_Table.Clear();
            for (int i = 0; i < ped->GetCount(); i++)
            {
                const Shape* sh = ped->GetShape(i);
                if (sh)
                {
                    long x1, y1, x2, y2;
                    sh->GetCoords(x1, y1, x2, y2);
                    g_Table.Add(sh->GetName(), x1, y1, x2, y2);
                }
            }
            UpdateWindowTitle(hWnd);
            InvalidateRect(hWnd, NULL, TRUE);
        }
        else
        {
            MessageBoxW(hWnd, L"Can`t open file", L"File open error", MB_OK | MB_ICONERROR);
        }
    }
}

// Forward declarations of functions included in this code module:
ATOM                MyRegisterClass(HINSTANCE hInstance);
BOOL                InitInstance(HINSTANCE, int);
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK    About(HWND, UINT, WPARAM, LPARAM);

int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
                     _In_opt_ HINSTANCE hPrevInstance,
                     _In_ LPWSTR    lpCmdLine,
                     _In_ int       nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    // TODO: Place code here.
    INITCOMMONCONTROLSEX icce{};
    icce.dwSize = sizeof(icce);
    icce.dwICC = ICC_BAR_CLASSES | ICC_LISTVIEW_CLASSES;
    InitCommonControlsEx(&icce);

    // Initialize global strings
    LoadStringW(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);
    LoadStringW(hInstance, IDC_LAB2, szWindowClass, MAX_LOADSTRING);
    MyRegisterClass(hInstance);

    // Perform application initialization:
    if (!InitInstance (hInstance, nCmdShow))
    {
        return FALSE;
    }

    HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_LAB2));

    MSG msg;

    // Main message loop:
    while (GetMessage(&msg, nullptr, 0, 0))
    {
        if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }

    return (int) msg.wParam;
}



//
//  FUNCTION: MyRegisterClass()
//
//  PURPOSE: Registers the window class.
//
ATOM MyRegisterClass(HINSTANCE hInstance)
{
    WNDCLASSEXW wcex;

    wcex.cbSize = sizeof(WNDCLASSEX);

    wcex.style          = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc    = WndProc;
    wcex.cbClsExtra     = 0;
    wcex.cbWndExtra     = 0;
    wcex.hInstance      = hInstance;
    wcex.hIcon          = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_LAB2));
    wcex.hCursor        = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground  = (HBRUSH)(COLOR_WINDOW+1);
    wcex.lpszMenuName   = MAKEINTRESOURCEW(IDC_LAB2);
    wcex.lpszClassName  = szWindowClass;
    wcex.hIconSm        = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

    return RegisterClassExW(&wcex);
}

//
//   FUNCTION: InitInstance(HINSTANCE, int)
//
//   PURPOSE: Saves instance handle and creates main window
//
//   COMMENTS:
//
//        In this function, we save the instance handle in a global variable and
//        create and display the main program window.
//
BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
   hInst = hInstance; // Store instance handle in our global variable

   HWND hWnd = CreateWindowW(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW,
      CW_USEDEFAULT, 0, CW_USEDEFAULT, 0, nullptr, nullptr, hInstance, nullptr);

   if (!hWnd)
   {
      return FALSE;
   }

   hWndMain = hWnd;

   ShowWindow(hWnd, nCmdShow);
   UpdateWindow(hWnd);

   return TRUE;
}

//
//  FUNCTION: WndProc(HWND, UINT, WPARAM, LPARAM)
//
//  PURPOSE: Processes messages for the main window.
//
//  WM_COMMAND  - process the application menu
//  WM_PAINT    - Paint the main window
//  WM_DESTROY  - post a quit message and return
//
//
LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    int wmId, wmEvent;
    MyEditor* ped = MyEditor::getInstance();

    switch (message)
    {
    case WM_CREATE:
        ped->OnCreate(hWnd);

        ped->RegisterPrototype(new PointShape());
        ped->RegisterPrototype(new LineShape());
        ped->RegisterPrototype(new RectShape());
        ped->RegisterPrototype(new EllipseShape());
        ped->RegisterPrototype(new Line00Shape());
        ped->RegisterPrototype(new CubeShape());

        g_Table.SetOnSelectCallback(OnTableRowSelected);
        g_Table.SetOnDeleteCallback(OnTableRowDeleted);
        break;
    case WM_NOTIFY:
        if (ped) ped->OnNotify(hWnd, wParam, lParam);
        break;
    case WM_SIZE:
        if (ped) ped->OnSize(hWnd);
        break;
    case WM_LBUTTONDOWN:     //натиснуто ліву кнопку миші  
        if (ped) ped->OnLBdown(hWnd);
        break;
    case WM_LBUTTONUP:        //відпущено ліву кнопку миші 
        if (ped->OnLBup(hWnd))
        {
            const Shape* last = ped->GetLastShape();
            if (last)
            {
                long x1, y1, x2, y2;
                last->GetCoords(x1, y1, x2, y2);
                g_Table.Add(last->GetName(), x1, y1, x2, y2);
            }
        }
        break;
    case WM_MOUSEMOVE:       //пересунуто мишу у клієнтській частині вікна 
        if (ped) ped->OnMouseMove(hWnd);
        break;
    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hWnd, &ps);
        if (ped) ped->OnPaint(hWnd, hdc);
        EndPaint(hWnd, &ps);
    }
    break;
    case WM_INITMENUPOPUP:   //позначка пунктів меню – якщо потрібно  
        if (ped) ped->OnInitMenuPopup(hWnd, wParam);
        break;
    case WM_COMMAND:
        {
            wmId = LOWORD(wParam);
            wmEvent = HIWORD(wParam);
            // Parse the menu selections:
            switch (wmId)
            {
            case IDM_POINT:
                if (ped) ped->Start(new PointShape(), IDM_POINT); 
                break;
            case IDM_LINE:
                if (ped) ped->Start(new LineShape(), IDM_LINE); 
                break;
            case IDM_RECT:
                if (ped) ped->Start(new RectShape(), IDM_RECT); 
                break;
            case IDM_ELLIPSE:
                if (ped) ped->Start(new EllipseShape(), IDM_ELLIPSE); 
                break;
            case IDM_LINE00:
                if (ped) ped->Start(new Line00Shape(), IDM_LINE00); 
                break;
            case IDM_CUBE:
                if (ped) ped->Start(new CubeShape(), IDM_CUBE); 
                break;
            case IDM_TABLE:
                g_Table.Toggle(hInst, hWnd);
                break;
            case IDM_FILE_NEW:
                ped->NewDocument();
                g_Table.Clear();
                UpdateWindowTitle(hWnd);
                InvalidateRect(hWnd, NULL, TRUE);
                break;
            case IDM_FILE_OPEN:
                LoadShapesFromDialog(hWnd);
                break;
            case IDM_FILE_SAVE:
                SaveShapes(hWnd);
                break;
            case IDM_FILE_SAVE_AS:
                SaveShapesAsDialog(hWnd);
                break;
            case IDM_ABOUT:
                DialogBox(hInst, MAKEINTRESOURCE(IDD_ABOUTBOX), hWnd, About);
                break;
            case IDM_EXIT:
                DestroyWindow(hWnd);
                break;
            default:
                return DefWindowProc(hWnd, message, wParam, lParam);
            }
        }
        break;
    case WM_DESTROY:
        g_Table.Close();
        MyEditor::destroyInstance();
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}

// Message handler for about box.
INT_PTR CALLBACK About(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    UNREFERENCED_PARAMETER(lParam);
    switch (message)
    {
    case WM_INITDIALOG:
        return (INT_PTR)TRUE;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)
        {
            EndDialog(hDlg, LOWORD(wParam));
            return (INT_PTR)TRUE;
        }
        break;
    }
    return (INT_PTR)FALSE;
}