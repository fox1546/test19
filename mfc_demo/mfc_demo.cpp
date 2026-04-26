// mfc_demo.cpp : 定义应用程序的入口点。
//

#include "framework.h"
#include "mfc_demo.h"
#include <commctrl.h>

#define MAX_LOADSTRING 100

#define BOARD_WIDTH 10
#define BOARD_HEIGHT 20
#define CELL_SIZE 25

#define TIMER_ID 1

HINSTANCE hInst;
WCHAR szTitle[MAX_LOADSTRING];
WCHAR szWindowClass[MAX_LOADSTRING];

HWND g_hWnd = NULL;
BOOL g_bGameRunning = FALSE;
int g_nFallSpeed = 500;
int g_nTotalLines = 0;
int g_nLineCounts[5] = { 0, 0, 0, 0, 0 };

int g_nKeyLeft = VK_LEFT;
int g_nKeyRight = VK_RIGHT;
int g_nKeyDown = VK_DOWN;
int g_nKeyRotate = VK_UP;

const int g_nDefaultKeyLeft = VK_LEFT;
const int g_nDefaultKeyRight = VK_RIGHT;
const int g_nDefaultKeyDown = VK_DOWN;
const int g_nDefaultKeyRotate = VK_UP;

int g_nBoard[BOARD_HEIGHT][BOARD_WIDTH] = { 0 };

int g_nCurrentPieceX = 0;
int g_nCurrentPieceY = 0;
int g_nCurrentPieceType = 0;
int g_nCurrentPieceRotation = 0;

const COLORREF g_Colors[8] = {
    RGB(0, 0, 0),
    RGB(255, 0, 0),
    RGB(0, 255, 0),
    RGB(0, 0, 255),
    RGB(255, 255, 0),
    RGB(255, 0, 255),
    RGB(0, 255, 255),
    RGB(255, 165, 0)
};

const int g_Pieces[7][4][4][4] = {
    {
        {{0,0,0,0},{1,1,1,1},{0,0,0,0},{0,0,0,0}},
        {{0,0,1,0},{0,0,1,0},{0,0,1,0},{0,0,1,0}},
        {{0,0,0,0},{1,1,1,1},{0,0,0,0},{0,0,0,0}},
        {{0,0,1,0},{0,0,1,0},{0,0,1,0},{0,0,1,0}}
    },
    {
        {{0,0,0,0},{0,2,2,0},{0,2,2,0},{0,0,0,0}},
        {{0,0,0,0},{0,2,2,0},{0,2,2,0},{0,0,0,0}},
        {{0,0,0,0},{0,2,2,0},{0,2,2,0},{0,0,0,0}},
        {{0,0,0,0},{0,2,2,0},{0,2,2,0},{0,0,0,0}}
    },
    {
        {{0,0,0,0},{0,3,0,0},{3,3,3,0},{0,0,0,0}},
        {{0,0,0,0},{0,3,3,0},{0,3,0,0},{0,3,0,0}},
        {{0,0,0,0},{0,0,0,0},{3,3,3,0},{0,3,0,0}},
        {{0,0,0,0},{0,3,0,0},{0,3,0,0},{0,3,3,0}}
    },
    {
        {{0,0,0,0},{0,0,4,4},{0,4,4,0},{0,0,0,0}},
        {{0,0,0,0},{0,4,0,0},{0,4,4,0},{0,0,4,0}},
        {{0,0,0,0},{0,0,4,4},{0,4,4,0},{0,0,0,0}},
        {{0,0,0,0},{0,4,0,0},{0,4,4,0},{0,0,4,0}}
    },
    {
        {{0,0,0,0},{0,5,5,0},{0,0,5,5},{0,0,0,0}},
        {{0,0,0,0},{0,0,5,0},{0,5,5,0},{0,5,0,0}},
        {{0,0,0,0},{0,5,5,0},{0,0,5,5},{0,0,0,0}},
        {{0,0,0,0},{0,0,5,0},{0,5,5,0},{0,5,0,0}}
    },
    {
        {{0,0,0,0},{6,0,0,0},{6,6,6,0},{0,0,0,0}},
        {{0,0,0,0},{0,6,6,0},{0,6,0,0},{0,6,0,0}},
        {{0,0,0,0},{0,0,0,0},{6,6,6,0},{0,0,6,0}},
        {{0,0,0,0},{0,6,0,0},{0,6,0,0},{6,6,0,0}}
    },
    {
        {{0,0,0,0},{0,0,7,0},{7,7,7,0},{0,0,0,0}},
        {{0,0,0,0},{0,7,0,0},{0,7,7,0},{0,7,0,0}},
        {{0,0,0,0},{0,0,0,0},{7,7,7,0},{0,7,0,0}},
        {{0,0,0,0},{0,7,0,0},{7,7,0,0},{0,7,0,0}}
    }
};

