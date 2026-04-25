/******************************************************************
* О Б Ъ Е К Т Н О - О Р И Е Н Т И Р О В А Н Н О Е ПРОГРАММИРОВАНИЕ*
*-----------------------------------------------------------------*
* Project Type  : QT Console Application                          *
* Project Name  : PRINCIPES_ООП\                                  *
* File Name     : Chandelier.cpp                                  *
* Language      : C++ QT ver. 5.12.2 Qt Creator 4.8.2.            *
* Programmer(s) : Чечиков Ю.Б.                                    *
* Modified By   : Karaketov N.M.                                  *
* Created       : 09/11/25                                        *
* Last Revision : 22/12/25                                        *
* Comment(s)    : ЗАГОТОВКА ДЛЯ РАБОТЫ В КОНСОЛЬНОМ ОКНЕ          *
*                                                                 *
******************************************************************/
#include "Chandelier.h"
#include <cmath>  // Математические функции для возможных будущих вычислений

// Глобальный контекст устройства для рисования в Windows GDI
extern HDC hdc;
// =============================================
// КЛАСС LOCATION - РЕАЛИЗАЦИЯ
// =============================================

// Конструктор инициализирует координаты объекта
Location::Location(int InitX, int InitY) : X(InitX), Y(InitY) {}

// Возвращает текущую координату X объекта
int Location::GetX() { return X; }

// Возвращает текущую координату Y объекта
int Location::GetY() { return Y; }

// Устанавливает новую координату X объекта
void Location::SetX(int NewX) { X = NewX; }

// Устанавливает новую координату Y объекта
void Location::SetY(int NewY) { Y = NewY; }

// =============================================
// КЛАСС POINT - РЕАЛИЗАЦИЯ
// =============================================

// Конструктор точки с начальными координатами и состоянием невидимости
Point::Point(int InitX, int InitY) : Location(InitX, InitY), Visible(false), Index(-1) {}

// Возвращает текущее состояние видимости точки
bool Point::GetVisible() { return Visible; }

// Устанавливает новое состояние видимости точки
void Point::SetVisible(bool NewVisible) { Visible = NewVisible; }

// Возвращает индекс точки для идентификации
int Point::GetIndex() { return Index; }

// Отображает точку на экране как красный квадрат 2x2 пикселя
void Point::Show()
{
    Visible = true;  // Устанавливаем флаг видимости

    // Рисуем 4 красных пикселя, формирующих квадрат:
    SetPixel(hdc, X, Y, RGB(255, 0, 0));          // Верхний левый
    SetPixel(hdc, X + 1, Y, RGB(255, 0, 0));      // Верхний правый
    SetPixel(hdc, X, Y + 1, RGB(255, 0, 0));      // Нижний левый
    SetPixel(hdc, X + 1, Y + 1, RGB(255, 0, 0));  // Нижний правый
}

// Скрывает точку, закрашивая её черным цветом
void Point::Hide()
{
    Visible = false;  // Сбрасываем флаг видимости

    // Стираем точку черным цветом:
    SetPixel(hdc, X, Y, RGB(0, 0, 0));          // Верхний левый
    SetPixel(hdc, X + 1, Y, RGB(0, 0, 0));      // Верхний правый
    SetPixel(hdc, X, Y + 1, RGB(0, 0, 0));      // Нижний левый
    SetPixel(hdc, X + 1, Y + 1, RGB(0, 0, 0));  // Нижний правый
}

// Перемещает точку в новые координаты с анимацией скрытия/показа
void Point::MoveTo(int NewX, int NewY)
{
    Hide();     // Скрываем объект в старом местоположении
    X = NewX;   // Обновляем координату X
    Y = NewY;   // Обновляем координату Y
    Show();     // Отображаем объект в новом местоположении
}

// Обработка перетаскивания точки с помощью клавиш стрелок
void Point::Drag(int Step)
{
    int FigX, FigY;  // Временные переменные для новых координат

    FigX = GetX();  // Получаем текущую координату X
    FigY = GetY();  // Получаем текущую координату Y

    // Бесконечный цикл перетаскивания до нажатия ESC
    while (1)
    {
        // Проверка нажатия клавиши ESC для выхода из режима перетаскивания
        if (KEY_DOWN(VK_ESCAPE))
            break;

        // Обработка движения влево
        if (KEY_DOWN(VK_LEFT))
        {
            FigX -= Step;        // Уменьшаем X на величину шага
            MoveTo(FigX, FigY);  // Перемещаем объект
            Sleep(1);           // Небольшая задержка для плавности
        }

        // Обработка движения вправо
        if (KEY_DOWN(VK_RIGHT))
        {
            FigX += Step;        // Увеличиваем X на величину шага
            MoveTo(FigX, FigY);  // Перемещаем объект
            Sleep(1);            // Небольшая задержка для плавности
        }

        // Обработка движения вниз
        if (KEY_DOWN(VK_DOWN))
        {
            FigY += Step;        // Увеличиваем Y на величину шага
            MoveTo(FigX, FigY);  // Перемещаем объект
            Sleep(1);            // Небольшая задержка для плавности
        }

        // Обработка движения вверх
        if (KEY_DOWN(VK_UP))
        {
            FigY -= Step;        // Уменьшаем Y на величину шага
            MoveTo(FigX, FigY);  // Перемещаем объект
            Sleep(1);            // Небольшая задержка для плавности
        }
    }
}

// =============================================
// АБСТРАКТНЫЙ КЛАСС ABC_Figure - РЕАЛИЗАЦИЯ
// =============================================

// Конструктор абстрактной фигуры с начальными координатами
ABC_Figure::ABC_Figure(int InitX, int InitY) : Point(InitX, InitY)
{
    Index = -1;  // Инициализация индекса
}

// Отображение базовой серой прямоугольной фигуры (абстрактная реализация)
void ABC_Figure::Show()
{
    // Если фигура уже видима, ничего не делаем
    if (Visible) return;
    Visible = true;

    // Создаем серое перо и кисть для рисования
    HPEN pen = CreatePen(PS_SOLID, 1, RGB(160, 160, 160));
    HBRUSH brush = CreateSolidBrush(RGB(180, 180, 180));

    // Сохраняем старые GDI-объекты и выбираем новые
    HPEN oldPen = (HPEN)SelectObject(hdc, pen);
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, brush);

    // Рисуем прямоугольник 100x30 пикселей
    Rectangle(hdc, X, Y, X + 100, Y + 30);

    // Восстанавливаем старые GDI-объекты
    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);

    // Освобождаем созданные ресурсы
    DeleteObject(pen);
    DeleteObject(brush);
}

