#ifndef WINDOW_HPP
#define WINDOW_HPP

#define UNICODE
#define _UNICODE
#include <Windows.h>
#include <stdexcept>
#include <ShlObj.h>
#include <Shlwapi.h>

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

class Window {
    public:
        Window();
        Window(const Window&) = delete;
        Window& operator=(const Window&) = delete;
        ~Window();

        bool processMessages();

    private:
        HINSTANCE hInstance;
        HWND hwnd;
};

#endif // WINDOW_HPP