ATOM                MyRegisterClass(HINSTANCE hInstance);
BOOL                InitInstance(HINSTANCE, int);
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK    About(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK    ConfigDlgProc(HWND, UINT, WPARAM, LPARAM);

void InitGame();
void StartGame();
void EndGame();
void GenerateNewPiece();
BOOL CheckCollision(int x, int y, int type, int rotation);
void PlacePiece();
void CheckLines();
void DrawBoard(HDC hdc);
void DrawPiece(HDC hdc, int x, int y, int type, int rotation);
void DrawCell(HDC hdc, int x, int y, int colorIndex);
void DrawStats(HDC hdc);
void GetKeyName(int vkCode, WCHAR* pszName, int cchName);
void UpdateKeyDisplay(HWND hDlg, int nControlID, int vkCode);

int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
                     _In_opt_ HINSTANCE hPrevInstance,
                     _In_ LPWSTR    lpCmdLine,
                     _In_ int       nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    INITCOMMONCONTROLSEX icex;
    icex.dwSize = sizeof(INITCOMMONCONTROLSEX);
    icex.dwICC = ICC_STANDARD_CLASSES;
    InitCommonControlsEx(&icex);

    LoadStringW(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);
    LoadStringW(hInstance, IDC_MFCDEMO, szWindowClass, MAX_LOADSTRING);
    MyRegisterClass(hInstance);

    if (!InitInstance(hInstance, nCmdShow))
    {
        return FALSE;
    }

    HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_MFCDEMO));

    MSG msg;

    while (GetMessage(&msg, nullptr, 0, 0))
    {
        if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }

    return (int)msg.wParam;
}

ATOM MyRegisterClass(HINSTANCE hInstance)
{
    WNDCLASSEXW wcex;

    wcex.cbSize = sizeof(WNDCLASSEX);

    wcex.style = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc = WndProc;
    wcex.cbClsExtra = 0;
    wcex.cbWndExtra = 0;
    wcex.hInstance = hInstance;
    wcex.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_MFCDEMO));
    wcex.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wcex.lpszMenuName = MAKEINTRESOURCEW(IDC_MFCDEMO);
    wcex.lpszClassName = szWindowClass;
    wcex.hIconSm = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

    return RegisterClassExW(&wcex);
}

BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
    hInst = hInstance;

    HWND hWnd = CreateWindowW(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, 0, CW_USEDEFAULT, 0, nullptr, nullptr, hInstance, nullptr);

    if (!hWnd)
    {
        return FALSE;
    }

    g_hWnd = hWnd;
    InitGame();

    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);

    return TRUE;
}

void InitGame()
{
    for (int y = 0; y < BOARD_HEIGHT; y++)
    {
        for (int x = 0; x < BOARD_WIDTH; x++)
        {
            g_nBoard[y][x] = 0;
        }
    }

    g_bGameRunning = FALSE;
    g_nTotalLines = 0;
    for (int i = 0; i < 5; i++)
    {
        g_nLineCounts[i] = 0;
    }
}

void StartGame()
{
    if (g_bGameRunning)
    {
        KillTimer(g_hWnd, TIMER_ID);
    }

    InitGame();
    g_bGameRunning = TRUE;
    GenerateNewPiece();
    SetTimer(g_hWnd, TIMER_ID, g_nFallSpeed, NULL);
    InvalidateRect(g_hWnd, NULL, TRUE);
}

