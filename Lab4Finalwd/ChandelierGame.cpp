// ChandelierGame.cpp - Реализация игры "Люстра собирает лампочки"
#include "ChandelierGame.h"
#include <cstdlib>
#include <ctime>
#include <algorithm>

// Глобальный контекст устройства
extern HDC hdc;

// =============== РЕАЛИЗАЦИЯ PlayerChandelier ===============
PlayerChandelier::PlayerChandelier(int InitX, int InitY)
    : Chandelier(InitX, InitY), lives(3), score(0), bulbsCollected(0), speedLevel(0) {
    Index = 10; // Специальный индекс для игрока
}

void PlayerChandelier::CollectBulb() {
    bulbsCollected++;
    score += 10;

    // Улучшение при определенном количестве собранных ламп
    if (bulbsCollected == 3 || bulbsCollected == 7) {
        Upgrade();
    }
}

bool PlayerChandelier::LoseLife() {
    lives--;
    return lives <= 0;
}

void PlayerChandelier::Upgrade() {
    speedLevel++;
    score += 50; // Бонус за улучшение
}

void PlayerChandelier::Show() {
    if (Visible) return;
    Visible = true;

    // Рисуем в зависимости от уровня улучшения
    if (bulbsCollected >= 7) {
        // Золотая люстра - используем стиль RedDoubleChandelier
        HPEN goldPen = CreatePen(PS_SOLID, 3, RGB(255, 215, 0));
        HBRUSH goldBrush = CreateSolidBrush(RGB(255, 235, 100));

        HPEN oldPen = (HPEN)SelectObject(hdc, goldPen);
        HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, goldBrush);

        // Веревка
        MoveToEx(hdc, X + 25, Y - 200, NULL);
        LineTo(hdc, X + 25, Y - 50);

        // Плафон
        Ellipse(hdc, X - 50, Y - 50, X + 100, Y + 10);

        // 5 лампочек (как у QuintupleChandelier)
        HBRUSH brightBrush = CreateSolidBrush(RGB(255, 255, 200));
        SelectObject(hdc, brightBrush);

        Ellipse(hdc, X + 45, Y + 5, X + 65, Y + 25);
        Ellipse(hdc, X - 20, Y + 5, X, Y + 25);
        Ellipse(hdc, X + 12, Y + 5, X + 33, Y + 25);
        Ellipse(hdc, X + 77, Y - 5, X + 97, Y + 15);
        Ellipse(hdc, X - 52, Y - 5, X - 32, Y + 15);

        SelectObject(hdc, oldPen);
        SelectObject(hdc, oldBrush);

        DeleteObject(goldPen);
        DeleteObject(goldBrush);
        DeleteObject(brightBrush);

    }
    else if (bulbsCollected >= 3) {
        // Красная люстра - используем стиль RedChandelier
        HPEN redPen = CreatePen(PS_SOLID, 3, RGB(255, 0, 0));
        HBRUSH redBrush = CreateSolidBrush(RGB(255, 100, 100));

        HPEN oldPen = (HPEN)SelectObject(hdc, redPen);
        HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, redBrush);

        // Веревка
        MoveToEx(hdc, X + 25, Y - 200, NULL);
        LineTo(hdc, X + 25, Y - 50);

        // Плафон
        Ellipse(hdc, X - 50, Y - 50, X + 100, Y + 10);

        // 3 лампочки
        HBRUSH lampBrush = CreateSolidBrush(RGB(255, 255, 200));
        SelectObject(hdc, lampBrush);

        Ellipse(hdc, X - 25, Y + 5, X - 5, Y + 25);
        Ellipse(hdc, X + 15, Y + 5, X + 35, Y + 25);
        Ellipse(hdc, X + 55, Y + 5, X + 75, Y + 25);

        SelectObject(hdc, oldPen);
        SelectObject(hdc, oldBrush);

        DeleteObject(redPen);
        DeleteObject(redBrush);
        DeleteObject(lampBrush);

    }
    else {
        // Обычная люстра - стандартный стиль
        Chandelier::Show();
    }
}

