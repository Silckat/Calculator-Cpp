#define NOMINMAX
#include "interface.h"
#include <gdiplus.h>
#include <algorithm>
#include <gdiplus.h>

#pragma comment(lib, "gdiplus.lib")
#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")

using namespace Gdiplus;

static std::wstring toWide(const std::string& str) {
    if (str.empty()) return L"";
    int size = MultiByteToWideChar(CP_UTF8, 0, str.c_str(), -1, nullptr, 0);
    std::wstring wstr(size - 1, 0);
    MultiByteToWideChar(CP_UTF8, 0, str.c_str(), -1, &wstr[0], size);
    return wstr;
}

IOSCalculatorUI::IOSCalculatorUI(HINSTANCE hInstance, ButtonCallback callback)
    : hInst(hInstance), onButtonClick(callback) {

    GdiplusStartupInput gdiplusStartupInput;
    GdiplusStartup(&gdiplusToken, &gdiplusStartupInput, nullptr);

    initButtons();

    WNDCLASSW wc = {};
    wc.lpfnWndProc = IOSCalculatorUI::WindowProc;
    wc.hInstance = hInst;
    wc.lpszClassName = L"IOSCalcClass";
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = CreateSolidBrush(RGB(0, 0, 0));
    RegisterClassW(&wc);

    // Центрируем окно на экране с учётом рамок Windows
    int clientW = 315, clientH = 555;
    RECT wr = { 0, 0, clientW, clientH };
    AdjustWindowRect(&wr, WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX, FALSE);

    int winW = wr.right - wr.left;
    int winH = wr.bottom - wr.top;
    int posX = (GetSystemMetrics(SM_CXSCREEN) - winW) / 2;
    int posY = std::max(20, (GetSystemMetrics(SM_CYSCREEN) - winH) / 2 - 20);

    hwnd = CreateWindowExW(
        0, L"IOSCalcClass", L"iOS Calculator (C++)",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
        posX, posY, winW, winH,
        nullptr, nullptr, hInst, this
    );

    ShowWindow(hwnd, SW_SHOW);
    UpdateWindow(hwnd);
}

IOSCalculatorUI::~IOSCalculatorUI() {
    GdiplusShutdown(gdiplusToken);
}

void IOSCalculatorUI::initButtons() {
    struct BtnDef { std::string text; int r, c, span, type; };
    std::vector<BtnDef> layout = {
        {"AC", 0, 0, 1, 1}, {"±", 0, 1, 1, 1}, {"%", 0, 2, 1, 1}, {"÷", 0, 3, 1, 2},
        {"√x", 1, 0, 1, 1}, {"x²", 1, 1, 1, 1}, {"xʸ", 1, 2, 1, 2}, {"×", 1, 3, 1, 2},
        {"7",  2, 0, 1, 0}, {"8",  2, 1, 1, 0}, {"9",  2, 2, 1, 0}, {"-",  2, 3, 1, 2},
        {"4",  3, 0, 1, 0}, {"5",  3, 1, 1, 0}, {"6",  3, 2, 1, 0}, {"+",  3, 3, 1, 2},
        {"1",  4, 0, 1, 0}, {"2",  4, 1, 1, 0}, {"3",  4, 2, 1, 0}, {"=",  4, 3, 1, 2},
        {"0",  5, 0, 2, 0}, {".",  5, 2, 1, 0}, {"⌫",  5, 3, 1, 1}
    };

    int startX = 18, startY = 125;
    int size = 62, gap = 10;

    for (const auto& b : layout) {
        CalcButton cb;
        cb.label = b.text;
        cb.wlabel = toWide(b.text);
        int x = startX + b.c * (size + gap);
        int y = startY + b.r * (size + gap);
        int w = (b.span == 2) ? (size * 2 + gap) : size;
        cb.rect = { x, y, x + w, y + size };

        if (b.type == 0) { // Цифры
            cb.bgColor = RGB(51, 51, 51);
            cb.activeColor = RGB(115, 115, 115);
            cb.fgColor = RGB(255, 255, 255);
        } else if (b.type == 1) { // Функции
            cb.bgColor = RGB(165, 165, 165);
            cb.activeColor = RGB(217, 217, 217);
            cb.fgColor = RGB(0, 0, 0);
        } else { // Операторы
            cb.bgColor = RGB(255, 159, 10);
            cb.activeColor = RGB(251, 199, 141);
            cb.fgColor = RGB(255, 255, 255);
        }
        buttons.push_back(cb);
    }
}

void IOSCalculatorUI::updateDisplay(const std::string& text) {
    displayText = toWide(text);
    InvalidateRect(hwnd, nullptr, FALSE);
}

