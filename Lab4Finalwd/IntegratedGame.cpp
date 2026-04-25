// IntegratedGame.cpp - Интегрированная версия игры
#include <windows.h>
#include "ChandelierGame.h"
#include <memory>
#include <string>

// =============== ГЛОБАЛЬНЫЕ ПЕРЕМЕННЫЕ ===============
const int SCREEN_WIDTH = 800;
const int SCREEN_HEIGHT = 600;
const int GAME_AREA_TOP = 50;  // Место для HUD

std::unique_ptr<GameManager> gameManager;
HDC hdcGlobal = NULL;  // Глобальный контекст устройства

bool keys[256] = { false };
bool gameRunning = true;

// =============== ПРОТОТИПЫ ФУНКЦИЙ ===============
void Initialize();
void Update();
void Render(HDC hdc);
void ProcessInput();
void Cleanup();

// =============== ОКОННЫЙ ПРОЦЕДУРА ===============
LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
    case WM_CREATE:
        Initialize();
        // Устанавливаем таймер для обновления игры (60 FPS)
        SetTimer(hwnd, 1, 16, NULL);
        return 0;

    case WM_TIMER:
        if (gameRunning) {
            ProcessInput();
            Update();
            InvalidateRect(hwnd, NULL, FALSE);
        }
        return 0;

    case WM_KEYDOWN:
        if (wParam == VK_ESCAPE) {
            PostQuitMessage(0);
        }
        else if (wParam == 'R' || wParam == 'r') {
            // Рестарт игры
            gameManager->Initialize(1);
        }
        else if (wParam == VK_SPACE && gameManager->IsGameWon()) {
            // Следующий уровень
            gameManager->NextLevel();
        }

        if (wParam < 256) {
            keys[wParam] = true;
        }
        return 0;

    case WM_KEYUP:
        if (wParam < 256) {
            keys[wParam] = false;
        }
        return 0;

    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);
        hdcGlobal = hdc;  // Устанавливаем глобальный контекст

        Render(hdc);

        EndPaint(hwnd, &ps);
        hdcGlobal = NULL;
        return 0;
    }

    case WM_DESTROY:
        KillTimer(hwnd, 1);
        Cleanup();
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

// =============== ИНИЦИАЛИЗАЦИЯ ===============
void Initialize() {
    gameManager = std::make_unique<GameManager>();
    gameManager->Initialize(1);

    // Инициализируем массив клавиш
    for (int i = 0; i < 256; i++) {
        keys[i] = false;
    }
}

// =============== ОБНОВЛЕНИЕ ИГРЫ ===============
void Update() {
    if (!gameManager || gameManager->IsGameOver()) {
        return;
    }

    gameManager->Update();
}

// =============== ОБРАБОТКА ВВОДА ===============
void ProcessInput() {
    if (!gameManager || gameManager->IsGameOver()) {
        return;
    }

    int dx = 0, dy = 0;

    if (keys[VK_LEFT] || keys['A']) dx = -1;
    if (keys[VK_RIGHT] || keys['D']) dx = 1;
    if (keys[VK_UP] || keys['W']) dy = -1;
    if (keys[VK_DOWN] || keys['S']) dy = 1;

    if (dx != 0 || dy != 0) {
        gameManager->ProcessInput(dx, dy);
    }
}