void EndGame()
{
    if (g_bGameRunning)
    {
        KillTimer(g_hWnd, TIMER_ID);
        g_bGameRunning = FALSE;

        WCHAR szMsg[256];
        swprintf_s(szMsg, L"游戏结束！\n\n已消除总行数: %d\n"
            L"消除1行: %d次\n消除2行: %d次\n"
            L"消除3行: %d次\n消除4行: %d次",
            g_nTotalLines, g_nLineCounts[1], g_nLineCounts[2],
            g_nLineCounts[3], g_nLineCounts[4]);

        MessageBox(g_hWnd, szMsg, L"游戏结束", MB_OK | MB_ICONINFORMATION);
        InvalidateRect(g_hWnd, NULL, TRUE);
    }
}

void GenerateNewPiece()
{
    g_nCurrentPieceType = rand() % 7;
    g_nCurrentPieceRotation = 0;
    g_nCurrentPieceX = BOARD_WIDTH / 2 - 2;
    g_nCurrentPieceY = 0;

    if (CheckCollision(g_nCurrentPieceX, g_nCurrentPieceY, g_nCurrentPieceType, g_nCurrentPieceRotation))
    {
        EndGame();
    }
}

BOOL CheckCollision(int x, int y, int type, int rotation)
{
    for (int py = 0; py < 4; py++)
    {
        for (int px = 0; px < 4; px++)
        {
            if (g_Pieces[type][rotation][py][px] != 0)
            {
                int boardX = x + px;
                int boardY = y + py;

                if (boardX < 0 || boardX >= BOARD_WIDTH || boardY >= BOARD_HEIGHT)
                {
                    return TRUE;
                }

                if (boardY >= 0 && g_nBoard[boardY][boardX] != 0)
                {
                    return TRUE;
                }
            }
        }
    }
    return FALSE;
}

void PlacePiece()
{
    for (int py = 0; py < 4; py++)
    {
        for (int px = 0; px < 4; px++)
        {
            if (g_Pieces[g_nCurrentPieceType][g_nCurrentPieceRotation][py][px] != 0)
            {
                int boardX = g_nCurrentPieceX + px;
                int boardY = g_nCurrentPieceY + py;
                if (boardY >= 0 && boardY < BOARD_HEIGHT && boardX >= 0 && boardX < BOARD_WIDTH)
                {
                    g_nBoard[boardY][boardX] = g_Pieces[g_nCurrentPieceType][g_nCurrentPieceRotation][py][px];
                }
            }
        }
    }

    CheckLines();
    GenerateNewPiece();
}

void CheckLines()
{
    int nLinesCleared = 0;

    for (int y = BOARD_HEIGHT - 1; y >= 0; y--)
    {
        BOOL bFull = TRUE;
        for (int x = 0; x < BOARD_WIDTH; x++)
        {
            if (g_nBoard[y][x] == 0)
            {
                bFull = FALSE;
                break;
            }
        }

        if (bFull)
        {
            nLinesCleared++;
            for (int yy = y; yy > 0; yy--)
            {
                for (int x = 0; x < BOARD_WIDTH; x++)
                {
                    g_nBoard[yy][x] = g_nBoard[yy - 1][x];
                }
            }
            for (int x = 0; x < BOARD_WIDTH; x++)
            {
                g_nBoard[0][x] = 0;
            }
            y++;
        }
    }

    if (nLinesCleared > 0)
    {
        g_nTotalLines += nLinesCleared;
        g_nLineCounts[nLinesCleared]++;
    }
}