// Скрытие базовой серой фигуры
void ABC_Figure::Hide()
{
    // Если фигура уже скрыта, ничего не делаем
    if (!Visible) return;
    Visible = false;

    // Создаем черные перо и кисть для стирания
    HBRUSH blackBrush = CreateSolidBrush(RGB(12, 12, 12));
    HPEN blackPen = CreatePen(PS_SOLID, 1, RGB(12, 12, 12));

    // Сохраняем старые GDI-объекты и выбираем новые
    HPEN oldPen = (HPEN)SelectObject(hdc, blackPen);
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, blackBrush);

    // Стираем прямоугольник черным цветом
    Rectangle(hdc, X, Y, X + 100, Y + 30);

    // Восстанавливаем старые GDI-объекты
    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);

    // Освобождаем созданные ресурсы
    DeleteObject(blackPen);
    DeleteObject(blackBrush);
}

// =============================================
// КЛАСС STONE (КАМЕНЬ) - РЕАЛИЗАЦИЯ
// =============================================

// Конструктор камня с начальными координатами
Stone::Stone(int InitX, int InitY) : ABC_Figure(InitX, InitY)
{
    Index = 0;  // Установка индекса для камня
}

// Отображение камня в виде серого эллипса
void Stone::Show()
{
    // Если камень уже видим, ничего не делаем
    if (Visible) return;
    Visible = true;

    // Сохраняем системные черное перо и белую кисть
    HPEN oldPen = (HPEN)SelectObject(hdc, GetStockObject(BLACK_PEN));
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, GetStockObject(WHITE_BRUSH));

    // Создаем серые перо и кисть для камня
    HPEN greyPen = CreatePen(PS_SOLID, 2, RGB(200, 200, 200));
    HBRUSH greyBrush = CreateSolidBrush(RGB(200, 200, 200));

    // Выбираем созданные GDI-объекты
    SelectObject(hdc, greyPen);
    SelectObject(hdc, greyBrush);

    // Рисуем эллипс размером 100x70 пикселей
    Ellipse(hdc, X, Y, X + 100, Y + 70);

    // Восстанавливаем системные GDI-объекты
    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);

    // Освобождаем созданные ресурсы
    DeleteObject(greyPen);
    DeleteObject(greyBrush);
}

// Скрытие камня
void Stone::Hide()
{
    // Если камень уже скрыт, ничего не делаем
    if (!Visible) return;
    Visible = false;

    // Создаем черные перо и кисть для стирания
    HPEN blackPen = CreatePen(PS_SOLID, 3, RGB(12, 12, 12));
    HBRUSH blackBrush = CreateSolidBrush(RGB(12, 12, 12));

    // Сохраняем и выбираем новые GDI-объекты
    HPEN oldPen = (HPEN)SelectObject(hdc, blackPen);
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, blackBrush);

    // Стираем эллипс черным цветом
    Ellipse(hdc, X, Y, X + 100, Y + 70);

    // Восстанавливаем старые GDI-объекты
    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);

    // Освобождаем созданные ресурсы
    DeleteObject(blackPen);
    DeleteObject(blackBrush);
}

// Получение левой границы камня
int Stone::GetLeft() { return X; }

// Получение правой границы камня (X + 100)
int Stone::GetRight() { return X + 100; }

// Получение верхней границы камня
int Stone::GetTop() { return Y; }

// Получение нижней границы камня (Y + 70)
int Stone::GetBottom() { return Y + 70; }

// =============================================
// КЛАСС REDPAINT (КРАСНАЯ КРАСКА) - РЕАЛИЗАЦИЯ
// =============================================

// Конструктор красной краски с начальными координатами
RedPaint::RedPaint(int InitX, int InitY) : ABC_Figure(InitX, InitY)
{
    Index = 2;  // Установка индекса для красной краски
}

// Отображение красной краски в виде красного квадрата 60x60
void RedPaint::Show()
{
    // Если краска уже видима, ничего не делаем
    if (Visible) return;
    Visible = true;

    // Создаем красные перо и кисть
    HPEN pen = CreatePen(PS_SOLID, 1, RGB(200, 0, 0));
    HBRUSH brush = CreateSolidBrush(RGB(255, 0, 0));

    // Сохраняем и выбираем новые GDI-объекты
    HPEN oldPen = (HPEN)SelectObject(hdc, pen);
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, brush);

    // Рисуем красный квадрат 60x60 пикселей
    Rectangle(hdc, X, Y, X + 60, Y + 60);

    // Восстанавливаем старые GDI-объекты
    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);

    // Освобождаем созданные ресурсы
    DeleteObject(pen);
    DeleteObject(brush);
}

// Скрытие красной краски
void RedPaint::Hide()
{
    // Если краска уже скрыта, ничего не делаем
    if (!Visible) return;
    Visible = false;

    // Создаем черные перо и кисть для стирания
    HPEN pen = CreatePen(PS_SOLID, 1, RGB(12, 12, 12));
    HBRUSH brush = CreateSolidBrush(RGB(12, 12, 12));

    // Сохраняем и выбираем новые GDI-объекты
    HPEN oldPen = (HPEN)SelectObject(hdc, pen);
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, brush);

    // Стираем квадрат черным цветом
    Rectangle(hdc, X, Y, X + 60, Y + 60);

    // Восстанавливаем старые GDI-объекты
    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);

    // Освобождаем созданные ресурсы
    DeleteObject(pen);
    DeleteObject(brush);
}

// =============================================
// КЛАСС SHOP (МАГАЗИН) - РЕАЛИЗАЦИЯ
// =============================================

// Конструктор магазина с начальными координатами
Shop::Shop(int InitX, int InitY) : ABC_Figure(InitX, InitY)
{
    Index = 1;  // Установка индекса для магазина
}

// Отображение магазина с синим корпусом и треугольной крышей
void Shop::Show()
{
    // Если магазин уже видим, ничего не делаем
    if (Visible) return;
    Visible = true;

    // Корпус магазина - синий прямоугольник
    HPEN pen = CreatePen(PS_SOLID, 1, RGB(100, 100, 255));
    HBRUSH brush = CreateSolidBrush(RGB(150, 150, 255));

    // Сохраняем и выбираем новые GDI-объекты
    HPEN oldPen = (HPEN)SelectObject(hdc, pen);
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, brush);

    // Рисуем прямоугольник корпуса 120x90 пикселей
    Rectangle(hdc, X, Y, X + 120, Y + 90);

    // Определяем точки для треугольной крыши
    POINT roof[3] = {
        { X, Y },               // Левая нижняя точка
        { X + 60, Y - 30 },     // Верхняя центральная точка
        { X + 120, Y }          // Правая нижняя точка
    };

    // Рисуем треугольную крышу
    Polygon(hdc, roof, 3);

    // Восстанавливаем старые GDI-объекты
    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);

    // Освобождаем созданные ресурсы
    DeleteObject(pen);
    DeleteObject(brush);
}