void PlayerChandelier::Hide() {
    if (!Visible) return;
    Visible = false;

    // Просто используем стандартное скрытие
    Chandelier::Hide();
}

// =============== РЕАЛИЗАЦИЯ CollectibleBulb ===============
CollectibleBulb::CollectibleBulb(int InitX, int InitY)
    : Point(InitX, InitY), collected(false), value(10) {
}

void CollectibleBulb::Collect() {
    collected = true;
    Hide();
}

void CollectibleBulb::Show() {
    if (Visible || collected) return;
    Visible = true;

    // Рисуем желтую лампочку
    HPEN bulbPen = CreatePen(PS_SOLID, 2, RGB(255, 255, 0));
    HBRUSH bulbBrush = CreateSolidBrush(RGB(255, 255, 200));

    HPEN oldPen = (HPEN)SelectObject(hdc, bulbPen);
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, bulbBrush);

    // Лампочка как эллипс
    Ellipse(hdc, X - 8, Y - 8, X + 8, Y + 8);

    // Блик
    HBRUSH highlightBrush = CreateSolidBrush(RGB(255, 255, 255));
    SelectObject(hdc, highlightBrush);
    Ellipse(hdc, X - 3, Y - 3, X - 1, Y - 1);

    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);

    DeleteObject(bulbPen);
    DeleteObject(bulbBrush);
    DeleteObject(highlightBrush);
}

void CollectibleBulb::Hide() {
    if (!Visible || collected) return;
    Visible = false;

    // Стираем черным
    HPEN blackPen = CreatePen(PS_SOLID, 2, RGB(0, 0, 0));
    HBRUSH blackBrush = CreateSolidBrush(RGB(0, 0, 0));

    HPEN oldPen = (HPEN)SelectObject(hdc, blackPen);
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, blackBrush);

    Ellipse(hdc, X - 8, Y - 8, X + 8, Y + 8);

    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);

    DeleteObject(blackPen);
    DeleteObject(blackBrush);
}

// =============== РЕАЛИЗАЦИЯ FallingHazard ===============
FallingHazard::FallingHazard(int InitX, int InitY)
    : BrokenChandelier(InitX, InitY), fallSpeed(2 + rand() % 3), active(true) {
}

void FallingHazard::Update() {
    if (!active) return;

    Hide();
    Y += fallSpeed;

    // Если упала за пределы - деактивируем
    if (Y > 600) { // Предполагаемая высота экрана
        active = false;
    }
    else {
        Show();
    }
}

void FallingHazard::Reset() {
    active = true;
    fallSpeed = 2 + rand() % 3;
}

void FallingHazard::Show() {
    if (!active || Visible) return;
    Visible = true;

    // Рисуем сломанную люстру красным цветом
    HPEN hazardPen = CreatePen(PS_SOLID, 2, RGB(255, 50, 50));
    HBRUSH hazardBrush = CreateSolidBrush(RGB(255, 100, 100));

    HPEN oldPen = (HPEN)SelectObject(hdc, hazardPen);
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, hazardBrush);

    // Веревка (оборвана)
    MoveToEx(hdc, X + 25, Y - 100, NULL);
    LineTo(hdc, X + 25, Y - 20);

    // Половина плафона (сломанная)
    Arc(hdc, X - 50, Y - 50, X + 100, Y + 10,
        X + 100, Y - 20, X - 50, Y - 20);

    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);

    DeleteObject(hazardPen);
    DeleteObject(hazardBrush);
}

void FallingHazard::Hide() {
    if (!Visible) return;
    Visible = false;

    // Стандартное скрытие
    BrokenChandelier::Hide();
}

