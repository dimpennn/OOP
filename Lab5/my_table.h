#pragma once
#include <windows.h>
#include <vector>
#include <string>

#define IDD_MYTABLE      500
#define IDC_TABLE_LIST   501
#define IDC_TABLE_DELETE 502

class MyTable
{
public:
    using RowCallback = void(*)(int index);

private:
    struct RowData
    {
        std::wstring name;
        long x1, y1, x2, y2;
    };

    HWND hWndDlg = nullptr;
    std::vector<RowData> rows;
    int selectedIndex = -1;

    RowCallback onSelectCallback = nullptr;
    RowCallback onDeleteCallback = nullptr;

    void InsertRowToListView(int index, const RowData& row);
    void DeleteSelectedRow();
    void OnInitDialog(HWND hDlg);

    static INT_PTR CALLBACK DlgProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam);

public:
    MyTable() = default;
    ~MyTable();

    void Toggle(HINSTANCE hInst, HWND hWndParent);
    void Close();
    bool IsOpen() const { return hWndDlg != nullptr; }

    void Add(const wchar_t* name, long x1, long y1, long x2, long y2);
    void Clear();

    void SetOnSelectCallback(RowCallback cb) { onSelectCallback = cb; }
    void SetOnDeleteCallback(RowCallback cb) { onDeleteCallback = cb; }
};