// Скрытие магазина
void Shop::Hide()
{
    // Если магазин уже скрыт, ничего не делаем
    if (!Visible) return;
    Visible = false;

    // Создаем черные перо и кисть для стирания
    HPEN pen = CreatePen(PS_SOLID, 1, RGB(12, 12, 12));
    HBRUSH brush = CreateSolidBrush(RGB(12, 12, 12));

    // Сохраняем и выбираем новые GDI-объекты
    HPEN oldPen = (HPEN)SelectObject(hdc, pen);
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, brush);

    // Стираем прямоугольник корпуса
    Rectangle(hdc, X, Y, X + 120, Y + 90);

    // Определяем точки крыши для стирания
    POINT roof[3] = {
        { X, Y },               // Левая нижняя точка
        { X + 60, Y - 30 },     // Верхняя центральная точка
        { X + 120, Y }          // Правая нижняя точка
    };

    // Стираем треугольную крышу
    Polygon(hdc, roof, 3);

    // Восстанавливаем старые GDI-объекты
    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);

    // Освобождаем созданные ресурсы
    DeleteObject(pen);
    DeleteObject(brush);
}
// ===============================================================
// КЛАСС WaterDrop (Капля Воды) - (ДОП ЗАДАНИЕ РЕАЛИЗАЦИЯ ЭКЗАМЕН)
// ===============================================================
//Добавочный коллизионный обьект
WaterDrop::WaterDrop(int InitX, int InitY) : ABC_Figure(InitX, InitY)
{
    Index = 3;
}
void WaterDrop::Show()
{
    if (Visible) return;
    Visible = true;

    int size = 50;
    COLORREF waterColor = RGB(135, 206, 235);   // Основной цвет
    COLORREF highlightColor = RGB(200, 230, 255); // Блик

    // 1. Внутренность капли (заливка кистью)
    HBRUSH waterBrush = CreateSolidBrush(waterColor);
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, waterBrush);

    // Рисуем овал (каплю)
    Ellipse(hdc, X, Y, X + size, Y + size * 1.5);

    // 2. Контур капли
    HPEN waterPen = CreatePen(PS_SOLID, 2, RGB(70, 130, 180)); // Более темный контур
    HPEN oldPen = (HPEN)SelectObject(hdc, waterPen);

    // Перерисовываем контур поверх
    Ellipse(hdc, X, Y, X + size, Y + size * 1.5);

    // 3. Блик (маленький белый овал)
    HBRUSH highlightBrush = CreateSolidBrush(highlightColor);
    SelectObject(hdc, highlightBrush);
    Ellipse(hdc, X + size / 4, Y + size / 4, X + size / 2, Y + size / 2);

    // Возвращаем старые объекты и удаляем созданные
    SelectObject(hdc, oldBrush);
    SelectObject(hdc, oldPen);
    DeleteObject(waterBrush);
    DeleteObject(waterPen);
    DeleteObject(highlightBrush);
}

void WaterDrop::Hide()
{
    if (!Visible) return;
    Visible = false;
    int size = 15;
    // Создаем черные перо и кисть для стирания
    HPEN pen = CreatePen(PS_SOLID, 1, RGB(12, 12, 12));
    HBRUSH brush = CreateSolidBrush(RGB(12, 12, 12));
    // Сохраняем и выбираем новые GDI-объекты
    HPEN oldPen = (HPEN)SelectObject(hdc, pen);
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, brush);
    //Скрываем каплю
    Ellipse(hdc, X, Y, X + size, Y + size * 1.5);

    // Возвращаем старые объекты и удаляем созданные
    SelectObject(hdc, oldBrush);
    SelectObject(hdc, oldPen);
    DeleteObject(pen);
    DeleteObject(brush);
}
// =============================================
// БАЗОВЫЙ КЛАСС CHANDELIER (ЛЮСТРА) - РЕАЛИЗАЦИЯ
// =============================================

// Конструктор базовой люстры
Chandelier::Chandelier(int InitX, int InitY) : ABC_Figure(InitX, InitY)
{
    Index = 0;  // Установка индекса для базовой люстры
}

void Chandelier::DrawLamps()
{
    // Сохраняем системные черное перо и белую кисть
    HPEN oldPen = (HPEN)SelectObject(hdc, GetStockObject(BLACK_PEN));
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, GetStockObject(WHITE_BRUSH));

    //Рисуем желтую лампочку
    HPEN bulbPen = CreatePen(PS_SOLID, 2, RGB(255, 255, 0));
    HBRUSH bulbBrush = CreateSolidBrush(RGB(255, 255, 200));
    SelectObject(hdc, bulbPen);
    SelectObject(hdc, bulbBrush);
    Ellipse(hdc, X + 15, Y + 5, X + 35, Y + 25);

    // Восстанавливаем системные GDI-объекты
    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);

    DeleteObject(bulbPen);
    DeleteObject(bulbBrush);
}

void Chandelier::DrawPlafon()
{
    // Сохраняем системные черное перо и белую кисть
    HPEN oldPen = (HPEN)SelectObject(hdc, GetStockObject(BLACK_PEN));
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, GetStockObject(WHITE_BRUSH));

    HPEN platePen = CreatePen(PS_SOLID, 3, RGB(192, 192, 192));
    HBRUSH plateBrush = CreateSolidBrush(RGB(240, 240, 240));
    SelectObject(hdc, platePen);
    SelectObject(hdc, plateBrush);
    Ellipse(hdc, X - 50, Y - 50, X + 100, Y + 10);

    // Восстанавливаем системные GDI-объекты
    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);

    DeleteObject(platePen);
    DeleteObject(plateBrush);
}

void Chandelier::DrawString()
{
    // Сохраняем системные черное перо и белую кисть
    HPEN oldPen = (HPEN)SelectObject(hdc, GetStockObject(BLACK_PEN));
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, GetStockObject(WHITE_BRUSH));

    // Рисуем коричневую веревку
    HPEN ropePen = CreatePen(PS_SOLID, 3, RGB(139, 69, 19));
    SelectObject(hdc, ropePen);
    MoveToEx(hdc, X + 25, Y - 200, NULL);  // Начало веревки (потолок)
    LineTo(hdc, X + 25, Y - 50);           // Конец веревки (тарелка)

    // Восстанавливаем системные GDI-объекты
    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);

    // Освобождаем созданные ресурсы
    DeleteObject(ropePen);
}
// Отображение стандартной серебристой люстры с одной лампочкой
void Chandelier::Show()
{
    // Если люстра уже видима, ничего не делаем
    if (Visible) return;
    Visible = true;

    DrawLamps();
    DrawPlafon();
    DrawString();
}