void DrawBoard(HDC hdc)
{
    RECT rect;
    GetClientRect(g_hWnd, &rect);

    int boardLeft = 50;
    int boardTop = 50;

    HBRUSH hBorderBrush = CreateSolidBrush(RGB(100, 100, 100));
    RECT borderRect;
    borderRect.left = boardLeft - 2;
    borderRect.top = boardTop - 2;
    borderRect.right = boardLeft + BOARD_WIDTH * CELL_SIZE + 2;
    borderRect.bottom = boardTop + BOARD_HEIGHT * CELL_SIZE + 2;
    FillRect(hdc, &borderRect, hBorderBrush);
    DeleteObject(hBorderBrush);

    for (int y = 0; y < BOARD_HEIGHT; y++)
    {
        for (int x = 0; x < BOARD_WIDTH; x++)
        {
            if (g_nBoard[y][x] != 0)
            {
                DrawCell(hdc, boardLeft + x * CELL_SIZE, boardTop + y * CELL_SIZE, g_nBoard[y][x]);
            }
            else
            {
                HBRUSH hBrush = CreateSolidBrush(RGB(30, 30, 30));
                RECT cellRect;
                cellRect.left = boardLeft + x * CELL_SIZE;
                cellRect.top = boardTop + y * CELL_SIZE;
                cellRect.right = cellRect.left + CELL_SIZE;
                cellRect.bottom = cellRect.top + CELL_SIZE;
                FillRect(hdc, &cellRect, hBrush);
                DeleteObject(hBrush);

                HPEN hPen = CreatePen(PS_SOLID, 1, RGB(60, 60, 60));
                HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);
                MoveToEx(hdc, cellRect.left, cellRect.top, NULL);
                LineTo(hdc, cellRect.right, cellRect.top);
                LineTo(hdc, cellRect.right, cellRect.bottom);
                LineTo(hdc, cellRect.left, cellRect.bottom);
                SelectObject(hdc, hOldPen);
                DeleteObject(hPen);
            }
        }
    }

    if (g_bGameRunning)
    {
        DrawPiece(hdc, boardLeft + g_nCurrentPieceX * CELL_SIZE, boardTop + g_nCurrentPieceY * CELL_SIZE,
            g_nCurrentPieceType, g_nCurrentPieceRotation);
    }
}

void DrawPiece(HDC hdc, int x, int y, int type, int rotation)
{
    for (int py = 0; py < 4; py++)
    {
        for (int px = 0; px < 4; px++)
        {
            if (g_Pieces[type][rotation][py][px] != 0)
            {
                DrawCell(hdc, x + px * CELL_SIZE, y + py * CELL_SIZE, g_Pieces[type][rotation][py][px]);
            }
        }
    }
}

void DrawCell(HDC hdc, int x, int y, int colorIndex)
{
    COLORREF color = g_Colors[colorIndex];

    HBRUSH hBrush = CreateSolidBrush(color);
    RECT cellRect;
    cellRect.left = x;
    cellRect.top = y;
    cellRect.right = x + CELL_SIZE;
    cellRect.bottom = y + CELL_SIZE;
    FillRect(hdc, &cellRect, hBrush);
    DeleteObject(hBrush);

    HPEN hPen = CreatePen(PS_SOLID, 2, RGB(255, 255, 255));
    HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);
    MoveToEx(hdc, x + 2, y + 2, NULL);
    LineTo(hdc, x + CELL_SIZE - 2, y + 2);
    LineTo(hdc, x + CELL_SIZE - 2, y + CELL_SIZE - 2);
    LineTo(hdc, x + 2, y + CELL_SIZE - 2);
    LineTo(hdc, x + 2, y + 2);
    SelectObject(hdc, hOldPen);
    DeleteObject(hPen);

    HPEN hDarkPen = CreatePen(PS_SOLID, 2, RGB(100, 100, 100));
    hOldPen = (HPEN)SelectObject(hdc, hDarkPen);
    MoveToEx(hdc, x + CELL_SIZE - 2, y + 2, NULL);
    LineTo(hdc, x + CELL_SIZE - 2, y + CELL_SIZE - 2);
    LineTo(hdc, x + 2, y + CELL_SIZE - 2);
    SelectObject(hdc, hOldPen);
    DeleteObject(hDarkPen);
}

