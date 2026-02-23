#include <windows.h>
#include <cstdlib>
#include <cstdio>

#define ID_EDIT1 101
#define ID_EDIT2 102
#define ID_ADD   201
#define ID_SUB   202
#define ID_MUL   203
#define ID_DIV   204

HWND hEdit1, hEdit2;


LRESULT CALLBACK WndProc(HWND hwnd, UINT Message, WPARAM wParam, LPARAM lParam) {
    switch(Message) {
        case WM_CREATE: {

            CreateWindowW(L"STATIC", L"Please input two numbers", 
                WS_VISIBLE | WS_CHILD, 30, 20, 180, 20, 
                hwnd, NULL, NULL, NULL);

            hEdit1 = CreateWindowW(L"EDIT", L"", 
                WS_VISIBLE | WS_CHILD | WS_BORDER, 50, 50, 150, 20, 
                hwnd, (HMENU)ID_EDIT1, NULL, NULL);

            hEdit2 = CreateWindowW(L"EDIT", L"", 
                WS_VISIBLE | WS_CHILD | WS_BORDER, 50, 80, 150, 20, 
                hwnd, (HMENU)ID_EDIT2, NULL, NULL);

            CreateWindowW(L"BUTTON", L"+", WS_VISIBLE | WS_CHILD, 40, 120, 40, 30, hwnd, (HMENU)ID_ADD, NULL, NULL);
            CreateWindowW(L"BUTTON", L"-", WS_VISIBLE | WS_CHILD, 85, 120, 40, 30, hwnd, (HMENU)ID_SUB, NULL, NULL);
            CreateWindowW(L"BUTTON", L"*", WS_VISIBLE | WS_CHILD, 130, 120, 40, 30, hwnd, (HMENU)ID_MUL, NULL, NULL);
            CreateWindowW(L"BUTTON", L"/", WS_VISIBLE | WS_CHILD, 175, 120, 40, 30, hwnd, (HMENU)ID_DIV, NULL, NULL);
            break;
        }

        case WM_COMMAND: {
            if (LOWORD(wParam) >= ID_ADD && LOWORD(wParam) <= ID_DIV) {
                wchar_t buf1[100], buf2[100];
                GetWindowTextW(hEdit1, buf1, 100);
                GetWindowTextW(hEdit2, buf2, 100);

                double num1 = _wtof(buf1);
                double num2 = _wtof(buf2);
                double result = 0;
                bool error = false;

                switch(LOWORD(wParam)) {
                    case ID_ADD: result = num1 + num2; break;
                    case ID_SUB: result = num1 - num2; break;
                    case ID_MUL: result = num1 * num2; break;
                    case ID_DIV: 
                        if(num2 != 0) result = num1 / num2; 
                        else error = true;
                        break;
                }

                if (error) {
                    MessageBoxW(hwnd, L"Cannot divide by zero!", L"Error", MB_OK | MB_ICONERROR);
                } else {
                    wchar_t resStr[100];
                    swprintf(resStr, 100, L"%g", result);
                    MessageBoxW(hwnd, resStr, L"Result", MB_OK);
                }
            }
            break;
        }

        case WM_DESTROY: {
            PostQuitMessage(0);
            break;
        }

        default:

            return DefWindowProcW(hwnd, Message, wParam, lParam);
    }
    return 0;
}

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    WNDCLASSEXW wc;
    HWND hwnd;
    MSG msg;

    memset(&wc, 0, sizeof(wc));
    wc.cbSize        = sizeof(WNDCLASSEXW);
    wc.lpfnWndProc   = WndProc;
    wc.hInstance     = hInstance;
    wc.hCursor       = LoadCursor(NULL, IDC_ARROW);
    

    wc.hbrBackground = CreateSolidBrush(RGB(255, 0, 128));
    wc.lpszClassName = L"WindowClass";
    wc.hIcon         = LoadIcon(NULL, IDI_APPLICATION);
    wc.hIconSm       = LoadIcon(NULL, IDI_APPLICATION);

    if(!RegisterClassExW(&wc)) {
        MessageBoxW(NULL, L"Window Registration Failed!", L"Error!", MB_ICONEXCLAMATION | MB_OK);
        return 0;
    }

    hwnd = CreateWindowExW(
        0, 
        L"WindowClass", 
        L"My Calculator", 
        WS_VISIBLE | WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX, 
        CW_USEDEFAULT, CW_USEDEFAULT, 250, 200, 
        NULL, NULL, hInstance, NULL);

    if(hwnd == NULL) {
        MessageBoxW(NULL, L"Window Creation Failed!", L"Error!", MB_ICONEXCLAMATION | MB_OK);
        return 0;
    }

    while(GetMessage(&msg, NULL, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return msg.wParam;
}