// Скрытие стандартной люстры
void Chandelier::Hide()
{
    // Если люстра уже скрыта, ничего не делаем
    if (!Visible) return;
    Visible = false;

    // Создаем черные перо и кисть для стирания
    HPEN blackPen = CreatePen(PS_SOLID, 3, RGB(12, 12, 12));
    HBRUSH blackBrush = CreateSolidBrush(RGB(12, 12, 12));

    // Сохраняем и выбираем новые GDI-объекты
    HPEN oldPen = (HPEN)SelectObject(hdc, blackPen);
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, blackBrush);

    // Стираем все элементы люстры:
    Ellipse(hdc, X - 50, Y - 50, X + 100, Y + 10);  // Тарелку
    Ellipse(hdc, X + 15, Y + 5, X + 35, Y + 25);    // Лампочку
    MoveToEx(hdc, X + 25, Y - 200, NULL);           // Начало веревки
    LineTo(hdc, X + 25, Y - 50);                    // Веревку

    // Восстанавливаем старые GDI-объекты
    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);

    // Освобождаем созданные ресурсы
    DeleteObject(blackPen);
    DeleteObject(blackBrush);
}


// Получение левой границы люстры (X - 50)
int Chandelier::GetLeft() { return X - 50; }

// Получение правой границы люстры (X + 105)
int Chandelier::GetRight() { return X + 105; }

// Получение верхней границы люстры (Y - 200)
int Chandelier::GetTop() { return Y - 200; }

// Получение нижней границы люстры (Y + 25)
int Chandelier::GetBottom() { return Y + 25; }

// =============================================
// КЛАСС DOUBLECHANDELIER (ДВОЙНАЯ ЛЮСТРА) - РЕАЛИЗАЦИЯ
// =============================================

// Конструктор двойной люстры
DoubleChandelier::DoubleChandelier(int InitX, int InitY) : Chandelier(InitX, InitY)
{
    Index = 1;  // Установка индекса для двойной люстры
}
void DoubleChandelier::DrawLamps()
{
    // Сохраняем системные черное перо и белую кисть
    HPEN oldPen = (HPEN)SelectObject(hdc, GetStockObject(BLACK_PEN));
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, GetStockObject(WHITE_BRUSH));


    // 3. Рисуем две желтые лампочки
    HPEN bulbPen = CreatePen(PS_SOLID, 2, RGB(255, 255, 0));
    HBRUSH bulbBrush = CreateSolidBrush(RGB(255, 255, 200));
    SelectObject(hdc, bulbPen);
    SelectObject(hdc, bulbBrush);
    // Правая лампочка
    Ellipse(hdc, X + 45, Y + 5, X + 65, Y + 25);
    // Левая лампочка
    Ellipse(hdc, X - 20, Y + 5, X, Y + 25);

    // Восстанавливаем системные GDI-объекты
    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);

    DeleteObject(bulbPen);
    DeleteObject(bulbBrush);
}

void DoubleChandelier::DrawPlafon()
{
    // Сохраняем системные черное перо и белую кисть
    HPEN oldPen = (HPEN)SelectObject(hdc, GetStockObject(BLACK_PEN));
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, GetStockObject(WHITE_BRUSH));

    HPEN platePen = CreatePen(PS_SOLID, 3, RGB(192, 192, 192));
    HBRUSH plateBrush = CreateSolidBrush(RGB(240, 240, 240));
    SelectObject(hdc, platePen);
    SelectObject(hdc, plateBrush);
    Ellipse(hdc, X - 50, Y - 50, X + 100, Y + 10);

    // Восстанавливаем системные GDI-объекты
    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);

    DeleteObject(platePen);
    DeleteObject(plateBrush);
}

void DoubleChandelier::DrawString()
{
    // Сохраняем системные черное перо и белую кисть
    HPEN oldPen = (HPEN)SelectObject(hdc, GetStockObject(BLACK_PEN));
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, GetStockObject(WHITE_BRUSH));

    // Рисуем коричневую веревку
    HPEN ropePen = CreatePen(PS_SOLID, 3, RGB(139, 69, 19));
    SelectObject(hdc, ropePen);
    MoveToEx(hdc, X + 25, Y - 200, NULL);  // Начало веревки (потолок)
    LineTo(hdc, X + 25, Y - 50);           // Конец веревки (тарелка)

    // Восстанавливаем системные GDI-объекты
    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);

    // Освобождаем созданные ресурсы
    DeleteObject(ropePen);
}
// Отображение стандартной серебристой люстры с одной лампочкой
void DoubleChandelier::Show()
{
    // Если люстра уже видима, ничего не делаем
    if (Visible) return;
    Visible = true;

    DrawLamps();
    DrawPlafon();
    DrawString();
}

// Скрытие двойной люстры
void DoubleChandelier::Hide()
{
    // Если люстра уже скрыта, ничего не делаем
    if (!Visible) return;
    Visible = false;

    // Создаем черные перо и кисть для стирания
    HPEN blackPen = CreatePen(PS_SOLID, 3, RGB(12, 12, 12));
    HBRUSH blackBrush = CreateSolidBrush(RGB(12, 12, 12));

    // Сохраняем и выбираем новые GDI-объекты
    HPEN oldPen = (HPEN)SelectObject(hdc, blackPen);
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, blackBrush);

    // Стираем все элементы люстры:
    Ellipse(hdc, X - 50, Y - 50, X + 100, Y + 10);  // Тарелку
    Ellipse(hdc, X + 45, Y + 5, X + 65, Y + 25);    // Правую лампочку
    Ellipse(hdc, X - 20, Y + 5, X, Y + 25);         // Левую лампочку
    MoveToEx(hdc, X + 25, Y - 200, NULL);           // Начало веревки
    LineTo(hdc, X + 25, Y - 50);                    // Веревку

    // Восстанавливаем старые GDI-объекты
    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);

    // Освобождаем созданные ресурсы
    DeleteObject(blackPen);
    DeleteObject(blackBrush);
}

// =============================================
// КЛАСС BROKENCHANDELIER (СЛОМАННАЯ ЛЮСТРА) - РЕАЛИЗАЦИЯ
// =============================================

// Конструктор сломанной люстры
BrokenChandelier::BrokenChandelier(int InitX, int InitY) : Chandelier(InitX, InitY)
{
    Index = 2;  // Установка индекса для сломанной люстры
}
void BrokenChandelier::DrawLamps()
{
    return;
}

void BrokenChandelier::DrawPlafon()
{
    // Сохраняем системные черное перо и белую кисть
    HPEN oldPen = (HPEN)SelectObject(hdc, GetStockObject(BLACK_PEN));
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, GetStockObject(WHITE_BRUSH));

    HPEN platePen = CreatePen(PS_SOLID, 3, RGB(192, 192, 192));
    HBRUSH plateBrush = CreateSolidBrush(RGB(240, 240, 240));
    SelectObject(hdc, platePen);
    SelectObject(hdc, plateBrush);
    Ellipse(hdc, X - 50, Y - 50, X + 100, Y + 10);

    // Восстанавливаем системные GDI-объекты
    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);

    DeleteObject(platePen);
    DeleteObject(plateBrush);
}

