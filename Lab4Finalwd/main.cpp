/******************************************************************
* О Б Ъ Е К Т Н О - О Р И Е Н Т И Р О В А Н Н О Е ПРОГРАММИРОВАНИЕ*
*-----------------------------------------------------------------*
* Project Type  : QT Console Application                          *
* Project Name  : PRINCIPES_ООП\                                  *
* File Name     : MAIN.СPP                                        *
* Language      : C++ QT ver. 5.12.2 Qt Creator 4.8.2.            *
* Programmer(s) : Чечиков Ю.Б.                                    *
* Modified By   : Karaketov N.M.                                  *
* Created       : 09/11/25                                        *
* Last Revision : 22/12/25                                        *
* Comment(s)    : ЗАГОТОВКА ДЛЯ РАБОТЫ В КОНСОЛЬНОМ ОКНЕ          *
*                                                                 *
******************************************************************/

// Подключаем заголовочный файл с определениями всех классов (люстры, препятствия и т.д.)
#include "Chandelier.h"

// Глобальная переменная: контекст устройства (Device Context) для рисования в окне
// Доступна всем функциям и классам, которые используют GDI (например, Show/Hide)
HDC hdc;

// Главная функция программы
int main()
{
    // Устанавливаем русскую локаль, чтобы в консоли корректно отображались русские символы
    setlocale(LC_ALL, "Rus");

    // Получаем дескриптор (handle) окна консоли, в котором запущена программа
    HWND consoleWindowHandle = GetConsoleWindow();

    // Проверка: если дескриптор не получен (например, программа запущена не из консоли)
    if (consoleWindowHandle == NULL)
    {
        std::cout << "ОШИБКА: Не удалось получить дескриптор окна консоли!\n";
        return 1;  // Завершаем программу с кодом ошибки 1
    }

    // Получаем контекст устройства (HDC) для этого окна — через него будем рисовать
    hdc = GetWindowDC(consoleWindowHandle);

    // Проверка: если контекст не получен (редко, но возможно при ограничениях ОС)
    if (hdc == NULL)
    {
        std::cout << "ОШИБКА: Не удалось получить контекст устройства (HDC)!\n";
        return 2;  // Завершаем с кодом ошибки 2
    }

    // === Создание игровых объектов ===

    // Начальная позиция для отображаемой люстры
    const int INITIAL_CHANDELIER_X = 300;
    const int INITIAL_CHANDELIER_Y = 300;

    // Основная люстра (обычная, с одной лампочкой)
    Chandelier primaryChandelier(INITIAL_CHANDELIER_X, INITIAL_CHANDELIER_Y);

    // Альтернативные люстры, которые появятся при столкновении с препятствиями
    BrokenChandelier brokenChandelier(INITIAL_CHANDELIER_X, INITIAL_CHANDELIER_Y);     // Сломанная (без лампочки)
    DoubleChandelier doubleBulbChandelier(INITIAL_CHANDELIER_X, INITIAL_CHANDELIER_Y); // С двумя лампочками
    RedChandelier redChandelier(INITIAL_CHANDELIER_X, INITIAL_CHANDELIER_Y);          // Красная с тремя лампочкой
    RedDoubleChandelier redDoubleChandelier(INITIAL_CHANDELIER_X, INITIAL_CHANDELIER_Y); // Красная с двумя люстрами
    QuintupleChandelier quintupleChandelier(INITIAL_CHANDELIER_X, INITIAL_CHANDELIER_Y); // С пятью лампочками
    DoublePlafonChandelier doublePlafonChandelier(INITIAL_CHANDELIER_X, INITIAL_CHANDELIER_Y); //С двумя плафонами и шестью лампочками

    // Препятствия на сцене
    RedPaint redPaintObstacle(550, 450);   // Красная краска
    Shop shopBuilding(600, 250);           // Магазин (домик)
    Stone stoneObstacle(650, 50);          // Камень
    WaterDrop waterDropObstacle(500, 650); //Капелька воды

    // Массив указателей на препятствия — используется для проверки коллизий
    ABC_Figure* obstacleArray[4] = {
        &stoneObstacle,   // [0] — камень
        &shopBuilding,    // [1] — магазин
        &redPaintObstacle, // [2] — красная краска
        &waterDropObstacle // [3] - Капелька воды
    };

    // Массив указателей на альтернативные люстры
    Chandelier* chandelierArray[7] = {
        &primaryChandelier,      // [0] С одной лампочкой
        &doubleBulbChandelier,  // [1] С двумя лампочками
        &brokenChandelier, // [2] Сломанная
        &redChandelier, // [3] Красная люстра с тремя лампочками
        &redDoubleChandelier, // [4] Красная люстра с шестью лампочками
        &quintupleChandelier, // [5] С пятью лампочками
        &doublePlafonChandelier // [6] Красная люстра с шестью треугольными лампочками и двумя прямоугольными плафонами
    };
    int conflict_result_stat[7][4] = { //Матрица перехода
        {2, 1, 3, 0},
        {0, 6, 3, 1},
        {2, 0, 3, 2},
        {2, 4, 4, 1},
        {5, 6, 6, 1},
        {1, 6, 4, 5},
        {2, 6, 4, 5}
    };

    // === Отображение всех объектов на экране ===

    waterDropObstacle.Show(); //Показываем каплю воды
    redPaintObstacle.Show();  // Показываем красную краску
    shopBuilding.Show();      // Показываем магазин
    stoneObstacle.Show();     // Показываем камень

    primaryChandelier.Show(); // Показываем начальную (обычную) люстру

    // === Запуск режима перетаскивания люстры с клавиатуры ===
    // Передаём:
    // - указатель на текущую люстру,
    // - массив препятствий для проверки столкновений,
    // - массив альтернативных люстр для переключения,
    // - шаг перемещения (в пикселях за одно нажатие)
    Drag(&primaryChandelier, obstacleArray, chandelierArray, conflict_result_stat, 10);

    // === Очистка ресурсов ===

    // Освобождаем контекст устройства — важно, чтобы избежать утечек GDI-ресурсов
    ReleaseDC(consoleWindowHandle, hdc);

    // Выводим сообщение о завершении программы
    std::cout << "\nПРОГРАММА ЗАВЕРШЕНА!\n";

    return 0;  // Успешное завершение
}