// =============== РЕАЛИЗАЦИЯ GameManager ===============
GameManager::GameManager()
    : gameOver(false), gameWon(false), level(1), maxBulbs(5) {
    srand(static_cast<unsigned>(time(nullptr)));
}

void GameManager::Initialize(int levelNum) {
    level = levelNum;
    gameOver = false;
    gameWon = false;

    // Увеличиваем сложность с каждым уровнем
    maxBulbs = 5 + level * 2;

    // Создаем игрока
    player = std::make_unique<PlayerChandelier>(100, 100);
    player->Show();

    // Генерируем уровень
    GenerateLevel();
}

void GameManager::GenerateLevel() {
    // Очищаем векторы
    bulbs.clear();
    hazards.clear();
    obstacles.clear();

    // Генерируем лампочки
    for (int i = 0; i < maxBulbs; ++i) {
        int x = 200 + rand() % 400;
        int y = 100 + rand() % 300;
        bulbs.push_back(std::make_unique<CollectibleBulb>(x, y));
        bulbs.back()->Show();
    }

    // Генерируем препятствия (больше с каждым уровнем)
    int obstacleCount = 3 + level;
    for (int i = 0; i < obstacleCount; ++i) {
        int x = 50 + rand() % 500;
        int y = 50 + rand() % 400;
        obstacles.push_back(std::make_unique<Stone>(x, y));
        obstacles.back()->Show();
    }

    // Генерируем опасности (больше и быстрее с каждым уровнем)
    int hazardCount = 2 + level;
    for (int i = 0; i < hazardCount; ++i) {
        int x = 50 + rand() % 550;
        int y = -50 - rand() % 100; // Начинают выше экрана
        hazards.push_back(std::make_unique<FallingHazard>(x, y));
    }

    // Устанавливаем выход
    exitPoint = { 550, 400 };
}

void GameManager::Update() {
    if (gameOver) return;

    // Обновляем опасности
    for (auto& hazard : hazards) {
        hazard->Update();

        // Проверяем столкновение с игроком
        if (hazard->IsActive() &&
            abs(hazard->GetX() - player->GetX()) < 50 &&
            abs(hazard->GetY() - player->GetY()) < 50) {
            if (player->LoseLife()) {
                gameOver = true;
            }
        }
    }

    // Проверяем сбор лампочек
    for (auto it = bulbs.begin(); it != bulbs.end(); ) {
        if (!(*it)->IsCollected() &&
            abs((*it)->GetX() - player->GetX()) < 20 &&
            abs((*it)->GetY() - player->GetY()) < 20) {

            (*it)->Collect();
            player->CollectBulb();

            // Удаляем собранную лампочку
            it = bulbs.erase(it);

            // Проверяем, собраны ли все лампочки
            if (bulbs.empty()) {
                // Все лампочки собраны, можно идти к выходу
                gameWon = true;
            }
        }
        else {
            ++it;
        }
    }

    // Проверяем столкновения с препятствиями
    for (const auto& obstacle : obstacles) {
        if (abs(obstacle->GetX() - player->GetX()) < 60 &&
            abs(obstacle->GetY() - player->GetY()) < 40) {
            if (player->LoseLife()) {
                gameOver = true;
            }
            // Отталкиваем игрока
            player->MoveTo(player->GetX() - 20, player->GetY() - 20);
        }
    }

    // Проверяем достижение выхода
    if (gameWon &&
        abs(exitPoint.x - player->GetX()) < 30 &&
        abs(exitPoint.y - player->GetY()) < 30) {
        // Игрок достиг выхода после сбора всех лампочек
        player->AddScore(100 * level); // Бонус за уровень
        NextLevel();
    }
}

void GameManager::ProcessInput(int dx, int dy) {
    if (gameOver) return;

    int newX = player->GetX() + dx * player->GetSpeed();
    int newY = player->GetY() + dy * player->GetSpeed();

    // Проверяем границы экрана (предполагаемый размер 800x600)
    if (newX < 50) newX = 50;
    if (newX > 750) newX = 750;
    if (newY < 50) newY = 50;
    if (newY > 550) newY = 550;

    player->MoveTo(newX, newY);
}