void IOSCalculatorUI::render(HDC hdc) {
    RECT clientRect;
    GetClientRect(hwnd, &clientRect);

    // Двойная буферизация, чтобы окно не мерцало при кликах
    HDC memDC = CreateCompatibleDC(hdc);
    HBITMAP memBitmap = CreateCompatibleBitmap(hdc, clientRect.right, clientRect.bottom);
    SelectObject(memDC, memBitmap);

    Graphics g(memDC);
    g.SetSmoothingMode(SmoothingModeAntiAlias);
    g.SetTextRenderingHint(TextRenderingHintAntiAlias);

    // Чёрный фон
    SolidBrush bgBrush(Color(255, 0, 0, 0));
    g.FillRectangle(&bgBrush, 0, 0, clientRect.right, clientRect.bottom);

    // Отрисовка дисплея
    float fontSize = 44.0f;
    if (displayText.length() > 12) fontSize = 24.0f;
    else if (displayText.length() > 8) fontSize = 34.0f;

    FontFamily fontFamily(L"Segoe UI");
    Font dispFont(&fontFamily, fontSize, FontStyleRegular, UnitPixel);
    SolidBrush whiteBrush(Color(255, 255, 255, 255));
    StringFormat dispFormat;
    dispFormat.SetAlignment(StringAlignmentFar);
    dispFormat.SetLineAlignment(StringAlignmentFar);

    RectF dispRect(18.0f, 15.0f, 278.0f, 95.0f);
    g.DrawString(displayText.c_str(), -1, &dispFont, dispRect, &dispFormat, &whiteBrush);

    // Отрисовка круглых кнопок и пилюли "0"
    Font btnFont(&fontFamily, 21.0f, FontStyleBold, UnitPixel);
    StringFormat btnFormat;
    btnFormat.SetAlignment(StringAlignmentCenter);
    btnFormat.SetLineAlignment(StringAlignmentCenter);

    for (const auto& b : buttons) {
        COLORREF c = b.isPressed ? b.activeColor : b.bgColor;
        SolidBrush btnBrush(Color(255, GetRValue(c), GetGValue(c), GetBValue(c)));
        SolidBrush txtBrush(Color(255, GetRValue(b.fgColor), GetGValue(b.fgColor), GetBValue(b.fgColor)));

        float x = (float)b.rect.left;
        float y = (float)b.rect.top;
        float w = (float)(b.rect.right - b.rect.left);
        float h = (float)(b.rect.bottom - b.rect.top);

        if (w == h) {
            g.FillEllipse(&btnBrush, x, y, w, h);
        } else {
            // Пилюля для кнопки 0
            GraphicsPath path;
            path.AddArc(x, y, h, h, 90, 180);
            path.AddArc(x + w - h, y, h, h, 270, 180);
            path.CloseFigure();
            g.FillPath(&btnBrush, &path);
        }

        RectF textRect(x, y, w, h);
        g.DrawString(b.wlabel.c_str(), -1, &btnFont, textRect, &btnFormat, &txtBrush);
    }

    BitBlt(hdc, 0, 0, clientRect.right, clientRect.bottom, memDC, 0, 0, SRCCOPY);
    DeleteObject(memBitmap);
    DeleteDC(memDC);
}

LRESULT CALLBACK IOSCalculatorUI::WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    IOSCalculatorUI* pThis = nullptr;
    if (uMsg == WM_NCCREATE) {
        CREATESTRUCT* pCreate = reinterpret_cast<CREATESTRUCT*>(lParam);
        pThis = reinterpret_cast<IOSCalculatorUI*>(pCreate->lpCreateParams);
        SetWindowLongPtr(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(pThis));
    } else {
        pThis = reinterpret_cast<IOSCalculatorUI*>(GetWindowLongPtr(hwnd, GWLP_USERDATA));
    }

    if (pThis) {
        switch (uMsg) {
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            pThis->render(hdc);
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_LBUTTONDOWN: {
            POINT pt = { LOWORD(lParam), HIWORD(lParam) };
            for (auto& b : pThis->buttons) {
                if (PtInRect(&b.rect, pt)) {
                    b.isPressed = true;
                    InvalidateRect(hwnd, nullptr, FALSE);
                    break;
                }
            }
            return 0;
        }
        case WM_LBUTTONUP: {
            POINT pt = { LOWORD(lParam), HIWORD(lParam) };
            for (auto& b : pThis->buttons) {
                if (b.isPressed) {
                    b.isPressed = false;
                    InvalidateRect(hwnd, nullptr, FALSE);
                    if (PtInRect(&b.rect, pt) && pThis->onButtonClick) {
                        pThis->onButtonClick(b.label);
                    }
                }
            }
            return 0;
        }
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
        }
    }
    return DefWindowProcW(hwnd, uMsg, wParam, lParam);
}

int IOSCalculatorUI::run() {
    MSG msg = {};
    while (GetMessage(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return (int)msg.wParam;
}