void BrokenChandelier::DrawString()
{
    // Сохраняем системные черное перо и белую кисть
    HPEN oldPen = (HPEN)SelectObject(hdc, GetStockObject(BLACK_PEN));
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, GetStockObject(WHITE_BRUSH));

    // Рисуем коричневую веревку
    HPEN ropePen = CreatePen(PS_SOLID, 3, RGB(139, 69, 19));
    SelectObject(hdc, ropePen);
    MoveToEx(hdc, X + 25, Y - 200, NULL);  // Начало веревки (потолок)
    LineTo(hdc, X + 25, Y - 50);           // Конец веревки (тарелка)

    // Восстанавливаем системные GDI-объекты
    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);

    // Освобождаем созданные ресурсы
    DeleteObject(ropePen);
}
// Отображение стандартной серебристой люстры с одной лампочкой
void BrokenChandelier::Show()
{
    // Если люстра уже видима, ничего не делаем
    if (Visible) return;
    Visible = true;

    DrawLamps();
    DrawPlafon();
    DrawString();
}


// Скрытие сломанной люстры
void BrokenChandelier::Hide()
{
    // Если люстра уже скрыта, ничего не делаем
    if (!Visible) return;
    Visible = false;

    // Создаем черные перо и кисть для стирания
    HPEN blackPen = CreatePen(PS_SOLID, 3, RGB(12, 12, 12));
    HBRUSH blackBrush = CreateSolidBrush(RGB(12, 12, 12));

    // Сохраняем и выбираем новые GDI-объекты
    HPEN oldPen = (HPEN)SelectObject(hdc, blackPen);
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, blackBrush);

    // Стираем элементы сломанной люстры:
    Ellipse(hdc, X - 50, Y - 50, X + 100, Y + 10);  // Тарелку
    MoveToEx(hdc, X + 25, Y - 200, NULL);           // Начало веревки
    LineTo(hdc, X + 25, Y - 50);                    // Веревку

    // Восстанавливаем старые GDI-объекты
    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);

    // Освобождаем созданные ресурсы
    DeleteObject(blackPen);
    DeleteObject(blackBrush);
}

// =============================================
// КЛАСС REDCHANDELIER (КРАСНАЯ ЛЮСТРА) - РЕАЛИЗАЦИЯ
// =============================================

// Конструктор красной люстры
RedChandelier::RedChandelier(int InitX, int InitY) : Chandelier(InitX, InitY)
{
    Index = 3;  // Установка индекса для красной люстры
}

void RedChandelier::DrawLamps()
{
    // Сохраняем системные черное перо и белую кисть
    HPEN oldPen = (HPEN)SelectObject(hdc, GetStockObject(BLACK_PEN));
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, GetStockObject(WHITE_BRUSH));

    // Рисуем три красные лампочки
    HPEN bulbPen = CreatePen(PS_SOLID, 2, RGB(255, 0, 0));
    HBRUSH bulbBrush = CreateSolidBrush(RGB(255, 100, 100));
    SelectObject(hdc, bulbPen);
    SelectObject(hdc, bulbBrush);
    // Левая лампочка
    Ellipse(hdc, X - 25, Y + 5, X - 5, Y + 25);
    // Центральная лампочка
    Ellipse(hdc, X + 15, Y + 5, X + 35, Y + 25);
    // Правая лампочка
    Ellipse(hdc, X + 55, Y + 5, X + 75, Y + 25);

    // Восстанавливаем системные GDI-объекты
    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);

    DeleteObject(bulbPen);
    DeleteObject(bulbBrush);
}

void RedChandelier::DrawPlafon()
{
    // Сохраняем системные черное перо и белую кисть
    HPEN oldPen = (HPEN)SelectObject(hdc, GetStockObject(BLACK_PEN));
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, GetStockObject(WHITE_BRUSH));

    // Рисуем красную тарелку
    HPEN platePen = CreatePen(PS_SOLID, 3, RGB(255, 0, 0));
    HBRUSH plateBrush = CreateSolidBrush(RGB(255, 100, 100));
    SelectObject(hdc, platePen);
    SelectObject(hdc, plateBrush);
    Ellipse(hdc, X - 50, Y - 50, X + 100, Y + 10);

    // Восстанавливаем системные GDI-объекты
    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);

    DeleteObject(platePen);
    DeleteObject(plateBrush);
}

void RedChandelier::DrawString()
{
    // Сохраняем системные черное перо и белую кисть
    HPEN oldPen = (HPEN)SelectObject(hdc, GetStockObject(BLACK_PEN));
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, GetStockObject(WHITE_BRUSH));

    // Рисуем коричневую веревку
    HPEN ropePen = CreatePen(PS_SOLID, 3, RGB(139, 69, 19));
    SelectObject(hdc, ropePen);
    MoveToEx(hdc, X + 25, Y - 200, NULL);  // Начало веревки (потолок)
    LineTo(hdc, X + 25, Y - 50);           // Конец веревки (тарелка)

    // Восстанавливаем системные GDI-объекты
    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);

    // Освобождаем созданные ресурсы
    DeleteObject(ropePen);
}
// Отображение стандартной серебристой люстры с одной лампочкой
void RedChandelier::Show()
{
    // Если люстра уже видима, ничего не делаем
    if (Visible) return;
    Visible = true;

    DrawLamps();
    DrawPlafon();
    DrawString();
}
// Отображение красной люстры с тремя красными лампочками

// Скрытие красной люстры
void RedChandelier::Hide()
{
    // Если люстра уже скрыта, ничего не делаем
    if (!Visible) return;
    Visible = false;

    // Создаем черные перо и кисть для стирания
    HPEN blackPen = CreatePen(PS_SOLID, 3, RGB(12, 12, 12));
    HBRUSH blackBrush = CreateSolidBrush(RGB(12, 12, 12));

    // Сохраняем и выбираем новые GDI-объекты
    HPEN oldPen = (HPEN)SelectObject(hdc, blackPen);
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, blackBrush);

    // Стираем элементы красной люстры:
    Ellipse(hdc, X - 50, Y - 50, X + 100, Y + 10);  // Тарелку
    Ellipse(hdc, X - 25, Y + 5, X - 5, Y + 25);     // Левую лампочку
    Ellipse(hdc, X + 15, Y + 5, X + 35, Y + 25);    // Центральную лампочку
    Ellipse(hdc, X + 55, Y + 5, X + 75, Y + 25);    // Правую лампочку
    MoveToEx(hdc, X + 25, Y - 200, NULL);           // Начало веревки
    LineTo(hdc, X + 25, Y - 50);                    // Веревку

    // Восстанавливаем старые GDI-объекты
    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);

    // Освобождаем созданные ресурсы
    DeleteObject(blackPen);
    DeleteObject(blackBrush);
}

// =============================================
// КЛАСС REDDOUBLECHANDELIER (КРАСНАЯ ДВОЙНАЯ ЛЮСТРА) - РЕАЛИЗАЦИЯ
// =============================================