void DrawStats(HDC hdc)
{
    int statsLeft = 50 + BOARD_WIDTH * CELL_SIZE + 80;
    int statsTop = 50;

    SetBkMode(hdc, TRANSPARENT);

    WCHAR szText[256];
    int y = statsTop;

    HFONT hFont = CreateFontW(16, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        DEFAULT_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"MS Shell Dlg");
    HFONT hOldFont = (HFONT)SelectObject(hdc, hFont);

    swprintf_s(szText, L"游戏统计:");
    TextOut(hdc, statsLeft, y, szText, (int)wcslen(szText));
    y += 40;

    HFONT hNormalFont = CreateFontW(14, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        DEFAULT_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"MS Shell Dlg");
    SelectObject(hdc, hNormalFont);

    swprintf_s(szText, L"已消除总行数: %d", g_nTotalLines);
    TextOut(hdc, statsLeft, y, szText, (int)wcslen(szText));
    y += 30;

    swprintf_s(szText, L"消除1行: %d次", g_nLineCounts[1]);
    TextOut(hdc, statsLeft, y, szText, (int)wcslen(szText));
    y += 25;

    swprintf_s(szText, L"消除2行: %d次", g_nLineCounts[2]);
    TextOut(hdc, statsLeft, y, szText, (int)wcslen(szText));
    y += 25;

    swprintf_s(szText, L"消除3行: %d次", g_nLineCounts[3]);
    TextOut(hdc, statsLeft, y, szText, (int)wcslen(szText));
    y += 25;

    swprintf_s(szText, L"消除4行: %d次", g_nLineCounts[4]);
    TextOut(hdc, statsLeft, y, szText, (int)wcslen(szText));
    y += 50;

    if (!g_bGameRunning)
    {
        HFONT hHintFont = CreateFontW(12, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            DEFAULT_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"MS Shell Dlg");
        SelectObject(hdc, hHintFont);
        SetTextColor(hdc, RGB(150, 150, 150));
        swprintf_s(szText, L"点击 目录->开始 开始游戏");
        TextOut(hdc, statsLeft, y, szText, (int)wcslen(szText));
        y += 25;
        swprintf_s(szText, L"操作说明:");
        TextOut(hdc, statsLeft, y, szText, (int)wcslen(szText));
        y += 20;
        swprintf_s(szText, L"  左/右箭头: 左右移动");
        TextOut(hdc, statsLeft, y, szText, (int)wcslen(szText));
        y += 20;
        swprintf_s(szText, L"  下箭头: 加速下落");
        TextOut(hdc, statsLeft, y, szText, (int)wcslen(szText));
        y += 20;
        swprintf_s(szText, L"  上箭头: 旋转方块");
        TextOut(hdc, statsLeft, y, szText, (int)wcslen(szText));
        DeleteObject(hHintFont);
    }

    SelectObject(hdc, hOldFont);
    DeleteObject(hFont);
    DeleteObject(hNormalFont);
}

void GetKeyName(int vkCode, WCHAR* pszName, int cchName)
{
    if (vkCode >= 'A' && vkCode <= 'Z')
    {
        swprintf_s(pszName, cchName, L"%c", (WCHAR)vkCode);
        return;
    }
    if (vkCode >= '0' && vkCode <= '9')
    {
        swprintf_s(pszName, cchName, L"%c", (WCHAR)vkCode);
        return;
    }

    switch (vkCode)
    {
    case VK_LEFT:        wcscpy_s(pszName, cchName, L"左箭头"); break;
    case VK_RIGHT:       wcscpy_s(pszName, cchName, L"右箭头"); break;
    case VK_UP:          wcscpy_s(pszName, cchName, L"上箭头"); break;
    case VK_DOWN:        wcscpy_s(pszName, cchName, L"下箭头"); break;
    case VK_SPACE:       wcscpy_s(pszName, cchName, L"空格"); break;
    case VK_CONTROL:     wcscpy_s(pszName, cchName, L"Ctrl"); break;
    case VK_SHIFT:       wcscpy_s(pszName, cchName, L"Shift"); break;
    case VK_MENU:        wcscpy_s(pszName, cchName, L"Alt"); break;
    case VK_RETURN:      wcscpy_s(pszName, cchName, L"Enter"); break;
    case VK_TAB:         wcscpy_s(pszName, cchName, L"Tab"); break;
    case VK_BACK:        wcscpy_s(pszName, cchName, L"Backspace"); break;
    case VK_DELETE:      wcscpy_s(pszName, cchName, L"Delete"); break;
    case VK_INSERT:      wcscpy_s(pszName, cchName, L"Insert"); break;
    case VK_HOME:        wcscpy_s(pszName, cchName, L"Home"); break;
    case VK_END:         wcscpy_s(pszName, cchName, L"End"); break;
    case VK_PRIOR:       wcscpy_s(pszName, cchName, L"PageUp"); break;
    case VK_NEXT:        wcscpy_s(pszName, cchName, L"PageDown"); break;
    case VK_F1:          wcscpy_s(pszName, cchName, L"F1"); break;
    case VK_F2:          wcscpy_s(pszName, cchName, L"F2"); break;
    case VK_F3:          wcscpy_s(pszName, cchName, L"F3"); break;
    case VK_F4:          wcscpy_s(pszName, cchName, L"F4"); break;
    case VK_F5:          wcscpy_s(pszName, cchName, L"F5"); break;
    case VK_F6:          wcscpy_s(pszName, cchName, L"F6"); break;
    case VK_F7:          wcscpy_s(pszName, cchName, L"F7"); break;
    case VK_F8:          wcscpy_s(pszName, cchName, L"F8"); break;
    case VK_F9:          wcscpy_s(pszName, cchName, L"F9"); break;
    case VK_F10:         wcscpy_s(pszName, cchName, L"F10"); break;
    case VK_F11:         wcscpy_s(pszName, cchName, L"F11"); break;
    case VK_F12:         wcscpy_s(pszName, cchName, L"F12"); break;
    default:
        swprintf_s(pszName, cchName, L"0x%02X", vkCode);
        break;
    }
}

