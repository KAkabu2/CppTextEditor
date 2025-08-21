#include "window.hpp"

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
        case WM_CLOSE:
            DestroyWindow(hwnd);
            return 0;
    }
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

Window::Window() : hInstance(GetModuleHandle(nullptr)) {
    hwnd = CreateWindowEx(
        0,                              // Optional window styles.
        L"WindowClass",                // Window class
        L"Text Editor",                // Window text
        WS_OVERLAPPEDWINDOW,           // Window style
        CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT,
        nullptr,                        // Parent window
        nullptr,                        // Menu
        hInstance,                     // Instance handle
        nullptr                         // Additional application data
    );

    if (hwnd == nullptr) {
        throw std::runtime_error("Failed to create window");
    }

    RECT rect;
    GetClientRect(hwnd, &rect);

    int width = 500;
    int height = 480;
    
    rect.left = 250;
    rect.top = 250;
    rect.right = rect.left + width;
    rect.bottom = rect.top + height;

    AdjustWindowRect(&rect, GetWindowLong(hwnd, GWL_STYLE), FALSE);
    SetWindowPos(hwnd, nullptr, rect.left, rect.top, rect.right - rect.left, rect.bottom - rect.top, SWP_NOZORDER | SWP_NOACTIVATE);

    ShowWindow(hwnd, SW_SHOW);
}

Window::~Window() {
    DestroyWindow(hwnd);
}

bool Window::processMessages() {
    return true;
}