// Конструктор красной двойной люстры
RedDoubleChandelier::RedDoubleChandelier(int InitX, int InitY) : RedChandelier(InitX, InitY)
{
    Index = 4;  // Установка индекса для красной двойной люстры
}
void RedDoubleChandelier::DrawLamps()
{
    // Сохраняем системные черное перо и белую кисть
    HPEN oldPen = (HPEN)SelectObject(hdc, GetStockObject(BLACK_PEN));
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, GetStockObject(WHITE_BRUSH));

    // Рисуем шесть красных лампочек
    HPEN bulbPen = CreatePen(PS_SOLID, 2, RGB(255, 0, 0));
    HBRUSH bulbBrush = CreateSolidBrush(RGB(255, 100, 100));
    SelectObject(hdc, bulbPen);
    SelectObject(hdc, bulbBrush);
    // Левая группа лампочек
    Ellipse(hdc, X - 50, Y, X - 30, Y + 20);
    Ellipse(hdc, X - 25, Y + 5, X - 5, Y + 25);
    Ellipse(hdc, X, Y, X + 20, Y + 20);
    // Правая группа лампочек
    Ellipse(hdc, X + 55, Y + 5, X + 75, Y + 25);
    Ellipse(hdc, X + 80, Y, X + 100, Y + 20);
    Ellipse(hdc, X + 30, Y, X + 50, Y + 20);

    // Восстанавливаем системные GDI-объекты
    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);

    DeleteObject(bulbPen);
    DeleteObject(bulbBrush);
}

void RedDoubleChandelier::DrawPlafon()
{
    // Сохраняем системные черное перо и белую кисть
    HPEN oldPen = (HPEN)SelectObject(hdc, GetStockObject(BLACK_PEN));
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, GetStockObject(WHITE_BRUSH));

    // Рисуем разделенную красную тарелку (три эллипса)
    HPEN platePen = CreatePen(PS_SOLID, 3, RGB(255, 0, 0));
    HBRUSH plateBrush = CreateSolidBrush(RGB(255, 100, 100));
    SelectObject(hdc, platePen);
    SelectObject(hdc, plateBrush);
    // Полная тарелка
    Ellipse(hdc, X - 50, Y - 50, X + 100, Y + 10);
    // Левая половина
    Ellipse(hdc, X - 50, Y - 50, X + 25, Y + 10);
    // Правая половина
    Ellipse(hdc, X + 25, Y - 50, X + 100, Y + 10);

    // Восстанавливаем системные GDI-объекты
    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);

    DeleteObject(platePen);
    DeleteObject(plateBrush);
}

void RedDoubleChandelier::DrawString()
{
    // Сохраняем системные черное перо и белую кисть
    HPEN oldPen = (HPEN)SelectObject(hdc, GetStockObject(BLACK_PEN));
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, GetStockObject(WHITE_BRUSH));

    // Рисуем коричневую веревку
    HPEN ropePen = CreatePen(PS_SOLID, 3, RGB(139, 69, 19));
    SelectObject(hdc, ropePen);
    MoveToEx(hdc, X + 25, Y - 200, NULL);  // Начало веревки (потолок)
    LineTo(hdc, X + 25, Y - 50);           // Конец веревки (тарелка)

    // Восстанавливаем системные GDI-объекты
    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);

    // Освобождаем созданные ресурсы
    DeleteObject(ropePen);
}
// Отображение стандартной серебристой люстры с одной лампочкой
void RedDoubleChandelier::Show()
{
    // Если люстра уже видима, ничего не делаем
    if (Visible) return;
    Visible = true;

    DrawLamps();
    DrawPlafon();
    DrawString();
}

// Скрытие красной двойной люстры
void RedDoubleChandelier::Hide()
{
    // Если люстра уже скрыта, ничего не делаем
    if (!Visible) return;
    Visible = false;

    // Создаем черные перо и кисть для стирания
    HPEN blackPen = CreatePen(PS_SOLID, 3, RGB(12, 12, 12));
    HBRUSH blackBrush = CreateSolidBrush(RGB(12, 12, 12));

    // Сохраняем и выбираем новые GDI-объекты
    HPEN oldPen = (HPEN)SelectObject(hdc, blackPen);
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, blackBrush);

    // Стираем элементы красной двойной люстры:
    // Тарелки
    Ellipse(hdc, X - 50, Y - 50, X + 100, Y + 10);
    Ellipse(hdc, X - 50, Y - 50, X + 25, Y + 10);
    Ellipse(hdc, X + 25, Y - 50, X + 100, Y + 10);
    // Лампочки
    Ellipse(hdc, X - 50, Y, X - 30, Y + 20);
    Ellipse(hdc, X - 25, Y + 5, X - 5, Y + 25);
    Ellipse(hdc, X, Y, X + 20, Y + 20);
    Ellipse(hdc, X + 55, Y + 5, X + 75, Y + 25);
    Ellipse(hdc, X + 80, Y, X + 100, Y + 20);
    Ellipse(hdc, X + 30, Y, X + 50, Y + 20);
    // Веревка
    MoveToEx(hdc, X + 25, Y - 200, NULL);
    LineTo(hdc, X + 25, Y - 30);

    // Восстанавливаем старые GDI-объекты
    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);

    // Освобождаем созданные ресурсы
    DeleteObject(blackPen);
    DeleteObject(blackBrush);
}


// Конструктор пятирожковой люстры
QuintupleChandelier::QuintupleChandelier(int InitX, int InitY) : Chandelier(InitX, InitY)
{
    Index = 5;  // Установка индекса для пятирожковой люстры
}
void QuintupleChandelier::DrawLamps()
{
    // Сохраняем системные черное перо и белую кисть
    HPEN oldPen = (HPEN)SelectObject(hdc, GetStockObject(BLACK_PEN));
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, GetStockObject(WHITE_BRUSH));

    // Рисуем пять желтых лампочек
    HPEN bulbPen = CreatePen(PS_SOLID, 2, RGB(255, 255, 0));
    HBRUSH bulbBrush = CreateSolidBrush(RGB(255, 255, 200));
    SelectObject(hdc, bulbPen);
    SelectObject(hdc, bulbBrush);
    // Центральные лампочки
    Ellipse(hdc, X + 45, Y + 5, X + 65, Y + 25);
    Ellipse(hdc, X - 20, Y + 5, X, Y + 25);
    Ellipse(hdc, X + 12, Y + 5, X + 33, Y + 25);
    // Верхние лампочки
    Ellipse(hdc, X + 77, Y - 5, X + 97, Y + 15);
    Ellipse(hdc, X - 52, Y - 5, X - 32, Y + 15);

    // Восстанавливаем системные GDI-объекты
    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);

    DeleteObject(bulbPen);
    DeleteObject(bulbBrush);
}