// =============== РЕНДЕРИНГ ===============
void Render(HDC hdc) {
    if (!gameManager) return;

    // Очищаем экран
    HBRUSH bgBrush = CreateSolidBrush(RGB(15, 15, 35));
    RECT fullScreen = { 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT };
    FillRect(hdc, &fullScreen, bgBrush);
    DeleteObject(bgBrush);

    // Рисуем игровую область
    HBRUSH gameAreaBrush = CreateSolidBrush(RGB(25, 25, 45));
    RECT gameArea = { 0, GAME_AREA_TOP, SCREEN_WIDTH, SCREEN_HEIGHT };
    FillRect(hdc, &gameArea, gameAreaBrush);
    DeleteObject(gameAreaBrush);

    // Рисуем разделительную линию
    HPEN separatorPen = CreatePen(PS_SOLID, 2, RGB(100, 100, 150));
    HPEN oldPen = (HPEN)SelectObject(hdc, separatorPen);
    MoveToEx(hdc, 0, GAME_AREA_TOP, NULL);
    LineTo(hdc, SCREEN_WIDTH, GAME_AREA_TOP);
    SelectObject(hdc, oldPen);
    DeleteObject(separatorPen);

    // Устанавливаем область отсечения для игры
    HRGN gameRegion = CreateRectRgn(0, GAME_AREA_TOP, SCREEN_WIDTH, SCREEN_HEIGHT);
    SelectClipRgn(hdc, gameRegion);
    DeleteObject(gameRegion);

    // Рисуем игровые объекты
    gameManager->DrawAll(hdc);

    // Снимаем область отсечения
    SelectClipRgn(hdc, NULL);

    // Рисуем HUD
    SetBkMode(hdc, TRANSPARENT);

    // Заголовок
    SetTextColor(hdc, RGB(255, 255, 255));
    std::wstring title = L"МАГАЗИН ЛЮСТР - СОБЕРИ ЛАМПОЧКИ!";
    TextOutW(hdc, SCREEN_WIDTH / 2 - 150, 10, title.c_str(), title.length());

    // Инструкции
    SetTextColor(hdc, RGB(200, 200, 200));
    std::wstring instructions = L"Управление: Стрелки/WASD | Рестарт: R | Выход: ESC";
    TextOutW(hdc, 10, SCREEN_HEIGHT - 25, instructions.c_str(), instructions.length());

    // Если игра окончена, рисуем сообщение
    if (gameManager->IsGameOver()) {
        RECT overlayRect = { SCREEN_WIDTH / 2 - 200, SCREEN_HEIGHT / 2 - 100,
                             SCREEN_WIDTH / 2 + 200, SCREEN_HEIGHT / 2 + 100 };

        HBRUSH overlayBrush = CreateSolidBrush(RGB(0, 0, 0));
        FillRect(hdc, &overlayRect, overlayBrush);
        DeleteObject(overlayBrush);

        SetTextColor(hdc, gameManager->IsGameWon() ? RGB(0, 255, 0) : RGB(255, 0, 0));

        std::wstring message;
        if (gameManager->IsGameWon()) {
            message = L"УРОВЕНЬ ПРОЙДЕН!\n\nСчет: " + std::to_wstring(gameManager->GetScore()) +
                L"\nУровень: " + std::to_wstring(gameManager->GetLevel()) +
                L"\n\nПРОБЕЛ - следующий уровень";
        }
        else {
            message = L"ИГРА ОКОНЧЕНА!\n\nИтоговый счет: " + std::to_wstring(gameManager->GetScore()) +
                L"\n\nR - начать заново";
        }

        DrawTextW(hdc, message.c_str(), -1, &overlayRect,
            DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    }
}

// =============== ОЧИСТКА ===============
void Cleanup() {
    gameManager.reset();
}

// =============== ТОЧКА ВХОДА ===============
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
    LPSTR lpCmdLine, int nCmdShow) {
    // Регистрируем класс окна
    const wchar_t CLASS_NAME[] = L"IntegratedChandelierGame";

    WNDCLASS wc = {};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.style = CS_HREDRAW | CS_VREDRAW;

    RegisterClass(&wc);

    // Создаем окно
    HWND hwnd = CreateWindowEx(
        0,
        CLASS_NAME,
        L"Курсовая работа: Люстра собирает лампочки",
        WS_OVERLAPPEDWINDOW & ~WS_MAXIMIZEBOX & ~WS_THICKFRAME,
        CW_USEDEFAULT, CW_USEDEFAULT,
        SCREEN_WIDTH, SCREEN_HEIGHT,
        NULL,
        NULL,
        hInstance,
        NULL
    );

    if (hwnd == NULL) {
        return 0;
    }

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    // Цикл сообщений
    MSG msg = {};
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return 0;
}