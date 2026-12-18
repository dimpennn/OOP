#include "pch.h"
#include "framework.h"
#include <commctrl.h>
#include <cstdio>
#include "my_table.h"

MyTable::~MyTable()
{
    Close();
}

void MyTable::Toggle(HINSTANCE hInst, HWND hWndParent)
{
    if (hWndDlg)
    {
        Close();
    }

    hWndDlg = CreateDialogParamW(
        hInst,
        MAKEINTRESOURCEW(IDD_MYTABLE),
        hWndParent,
        DlgProc,
        reinterpret_cast<LPARAM>(this)
    );

    if (hWndDlg)
    {
        ShowWindow(hWndDlg, SW_SHOW);
    }
}

void MyTable::Close()
{
    if (hWndDlg)
    {
        DestroyWindow(hWndDlg);
        hWndDlg = nullptr;
    }
}

void MyTable::Add(const wchar_t* name, long x1, long y1, long x2, long y2)
{
    RowData row{ name ? name : L"Unknown", x1, y1, x2, y2 };
    rows.push_back(row);

    if (hWndDlg)
    {
        InsertRowToListView(static_cast<int>(rows.size()) - 1, row);
    }
}

void MyTable::Clear()
{
    rows.clear();
    selectedIndex = -1;

    if (hWndDlg)
    {
        HWND hList = GetDlgItem(hWndDlg, IDC_TABLE_LIST);
        if (hList)
        {
            ListView_DeleteAllItems(hList);
        }
    }
}

void MyTable::InsertRowToListView(int index, const RowData& row)
{
    HWND hList = GetDlgItem(hWndDlg, IDC_TABLE_LIST);
    if (!hList) return;

    LVITEMW lvi{};
    lvi.mask = LVIF_TEXT;
    lvi.iItem = index;
    lvi.iSubItem = 0;
    lvi.pszText = const_cast<LPWSTR>(row.name.c_str());
    ListView_InsertItem(hList, &lvi);

    wchar_t buf[32];
    long coords[4] = { row.x1, row.y1, row.x2, row.y2 };
    for (int col = 0; col < 4; col++)
    {
        swprintf_s(buf, L"%ld", coords[col]);
        ListView_SetItemText(hList, index, col + 1, buf);
    }

    ListView_EnsureVisible(hList, index, FALSE);
}

void MyTable::DeleteSelectedRow()
{
    if (!hWndDlg) return;

    HWND hList = GetDlgItem(hWndDlg, IDC_TABLE_LIST);
    int idx = ListView_GetNextItem(hList, -1, LVNI_SELECTED);

    if (idx >= 0 && idx < static_cast<int>(rows.size()))
    {
        rows.erase(rows.begin() + idx);
        ListView_DeleteItem(hList, idx);

        selectedIndex = -1;
        if (onSelectCallback) onSelectCallback(-1);
        if (onDeleteCallback) onDeleteCallback(idx);
    }
}

void MyTable::OnInitDialog(HWND hDlg)
{
    HWND hList = GetDlgItem(hDlg, IDC_TABLE_LIST);
    if (!hList) return;

    ListView_SetExtendedListViewStyle(hList, LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);

    const wchar_t* headers[5] = { L"Object", L"x1", L"y1", L"x2", L"y2" };
    const int widths[5] = { 165, 58, 58, 58, 58 };

    for (int i = 0; i < 5; i++)
    {
        LVCOLUMNW lvc{};
        lvc.mask = LVCF_TEXT | LVCF_WIDTH | LVCF_SUBITEM;
        lvc.pszText = const_cast<LPWSTR>(headers[i]);
        lvc.cx = widths[i];
        lvc.iSubItem = i;
        ListView_InsertColumn(hList, i, &lvc);
    }

    for (int i = 0; i < static_cast<int>(rows.size()); i++)
    {
        InsertRowToListView(i, rows[i]);
    }
}

INT_PTR CALLBACK MyTable::DlgProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    MyTable* pThis = reinterpret_cast<MyTable*>(GetWindowLongPtrW(hDlg, GWLP_USERDATA));

    switch (message)
    {
    case WM_INITDIALOG:
        pThis = reinterpret_cast<MyTable*>(lParam);
        SetWindowLongPtrW(hDlg, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(pThis));
        if (pThis)
        {
            pThis->hWndDlg = hDlg;
            pThis->OnInitDialog(hDlg);
        }
        return TRUE;

    case WM_SYSCOMMAND:
        if (wParam == SC_CLOSE)
        {
            DestroyWindow(hDlg);
            return TRUE;
        }
        break;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDC_TABLE_DELETE && pThis)
        {
            pThis->DeleteSelectedRow();
            return TRUE;
        }
        if (LOWORD(wParam) == IDCANCEL)
        {
            DestroyWindow(hDlg);
            return TRUE;
        }
        break;

    case WM_NOTIFY:
        if (pThis && reinterpret_cast<LPNMHDR>(lParam)->idFrom == IDC_TABLE_LIST)
        {
            LPNMHDR pnmh = reinterpret_cast<LPNMHDR>(lParam);
            if (pnmh->code == LVN_ITEMCHANGED)
            {
                LPNMLISTVIEW pnmv = reinterpret_cast<LPNMLISTVIEW>(lParam);
                if (pnmv->uChanged & LVIF_STATE)
                {
                    HWND hList = GetDlgItem(hDlg, IDC_TABLE_LIST);
                    int sel = ListView_GetNextItem(hList, -1, LVNI_SELECTED);
                    if (sel != pThis->selectedIndex)
                    {
                        pThis->selectedIndex = sel;
                        if (pThis->onSelectCallback)
                        {
                            pThis->onSelectCallback(sel);
                        }
                    }
                }
            }
            else if (pnmh->code == LVN_KEYDOWN)
            {
                LPNMLVKEYDOWN pnkd = reinterpret_cast<LPNMLVKEYDOWN>(lParam);
                if (pnkd->wVKey == VK_DELETE)
                {
                    pThis->DeleteSelectedRow();
                }
            }
        }
        break;

    case WM_DESTROY:
        if (pThis)
        {
            pThis->hWndDlg = nullptr;
            pThis->selectedIndex = -1;
            if (pThis->onSelectCallback)
            {
                pThis->onSelectCallback(-1);
            }
        }
        break;
    }

    return FALSE;
}