void GameManager::DrawAll(HDC hdc) {
    // Рисуем фон
    HBRUSH bgBrush = CreateSolidBrush(RGB(20, 20, 40));
    RECT screen = { 0, 0, 800, 600 };
    FillRect(hdc, &screen, bgBrush);
    DeleteObject(bgBrush);

    // Рисуем все объекты
    for (const auto& bulb : bulbs) {
        bulb->Show();
    }

    for (const auto& obstacle : obstacles) {
        obstacle->Show();
    }

    for (const auto& hazard : hazards) {
        if (hazard->IsActive()) {
            hazard->Show();
        }
    }

    player->Show();

    // Рисуем выход (если все лампочки собраны)
    if (gameWon) {
        HPEN exitPen = CreatePen(PS_SOLID, 3, RGB(0, 255, 0));
        HBRUSH exitBrush = CreateSolidBrush(RGB(0, 200, 0));

        HPEN oldPen = (HPEN)SelectObject(hdc, exitPen);
        HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, exitBrush);

        Rectangle(hdc, exitPoint.x - 25, exitPoint.y - 25,
            exitPoint.x + 25, exitPoint.y + 25);

        // Буква "В" на выходе
        SetBkMode(hdc, TRANSPARENT);
        SetTextColor(hdc, RGB(255, 255, 255));
        std::string exitText = "EXIT";
        TextOutA(hdc, exitPoint.x - 15, exitPoint.y - 8, exitText.c_str(), exitText.length());

        SelectObject(hdc, oldPen);
        SelectObject(hdc, oldBrush);

        DeleteObject(exitPen);
        DeleteObject(exitBrush);
    }

    // Рисуем HUD
    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, RGB(255, 255, 255));

    // Статистика игрока
    std::string scoreText = "Score: " + std::to_string(player->GetScore());
    TextOutA(hdc, 10, 10, scoreText.c_str(), scoreText.length());

    std::string livesText = "Lives: " + std::to_string(player->GetLives());
    TextOutA(hdc, 10, 30, livesText.c_str(), livesText.length());

    std::string bulbsText = "Bulbs: " + std::to_string(player->GetBulbsCollected()) +
        "/" + std::to_string(maxBulbs);
    TextOutA(hdc, 10, 50, bulbsText.c_str(), bulbsText.length());

    std::string levelText = "Level: " + std::to_string(level);
    TextOutA(hdc, 10, 70, levelText.c_str(), levelText.length());

    // Сообщения о состоянии игры
    if (gameOver) {
        RECT messageRect = { 200, 200, 600, 400 };
        HBRUSH overlayBrush = CreateSolidBrush(RGB(0, 0, 0));
        FillRect(hdc, &messageRect, overlayBrush);
        DeleteObject(overlayBrush);

        SetTextColor(hdc, gameWon ? RGB(0, 255, 0) : RGB(255, 0, 0));

        std::string message;
        if (gameWon) {
            message = "LEVEL COMPLETE!\n\nScore: " + std::to_string(player->GetScore()) +
                "\n\nPress SPACE for next level";
        }
        else {
            message = "GAME OVER!\n\nFinal Score: " + std::to_string(player->GetScore()) +
                "\n\nPress R to restart";
        }

        DrawTextA(hdc, message.c_str(), -1, &messageRect,
            DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    }
}

void GameManager::NextLevel() {
    level++;
    Initialize(level);
}

void GameManager::CheckCollisions() {
    // Уже реализовано в Update()
}

void GameManager::SpawnHazard() {
    // Случайно спауним новые опасности
    if (rand() % 100 < 5) { // 5% шанс каждый кадр
        int x = 50 + rand() % 550;
        int y = -50;
        hazards.push_back(std::make_unique<FallingHazard>(x, y));
    }
}