void QuintupleChandelier::DrawPlafon()
{
    // Сохраняем системные черное перо и белую кисть
    HPEN oldPen = (HPEN)SelectObject(hdc, GetStockObject(BLACK_PEN));
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, GetStockObject(WHITE_BRUSH));

    //Рисуем серебристую тарелку
    HPEN platePen = CreatePen(PS_SOLID, 3, RGB(192, 192, 192));
    HBRUSH plateBrush = CreateSolidBrush(RGB(240, 240, 240));
    SelectObject(hdc, platePen);
    SelectObject(hdc, plateBrush);
    Ellipse(hdc, X - 50, Y - 50, X + 100, Y + 10);

    // Восстанавливаем системные GDI-объекты
    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);

    DeleteObject(platePen);
    DeleteObject(plateBrush);
}


void QuintupleChandelier::DrawString()
{
    // Сохраняем системные черное перо и белую кисть
    HPEN oldPen = (HPEN)SelectObject(hdc, GetStockObject(BLACK_PEN));
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, GetStockObject(WHITE_BRUSH));

    // Рисуем коричневую веревку
    HPEN ropePen = CreatePen(PS_SOLID, 3, RGB(139, 69, 19));
    SelectObject(hdc, ropePen);
    MoveToEx(hdc, X + 25, Y - 200, NULL);  // Начало веревки (потолок)
    LineTo(hdc, X + 25, Y - 50);           // Конец веревки (тарелка)

    // Восстанавливаем системные GDI-объекты
    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);

    // Освобождаем созданные ресурсы
    DeleteObject(ropePen);
}
// Отображение красной люстры
void QuintupleChandelier::Show()
{
    // Если люстра уже видима, ничего не делаем
    if (Visible) return;
    Visible = true;

    DrawLamps();
    DrawPlafon();
    DrawString();
}

// Отображение пятирожковой люстры с пятью желтыми лампочками

// Скрытие пятирожковой люстры
void QuintupleChandelier::Hide()
{
    // Если люстра уже скрыта, ничего не делаем
    if (!Visible) return;
    Visible = false;

    // Создаем черные перо и кисть для стирания
    HPEN blackPen = CreatePen(PS_SOLID, 3, RGB(12, 12, 12));
    HBRUSH blackBrush = CreateSolidBrush(RGB(12, 12, 12));

    // Сохраняем и выбираем новые GDI-объекты
    HPEN oldPen = (HPEN)SelectObject(hdc, blackPen);
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, blackBrush);

    // Стираем элементы пятирожковой люстры:
    // Тарелку
    Ellipse(hdc, X - 50, Y - 50, X + 100, Y + 10);
    // Пять лампочек
    Ellipse(hdc, X + 45, Y + 5, X + 65, Y + 25);
    Ellipse(hdc, X - 20, Y + 5, X, Y + 25);
    Ellipse(hdc, X + 12, Y + 5, X + 33, Y + 25);
    Ellipse(hdc, X + 77, Y - 5, X + 97, Y + 15);
    Ellipse(hdc, X - 52, Y - 5, X - 32, Y + 15);
    // Веревку
    MoveToEx(hdc, X + 25, Y - 200, NULL);
    LineTo(hdc, X + 25, Y - 50);

    // Восстанавливаем старые GDI-объекты
    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);

    // Освобождаем созданные ресурсы
    DeleteObject(blackPen);
    DeleteObject(blackBrush);
}
// =================================================================================================================
// КЛАСС DoublePlafonChandelier (ШЕСТИРОЖКОВАЯ ЛЮСТРА С ДВУМЯ ПЛАФОНАМИ) - (ДОП ЗАДАНИЕ РЕАЛИЗАЦИЯ ЭКЗАМЕН)
// =================================================================================================================
DoublePlafonChandelier::DoublePlafonChandelier(int InitX, int InitY) : Chandelier(InitX, InitY)
{
    Index = 6;  // Установка индекса для шестирожковой люстры
}
void DoublePlafonChandelier::DrawLamps()
{
    // Сохраняем системные черное перо и белую кисть
    HPEN oldPen = (HPEN)SelectObject(hdc, GetStockObject(BLACK_PEN));
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, GetStockObject(WHITE_BRUSH));

    // Создаём жёлтые перо и кисть для лампочек
    HPEN bulbPen = CreatePen(PS_SOLID, 2, RGB(255, 255, 0));
    HBRUSH bulbBrush = CreateSolidBrush(RGB(255, 255, 200));
    SelectObject(hdc, bulbPen);
    SelectObject(hdc, bulbBrush);

    // Функция для рисования треугольной "лампочки"
    auto DrawTriangleLamp = [&](int x1, int y1, int x2, int y2, int x3, int y3) {
        POINT pts[] = { {x1, y1}, {x2, y2}, {x3, y3} };
        Polygon(hdc, pts, 3);
        };

    // Левая группа лампочек
    DrawTriangleLamp(X - 50, Y + 20, X - 40, Y, X - 30, Y + 20);   // вверх остриём
    DrawTriangleLamp(X - 25, Y + 25, X - 15, Y + 5, X - 5, Y + 25);
    DrawTriangleLamp(X, Y + 20, X + 10, Y, X + 20, Y + 20);

    // Правая группа лампочек
    DrawTriangleLamp(X + 55, Y + 25, X + 65, Y + 5, X + 75, Y + 25);
    DrawTriangleLamp(X + 80, Y + 20, X + 90, Y, X + 100, Y + 20);
    DrawTriangleLamp(X + 30, Y + 20, X + 40, Y, X + 50, Y + 20);

    // Восстанавливаем системные GDI-объекты
    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);

    DeleteObject(bulbPen);
    DeleteObject(bulbBrush);
}

void DoublePlafonChandelier::DrawPlafon()
{
    // Сохраняем системные черное перо и белую кисть
    HPEN oldPen = (HPEN)SelectObject(hdc, GetStockObject(BLACK_PEN));
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, GetStockObject(WHITE_BRUSH));

    HPEN platePen = CreatePen(PS_SOLID, 3, RGB(255, 0, 0));
    HBRUSH plateBrush = CreateSolidBrush(RGB(255, 100, 100));
    SelectObject(hdc, platePen);
    SelectObject(hdc, plateBrush);

    // Рисуем прямоугольные плафоны
    // Левый плафон
    Rectangle(hdc, X - 50, Y - 50, X + 25, Y + 10);
    // Правый плафон
    Rectangle(hdc, X + 25, Y - 50, X + 100, Y + 10);

    // Восстанавливаем системные GDI-объекты
    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);

    DeleteObject(platePen);
    DeleteObject(plateBrush);
}

