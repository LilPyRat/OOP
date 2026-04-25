// ChandelierGame.h - Заголовочный файл для игры "Люстра собирает лампочки"
#pragma once

#include "Chandelier.h"
#include <vector>
#include <memory>

// =============== КЛАССЫ ДЛЯ ИГРЫ ===============

// Класс игрока (управляемая люстра)
class PlayerChandelier : public Chandelier {
private:
    int lives;
    int score;
    int bulbsCollected;
    int speedLevel; // Уровень скорости (увеличивается при сборе ламп)

public:
    PlayerChandelier(int InitX, int InitY);

    void CollectBulb();
    bool LoseLife();
    void Upgrade();

    int GetLives() const { return lives; }
    int GetScore() const { return score; }
    int GetBulbsCollected() const { return bulbsCollected; }
    int GetSpeed() const { return 5 + speedLevel; } // Базовая скорость + бонус

    void AddScore(int points) { score += points; }

    // Переопределение рисования для игрока
    void Show() override;
    void Hide() override;
};

// Класс лампочки для сбора
class CollectibleBulb : public Point {
private:
    bool collected;
    int value; // Очки за сбор

public:
    CollectibleBulb(int InitX, int InitY);

    void Collect();
    bool IsCollected() const { return collected; }
    int GetValue() const { return value; }

    void Show() override;
    void Hide() override;
};

// Класс опасности (падающая люстра)
class FallingHazard : public BrokenChandelier {
private:
    int fallSpeed;
    bool active;

public:
    FallingHazard(int InitX, int InitY);

    void Update();
    void Reset();
    bool IsActive() const { return active; }

    void Show() override;
    void Hide() override;
};

// Класс менеджера игры
class GameManager {
private:
    std::unique_ptr<PlayerChandelier> player;
    std::vector<std::unique_ptr<CollectibleBulb>> bulbs;
    std::vector<std::unique_ptr<FallingHazard>> hazards;
    std::vector<std::unique_ptr<Stone>> obstacles;

    POINT exitPoint;

    bool gameOver;
    bool gameWon;
    int level;
    int maxBulbs;

public:
    GameManager();

    void Initialize(int levelNum = 1);
    void Update();
    void ProcessInput(int dx, int dy);
    void DrawAll(HDC hdc);

    bool IsGameOver() const { return gameOver; }
    bool IsGameWon() const { return gameWon; }
    int GetScore() const { return player ? player->GetScore() : 0; }
    int GetLevel() const { return level; }

    void NextLevel();

private:
    void GenerateLevel();
    void CheckCollisions();
    void SpawnHazard();
};