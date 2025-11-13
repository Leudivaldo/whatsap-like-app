#include <windows.h>
#define _WIN32_IE 0x0500          // Necessário para alguns símbolos do commctrl.h
#include <commctrl.h>
#include <stdio.h>
#include "resource.h"

static void ShowAboutDialog(HWND hwnd)
{
    MessageBox(hwnd,
               "WhatsApp‑like App\r\nVersão 1.0",
               "Sobre",
               MB_OK | MB_ICONINFORMATION);
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    static HWND hListView = NULL;
    static HWND hEditMsg  = NULL;

    switch (uMsg)
    {
        case WM_CREATE:
        {
            /* Lista de contatos (esquerda) */
            hListView = CreateWindowEx(0,
                                        WC_LISTVIEW,
                                        NULL,
                                        WS_CHILD | WS_VISIBLE | LVS_REPORT | LVS_SINGLESEL,
                                        0, 0, 200, 400,
                                        hwnd, (HMENU)1, GetModuleHandle(NULL), NULL);

            ListView_SetExtendedListViewStyle(hListView,
                LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);

            LVCOLUMN col = {0};
            col.mask = LVCF_TEXT | LVCF_WIDTH;
            col.pszText = "Contatos";
            col.cx = 180;
            ListView_InsertColumn(hListView, 0, &col);

            /* Insere alguns itens de exemplo */
            LVITEM item = {0};
            item.mask = LVIF_TEXT;
            for (int i = 1; i <= 10; ++i) {
                char buf[64];
                sprintf(buf, "Contato %d", i);
                item.iItem = i-1;
                item.pszText = buf;
                ListView_InsertItem(hListView, &item);
            }

            /* Área de mensagens (direita) */
            hEditMsg = CreateWindowEx(WS_EX_CLIENTEDGE,
                                      "EDIT",
                                      NULL,
                                      WS_CHILD | WS_VISIBLE | WS_VSCROLL |
                                      ES_MULTILINE | ES_AUTOVSCROLL,
                                      200, 0, 400, 400,
                                      hwnd, (HMENU)2, GetModuleHandle(NULL), NULL);
            break;
        }

        case WM_SIZE:
        {
            if (hListView && hEditMsg) {
                RECT rc;
                GetClientRect(hwnd, &rc);
                MoveWindow(hListView, 0, 0, 200, rc.bottom, TRUE);
                MoveWindow(hEditMsg, 200, 0, rc.right - 200, rc.bottom, TRUE);
            }
            break;
        }

        case WM_COMMAND:
            switch (LOWORD(wParam))
            {
                case IDM_EXIT:
                    PostQuitMessage(0);
                    break;
                case IDM_ABOUT:
                    ShowAboutDialog(hwnd);
                    break;
            }
            break;

        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
                   LPSTR lpCmdLine, int nCmdShow)
{
    INITCOMMONCONTROLSEX icc = { sizeof(icc), ICC_LISTVIEW_CLASSES };
    InitCommonControlsEx(&icc);

    const char CLASS_NAME[] = "WhatsAppLike";

    WNDCLASS wc = {0};
    wc.lpfnWndProc   = WindowProc;
    wc.hInstance     = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hIcon         = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_APP));
    wc.hCursor       = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);

    if (!RegisterClass(&wc))
        return 1;

    HWND hwnd = CreateWindowEx(0,
                               CLASS_NAME,
                               "WhatsApp‑like App",
                               WS_OVERLAPPEDWINDOW,
                               CW_USEDEFAULT, CW_USEDEFAULT,
                               800, 600,
                               NULL, NULL, hInstance, NULL);
    if (!hwnd)
        return 1;

    HMENU hMenu = LoadMenu(hInstance, MAKEINTRESOURCE(IDR_MENU1));
    SetMenu(hwnd, hMenu);

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0))
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return (int)msg.wParam;
}