//void DoublePlafonChandelier::DrawString()
//{
//    // Сохраняем системные черное перо и белую кисть
//    HPEN oldPen = (HPEN)SelectObject(hdc, GetStockObject(BLACK_PEN));
//    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, GetStockObject(WHITE_BRUSH));
//
//    // Рисуем коричневую веревку
//    HPEN ropePen = CreatePen(PS_SOLID, 3, RGB(139, 69, 19));
//    SelectObject(hdc, ropePen);
//    MoveToEx(hdc, X + 25, Y - 200, NULL);  // Начало веревки (потолок)
//    LineTo(hdc, X + 25, Y - 55);           // Конец — до треугольников над плафонами
//
//    // Восстанавливаем системные GDI-объекты
//    SelectObject(hdc, oldPen);
//    SelectObject(hdc, oldBrush);
//
//    DeleteObject(ropePen);
//}

void DoublePlafonChandelier::DrawDecore()
{
    // Сохраняем системные черное перо и белую кисть
    HPEN oldPen = (HPEN)SelectObject(hdc, GetStockObject(BLACK_PEN));
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, GetStockObject(WHITE_BRUSH));

    // Рисуем треугольники НАД плафонами (например, как подвески)
    HPEN triPen = CreatePen(PS_SOLID, 2, RGB(100, 100, 100));
    HBRUSH triBrush = CreateSolidBrush(RGB(200, 200, 200));
    SelectObject(hdc, triPen);
    SelectObject(hdc, triBrush);

    // Треугольник над левым плафоном (центрирован)
    POINT leftTri[] = {
        {X - 12, Y - 55},   // вершина вверху
        {X - 25, Y - 50},   // левый нижний угол
        {X,     Y - 50}     // правый нижний угол
    };
    Polygon(hdc, leftTri, 3);

    // Треугольник над правым плафоном
    POINT rightTri[] = {
        {X + 62, Y - 55},
        {X + 50, Y - 50},
        {X + 75, Y - 50}
    };
    Polygon(hdc, rightTri, 3);

    // Восстанавливаем системные GDI-объекты
    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);

    DeleteObject(triPen);
    DeleteObject(triBrush);
}


void DoublePlafonChandelier::Hide()
{
    if (!Visible) return;
    Visible = false;

    HPEN blackPen = CreatePen(PS_SOLID, 3, RGB(12, 12, 12));
    HBRUSH blackBrush = CreateSolidBrush(RGB(12, 12, 12));

    HPEN oldPen = (HPEN)SelectObject(hdc, blackPen);
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, blackBrush);

    // Стираем прямоугольные плафоны
    Rectangle(hdc, X - 50, Y - 50, X + 25, Y + 10);
    Rectangle(hdc, X + 25, Y - 50, X + 100, Y + 10);

    // Стираем треугольники над плафонами (закрашиваем тем же цветом фона)
    // Левый треугольник — покрываем прямоугольником чуть больше
    Rectangle(hdc, X - 26, Y - 56, X + 1, Y - 49);
    // Правый треугольник
    Rectangle(hdc, X + 49, Y - 56, X + 76, Y - 49);

    // Стираем треугольные лампочки (прямоугольниками, покрывающими их)
    Rectangle(hdc, X - 51, Y - 1, X - 29, Y + 21);
    Rectangle(hdc, X - 26, Y + 4, X - 4, Y + 26);
    Rectangle(hdc, X - 1, Y - 1, X + 21, Y + 21);

    Rectangle(hdc, X + 54, Y + 4, X + 76, Y + 26);
    Rectangle(hdc, X + 79, Y - 1, X + 101, Y + 21);
    Rectangle(hdc, X + 29, Y - 1, X + 51, Y + 21);

    // Стираем верёвку
    MoveToEx(hdc, X + 25, Y - 200, NULL);
    LineTo(hdc, X + 25, Y - 55);

    // Восстанавливаем
    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);

    DeleteObject(blackPen);
    DeleteObject(blackBrush);
}
void DoublePlafonChandelier::Show()
{
    // Если люстра уже видима, ничего не делаем
    if (Visible) return;
    Visible = true;

    DrawLamps();
    DrawPlafon();
    DrawString();
    DrawDecore();
}

// =============================================
// ФУНКЦИИ ДЛЯ РАБОТЫ С КОЛЛИЗИЯМИ И ПЕРЕМЕЩЕНИЕМ
// =============================================

// Проверка столкновения между люстрой и другой фигурой
bool Collision(Chandelier& ch, ABC_Figure& st)
{
    // Проверка всех четырех условий отсутствия пересечения
    if (ch.GetRight() < st.GetLeft())   return false;  // Люстра левее фигуры
    if (ch.GetLeft() > st.GetRight())  return false;  // Люстра правее фигуры
    if (ch.GetBottom() < st.GetTop())    return false;  // Люстра выше фигуры
    if (ch.GetTop() > st.GetBottom()) return false;  // Люстра ниже фигуры

    // Если ни одно из условий не выполнилось - есть столкновение
    return true;
}

// Функция перетаскивания люстры с обработкой коллизий
void Drag(Chandelier* currChandelier, ABC_Figure* conflictObjects[],
    Chandelier** arrChandeliers, int conflict_result_stat[7][4], int Step)
{
    // Сохраняем начальные координаты люстры
    int oldX = currChandelier->GetX(), oldY = currChandelier->GetY();
    int FigX = oldX, FigY = oldY;  // Текущие координаты для перемещения

    // Основной цикл перетаскивания
    while (1)
    {
        // Проверка выхода из режима перетаскивания
        if (KEY_DOWN(VK_ESCAPE))
            break;

        // Обработка движения влево
        if (KEY_DOWN(VK_LEFT))
            FigX -= Step;

        // Обработка движения вправо
        if (KEY_DOWN(VK_RIGHT))
            FigX += Step;

        // Обработка движения вверх
        if (KEY_DOWN(VK_UP))
            FigY -= Step;

        // Обработка движения вниз
        if (KEY_DOWN(VK_DOWN))
            FigY += Step;

        // Перемещаем текущую люстру в новые координаты
        currChandelier->MoveTo(FigX, FigY);

        // Обновляем отображение конфликтных объектов
        for (int i = 0; i < 4; i++)
        {
            conflictObjects[i]->Hide();  // Скрываем
            conflictObjects[i]->Show();  // Показываем (перерисовываем)
        }

        // Проверяем коллизии с каждым конфликтным объектом
        for (int i = 0; i < 4; i++)
        {
            // Если обнаружено столкновение
            if (Collision(*currChandelier, *conflictObjects[i]))
            {
                // Перемещаем люстру в позицию (300, 300)
                currChandelier->MoveTo(300, 300);
                currChandelier->Hide();  // Скрываем старую люстру

                // Получаем координаты для новой люстры
                FigX = currChandelier->GetX();
                FigY = currChandelier->GetY();

                // Получаем новую люстру из статистики коллизий
                currChandelier = arrChandeliers[conflict_result_stat[currChandelier->GetIndex()][i]];

                // Устанавливаем координаты новой люстры
                currChandelier->SetX(FigX);
                currChandelier->SetY(FigY);

                // Отображаем новую люстру
                currChandelier->Show();
            }
        }

        // Небольшая задержка для плавности анимации
        Sleep(1);
    }
}