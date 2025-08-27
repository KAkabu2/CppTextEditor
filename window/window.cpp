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
    MSG msg;
    while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return true;
}

void OpenExplorerAtFile(const std::string& path) {
    ShellExecuteA(nullptr, "open", "explorer.exe", path.c_str(), nullptr, SW_SHOWDEFAULT);
}

void OpenExplorerAndSelectFile(const std::wstring& filePath)
{
    // Initialize COM
    HRESULT hr = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
    if (FAILED(hr))
    {
        // Handle COM initialization error
        return;
    }

    // Create a mutable copy of the file path for PathFindFileName
    std::wstring mutableFilePath = filePath;

    // Extract the folder path and file name
    wchar_t* fileName = PathFindFileNameW(&mutableFilePath[0]);
    std::wstring folderPath = filePath.substr(0, filePath.length() - wcslen(fileName));

    // Convert folder path to PIDL
    LPITEMIDLIST pidlFolder = ILCreateFromPathW(folderPath.c_str());
    if (pidlFolder == NULL)
    {
        // Handle error: failed to create PIDL from folder path
        CoUninitialize();
        return;
    }

    // Convert file path to PIDL
    LPITEMIDLIST pidlFile = ILCreateFromPathW(filePath.c_str());
    if (pidlFile == NULL)
    {
        // Handle error: failed to create PIDL from file path
        ILFree(pidlFolder);
        CoUninitialize();
        return;
    }

    // Create an array of PIDLs for the items to select (in this case, just one file)
    LPCITEMIDLIST pidlItems[1] = { pidlFile };

    // Open Explorer and select the file
    SHOpenFolderAndSelectItems(pidlFolder, 1, pidlItems, 0);

    // Free the allocated PIDLs
    ILFree(pidlFolder);
    ILFree(pidlFile);

    // Uninitialize COM
    CoUninitialize();
}