void UpdateKeyDisplay(HWND hDlg, int nControlID, int vkCode)
{
    WCHAR szName[64];
    GetKeyName(vkCode, szName, _countof(szName));
    SetDlgItemText(hDlg, nControlID, szName);
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_COMMAND:
    {
        int wmId = LOWORD(wParam);
        switch (wmId)
        {
        case IDM_GAME_START:
            StartGame();
            break;
        case IDM_GAME_CONFIG:
            DialogBox(hInst, MAKEINTRESOURCE(IDD_CONFIG_DIALOG), hWnd, ConfigDlgProc);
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
    case WM_KEYDOWN:
    {
        if (!g_bGameRunning)
            break;

        if (wParam == g_nKeyLeft)
        {
            if (!CheckCollision(g_nCurrentPieceX - 1, g_nCurrentPieceY, g_nCurrentPieceType, g_nCurrentPieceRotation))
            {
                g_nCurrentPieceX--;
                InvalidateRect(hWnd, NULL, TRUE);
            }
        }
        else if (wParam == g_nKeyRight)
        {
            if (!CheckCollision(g_nCurrentPieceX + 1, g_nCurrentPieceY, g_nCurrentPieceType, g_nCurrentPieceRotation))
            {
                g_nCurrentPieceX++;
                InvalidateRect(hWnd, NULL, TRUE);
            }
        }
        else if (wParam == g_nKeyDown)
        {
            if (!CheckCollision(g_nCurrentPieceX, g_nCurrentPieceY + 1, g_nCurrentPieceType, g_nCurrentPieceRotation))
            {
                g_nCurrentPieceY++;
                InvalidateRect(hWnd, NULL, TRUE);
            }
            else
            {
                PlacePiece();
                InvalidateRect(hWnd, NULL, TRUE);
            }
        }
        else if (wParam == g_nKeyRotate)
        {
            int newRotation = (g_nCurrentPieceRotation + 1) % 4;
            if (!CheckCollision(g_nCurrentPieceX, g_nCurrentPieceY, g_nCurrentPieceType, newRotation))
            {
                g_nCurrentPieceRotation = newRotation;
                InvalidateRect(hWnd, NULL, TRUE);
            }
        }
    }
    break;
    case WM_TIMER:
    {
        if (wParam == TIMER_ID && g_bGameRunning)
        {
            if (!CheckCollision(g_nCurrentPieceX, g_nCurrentPieceY + 1, g_nCurrentPieceType, g_nCurrentPieceRotation))
            {
                g_nCurrentPieceY++;
            }
            else
            {
                PlacePiece();
            }
            InvalidateRect(hWnd, NULL, TRUE);
        }
    }
    break;
    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hWnd, &ps);

        RECT rect;
        GetClientRect(hWnd, &rect);
        HBRUSH hBgBrush = CreateSolidBrush(RGB(20, 20, 20));
        FillRect(hdc, &rect, hBgBrush);
        DeleteObject(hBgBrush);

        DrawBoard(hdc);
        DrawStats(hdc);

        EndPaint(hWnd, &ps);
    }
    break;
    case WM_DESTROY:
        if (g_bGameRunning)
        {
            KillTimer(hWnd, TIMER_ID);
        }
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}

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

