
#pragma once
#include <windows.h>
#include <string>
#include <vector>
#include <functional>

struct CalcButton {
    std::string label;
    std::wstring wlabel;
    RECT rect;
    COLORREF bgColor;
    COLORREF activeColor;
    COLORREF fgColor;
    bool isPressed = false;
};

class IOSCalculatorUI {
public:
    using ButtonCallback = std::function<void(const std::string&)>;

    IOSCalculatorUI(HINSTANCE hInstance, ButtonCallback callback);
    ~IOSCalculatorUI();

    void updateDisplay(const std::string& text);
    int run();

private:
    HINSTANCE hInst;
    HWND hwnd;
    ULONG_PTR gdiplusToken;
    ButtonCallback onButtonClick;
    std::wstring displayText = L"0";
    std::vector<CalcButton> buttons;

    void initButtons();
    void render(HDC hdc);
    static LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
};