INT_PTR CALLBACK ConfigDlgProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    static HWND hSlider;
    static HWND hStatic;
    static int nCapturingKey = 0;
    static HWND hCapturingBtn = NULL;

    switch (message)
    {
    case WM_INITDIALOG:
    {
        hSlider = GetDlgItem(hDlg, IDC_SPEED_SLIDER);
        hStatic = GetDlgItem(hDlg, IDC_SPEED_STATIC);

        SendMessage(hSlider, TBM_SETRANGE, TRUE, MAKELONG(1, 10));

        int currentPos = (1000 - g_nFallSpeed) / 100 + 1;
        if (currentPos < 1) currentPos = 1;
        if (currentPos > 10) currentPos = 10;
        SendMessage(hSlider, TBM_SETPOS, TRUE, currentPos);
        SendMessage(hSlider, TBM_SETTICFREQ, 1, 0);
        SendMessage(hSlider, TBM_SETPAGESIZE, 0, 1);

        WCHAR szText[32];
        swprintf_s(szText, L"%d", currentPos);
        SetWindowText(hStatic, szText);

        g_nTempKeyLeft = g_nKeyLeft;
        g_nTempKeyRight = g_nKeyRight;
        g_nTempKeyDown = g_nKeyDown;
        g_nTempKeyRotate = g_nKeyRotate;

        UpdateKeyDisplay(hDlg, IDC_KEY_LEFT_DISPLAY, g_nTempKeyLeft);
        UpdateKeyDisplay(hDlg, IDC_KEY_RIGHT_DISPLAY, g_nTempKeyRight);
        UpdateKeyDisplay(hDlg, IDC_KEY_DOWN_DISPLAY, g_nTempKeyDown);
        UpdateKeyDisplay(hDlg, IDC_KEY_ROTATE_DISPLAY, g_nTempKeyRotate);

        nCapturingKey = 0;
        hCapturingBtn = NULL;

        return (INT_PTR)TRUE;
    }

    case WM_HSCROLL:
    {
        if ((HWND)lParam == hSlider)
        {
            int pos = SendMessage(hSlider, TBM_GETPOS, 0, 0);

            g_nFallSpeed = 1000 - (pos - 1) * 100;

            WCHAR szText[32];
            swprintf_s(szText, L"%d", pos);
            SetWindowText(hStatic, szText);

            if (g_bGameRunning)
            {
                KillTimer(g_hWnd, TIMER_ID);
                SetTimer(g_hWnd, TIMER_ID, g_nFallSpeed, NULL);
            }
        }
    }
    break;

    case WM_GETDLGCODE:
    {
        if (nCapturingKey != 0)
        {
            return DLGC_WANTALLKEYS;
        }
    }
    break;

    case WM_KEYDOWN:
    {
        if (nCapturingKey != 0)
        {
            int vkCode = (int)wParam;

            if (vkCode == VK_ESCAPE)
            {
                nCapturingKey = 0;
                if (hCapturingBtn)
                {
                    SetWindowText(hCapturingBtn, L"更改");
                }
                hCapturingBtn = NULL;
                return (INT_PTR)TRUE;
            }

            BOOL bConflict = FALSE;
            if (nCapturingKey != 1 && vkCode == g_nTempKeyLeft) bConflict = TRUE;
            if (nCapturingKey != 2 && vkCode == g_nTempKeyRight) bConflict = TRUE;
            if (nCapturingKey != 3 && vkCode == g_nTempKeyDown) bConflict = TRUE;
            if (nCapturingKey != 4 && vkCode == g_nTempKeyRotate) bConflict = TRUE;

            if (bConflict)
            {
                MessageBox(hDlg, L"该按键已被其他操作使用，请选择其他按键。", L"提示", MB_OK | MB_ICONWARNING);
                return (INT_PTR)TRUE;
            }

            switch (nCapturingKey)
            {
            case 1: g_nTempKeyLeft = vkCode; UpdateKeyDisplay(hDlg, IDC_KEY_LEFT_DISPLAY, vkCode); break;
            case 2: g_nTempKeyRight = vkCode; UpdateKeyDisplay(hDlg, IDC_KEY_RIGHT_DISPLAY, vkCode); break;
            case 3: g_nTempKeyDown = vkCode; UpdateKeyDisplay(hDlg, IDC_KEY_DOWN_DISPLAY, vkCode); break;
            case 4: g_nTempKeyRotate = vkCode; UpdateKeyDisplay(hDlg, IDC_KEY_ROTATE_DISPLAY, vkCode); break;
            }

            if (hCapturingBtn)
            {
                SetWindowText(hCapturingBtn, L"更改");
            }
            nCapturingKey = 0;
            hCapturingBtn = NULL;

            return (INT_PTR)TRUE;
        }
    }
    break;

    case WM_COMMAND:
    {
        int wmId = LOWORD(wParam);
        int wmEvent = HIWORD(wParam);

        if (wmEvent == BN_CLICKED)
        {
            switch (wmId)
            {
            case IDC_KEY_LEFT_BTN:
                if (nCapturingKey != 0)
                {
                    if (hCapturingBtn) SetWindowText(hCapturingBtn, L"更改");
                }
                nCapturingKey = 1;
                hCapturingBtn = (HWND)lParam;
                SetWindowText(hCapturingBtn, L"按任意键...");
                SetFocus(hCapturingBtn);
                break;

            case IDC_KEY_RIGHT_BTN:
                if (nCapturingKey != 0)
                {
                    if (hCapturingBtn) SetWindowText(hCapturingBtn, L"更改");
                }
                nCapturingKey = 2;
                hCapturingBtn = (HWND)lParam;
                SetWindowText(hCapturingBtn, L"按任意键...");
                SetFocus(hCapturingBtn);
                break;

            case IDC_KEY_DOWN_BTN:
                if (nCapturingKey != 0)
                {
                    if (hCapturingBtn) SetWindowText(hCapturingBtn, L"更改");
                }
                nCapturingKey = 3;
                hCapturingBtn = (HWND)lParam;
                SetWindowText(hCapturingBtn, L"按任意键...");
                SetFocus(hCapturingBtn);
                break;

            case IDC_KEY_ROTATE_BTN:
                if (nCapturingKey != 0)
                {
                    if (hCapturingBtn) SetWindowText(hCapturingBtn, L"更改");
                }
                nCapturingKey = 4;
                hCapturingBtn = (HWND)lParam;
                SetWindowText(hCapturingBtn, L"按任意键...");
                SetFocus(hCapturingBtn);
                break;

            case IDC_KEY_RESET_BTN:
                g_nTempKeyLeft = g_nDefaultKeyLeft;
                g_nTempKeyRight = g_nDefaultKeyRight;
                g_nTempKeyDown = g_nDefaultKeyDown;
                g_nTempKeyRotate = g_nDefaultKeyRotate;
                UpdateKeyDisplay(hDlg, IDC_KEY_LEFT_DISPLAY, g_nTempKeyLeft);
                UpdateKeyDisplay(hDlg, IDC_KEY_RIGHT_DISPLAY, g_nTempKeyRight);
                UpdateKeyDisplay(hDlg, IDC_KEY_DOWN_DISPLAY, g_nTempKeyDown);
                UpdateKeyDisplay(hDlg, IDC_KEY_ROTATE_DISPLAY, g_nTempKeyRotate);
                break;

            case IDOK:
                g_nKeyLeft = g_nTempKeyLeft;
                g_nKeyRight = g_nTempKeyRight;
                g_nKeyDown = g_nTempKeyDown;
                g_nKeyRotate = g_nTempKeyRotate;
                EndDialog(hDlg, IDOK);
                return (INT_PTR)TRUE;

            case IDCANCEL:
                EndDialog(hDlg, IDCANCEL);
                return (INT_PTR)TRUE;
            }
        }
    }
    break;
    }
    return (INT_PTR)FALSE;
}
