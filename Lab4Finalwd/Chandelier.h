/******************************************************************
* О Б Ъ Е К Т Н О - О Р И Е Н Т И Р О В А Н Н О Е ПРОГРАММИРОВАНИЕ*
*-----------------------------------------------------------------*
* Project Type  : QT Console Application                          *
* Project Name  : PRINCIPES_ООП\                                  *
* File Name     : Chandelier.h                                    *
* Language      : C++ QT ver. 5.12.2 Qt Creator 4.8.2.            *
* Programmer(s) : Чечиков Ю.Б.                                    *
* Modified By   : Karaketov N.M.                                  *
* Created       : 09/11/25                                        *
* Last Revision : 22/12/25                                        *
* Comment(s)    : ЗАГОТОВКА ДЛЯ РАБОТЫ В КОНСОЛЬНОМ ОКНЕ          *
*                                                                 *
******************************************************************/
#pragma once

// Защита от множественного включения - предотвращает повторную компиляцию файла

#include "Windows.h"
// Основной заголовочный файл Windows API для доступа к функциям ОС Windows

#include <iostream>
// Стандартная библиотека ввода-вывода C++

#define KEY_DOWN(vk_code) (((GetAsyncKeyState)(vk_code) & 0x8000) ? 1 : 0)
// Макрос для определения состояния клавиши:
// - Проверяет, нажата ли клавиша в данный момент
// - GetAsyncKeyState возвращает состояние клавиши
// - 0x8000 - битовая маска для определения, что клавиша нажата
// - Возвращает 1 если клавиша нажата, 0 если нет

// =============================================
// ИНТЕРФЕЙСЫ
// =============================================


// Интерфейс для объектов с управляемой видимостью
class IVisibility
{
public:
    // Показать объект
    virtual void Show() = 0;
    // Скрыть объект
    virtual void Hide() = 0;
};

// =============================================
// БАЗОВЫЙ КЛАСС ДЛЯ РАСПОЛОЖЕНИЯ
// =============================================

// Класс, представляющий координаты объекта на плоскости
class Location
{
protected:
    int X;  // Координата X (горизонтальная ось)
    int Y;  // Координата Y (вертикальная ось)

public:
    // Конструктор с начальными координатами
    Location(int InitX, int InitY);

    // Виртуальный деструктор для корректного удаления объектов-наследников
    virtual ~Location() {};

    // Получить координату X
    int GetX();

    // Получить координату Y
    int GetY();

    // Установить новую координату X
    void SetX(int NewX);

    // Установить новую координату Y
    void SetY(int NewY);
};

// =============================================
// КЛАСС ТОЧКИ
// =============================================

// Базовый класс точки с координатами, видимостью и возможностью перемещения
class Point : public Location, public IVisibility
{
protected:
    bool Visible;  // Флаг видимости точки (true - видима, false - скрыта)
    int Index;     // Индекс точки для идентификации

public:
    // Конструктор точки с начальными координатами
    Point(int InitX, int InitY);

    // Деструктор
    ~Point() {}

    // Получить состояние видимости
    bool GetVisible();

    // Установить новое состояние видимости
    void SetVisible(bool NewVisible);

    // Показать точку (реализация интерфейса IVisibility)
    void Show() override;

    // Скрыть точку (реализация интерфейса IVisibility)
    void Hide() override;

    // Переместить точку в указанные координаты
    void MoveTo(int NewX, int NewY);

    // Перетаскивание точки с помощью клавиш (реализация интерфейса IMovement)
    void Drag(int Step);

    // Получить индекс точки
    int GetIndex();
};

// =============================================
// ИНТЕРФЕЙС ГРАНИЦ ОБЪЕКТА
// =============================================

// Интерфейс для объектов
class IBorder
{
public:
    // Получить левую границу объекта
    virtual int GetLeft() = 0;

    // Получить правую границу объекта
    virtual int GetRight() = 0;

    // Получить верхнюю границу объекта
    virtual int GetTop() = 0;

    // Получить нижнюю границу объекта
    virtual int GetBottom() = 0;
};

// =============================================
// АБСТРАКТНЫЙ КЛАСС ФИГУРЫ
// =============================================

// Абстрактный базовый класс для графических фигур с границами
class ABC_Figure : public Point, public IBorder
{

public:
    // Конструктор фигуры
    ABC_Figure(int InitX, int InitY);

    // Деструктор
    ~ABC_Figure() {};

    // Показать фигуру (абстрактный метод)
    void Show() override;

    // Скрыть фигуру (абстрактный метод)
    void Hide() override;

    // Абстрактные методы интерфейса IBorder (должны быть реализованы в наследниках)
    virtual int GetLeft() = 0;
    virtual int GetRight() = 0;
    virtual int GetTop() = 0;
    virtual int GetBottom() = 0;
};

// =============================================
// КЛАСС КАМНЯ (ПРЕПЯТСТВИЯ)
// =============================================

// Класс, представляющий камень-препятствие на сцене
class Stone : public ABC_Figure
{

public:
    // Конструктор камня
    Stone(int InitX, int InitY);

    // Деструктор
    ~Stone() {};

    // Показать камень
    void Show() override;

    // Скрыть камень
    void Hide() override;


    // Реализация методов интерфейса IBorder
    int GetLeft() override;
    int GetRight() override;
    int GetTop() override;
    int GetBottom() override;
};

// =============================================
// КЛАСС ЛЮСТРЫ И ЕЕ НАСЛЕДНИКИ
// =============================================

// Интерфейс для люстр
class IChandelier
{
public:
    virtual void DrawLamps() = 0; //Абстрактно нарисовать лампочки
    virtual void DrawPlafon() = 0;//Абстрактно нарисовать плафон
    virtual void DrawString() = 0; //Абстрактно нарисовать веревку
    virtual void DrawDecore() = 0; //Абстрактно нарисовать декор

};

// Базовый класс люстры
class Chandelier : public ABC_Figure, public IChandelier
{
public:
    // Конструктор люстры
    Chandelier(int InitX, int InitY);

    // Деструктор
    ~Chandelier() {};

    // Показать люстру
    void Show() override;

    // Скрыть люстру
    void Hide() override;


    void DrawLamps() override; //Нарисовать лампочки
    void DrawPlafon() override; //Нарисовать плафон
    void DrawString() override; //Нарисовать вервку
    void DrawDecore() { return; }

    // Реализация методов интерфейса IBorder
    int GetLeft() override;
    int GetRight() override;
    int GetTop() override;
    int GetBottom() override;
};

// Двойная люстра
class DoubleChandelier : public Chandelier
{
public:
    // Конструктор двойной люстры
    DoubleChandelier(int InitX, int InitY);

    // Деструктор
    ~DoubleChandelier() {};

    // Показать двойную люстру
    void Show() override;

    // Скрыть двойную люстру
    void Hide() override;

    void DrawLamps() override; //Нарисовать лампочки
    void DrawPlafon() override; //Нарисовать плафон
    void DrawString() override; //Нарисовать веревку
    void DrawDecore() { return; }
};

// Сломанная люстра
class BrokenChandelier : public Chandelier
{
public:
    // Конструктор сломанной люстры
    BrokenChandelier(int InitX, int InitY);

    // Деструктор
    ~BrokenChandelier() {};

    // Показать сломанную люстру
    void Show() override;

    // Скрыть сломанную люстру
    void Hide() override;

    void DrawLamps() override; //Нарисовать лампочки
    void DrawPlafon() override; //Нарисовать плафон
    void DrawString() override; //Нарисовать веревку
    void DrawDecore()  { return; }
};

// Пятилампочная люстра
class QuintupleChandelier : public Chandelier
{
public:
    // Конструктор пятирожковой люстры
    QuintupleChandelier(int InitX, int InitY);

    // Деструктор
    ~QuintupleChandelier() {};

    // Показать пятилампочную люстру
    void Show() override;

    // Скрыть пятилампочную люстру
    void Hide() override;

    void DrawLamps() override; //Нарисовать лампочки
    void DrawPlafon() override; //Нарисовать плафон
    void DrawString() override; //Нарисовать веревку
    void DrawDecore() { return; }
};

// Красная люстра
class RedChandelier : public Chandelier
{
public:
    // Конструктор красной люстры
    RedChandelier(int InitX, int InitY);

    // Деструктор
    ~RedChandelier() {};

    // Показать красную люстру
    void Show() override;

    // Скрыть красную люстру
    void Hide() override;

    void DrawLamps() override; //Нарисовать лампочки
    void DrawPlafon() override; //Нарисовать плафон
    void DrawString() override; //Нарисовать веревку
    void DrawDecore() { return; }
};

// Красная двойная люстра с 5 лампочками
class RedDoubleChandelier : public RedChandelier
{
public:
    // Конструктор красной двойной люстры
    RedDoubleChandelier(int InitX, int InitY);

    // Деструктор
    ~RedDoubleChandelier() {};

    // Показать красную двойную люстру
    void Show() override;

    // Скрыть красную двойную люстру
    void Hide() override;

    void DrawLamps() override; //Нарисовать лампочки
    void DrawPlafon() override; //Нарисовать плафон
    void DrawString() override; //Нарисовать веревку
    void DrawDecore() { return; }
};
//Доп задание(ЭКЗАМЕН)
class DoublePlafonChandelier : public Chandelier //Люстра с двойным плафоном и шестью лампочками
{
public:
    DoublePlafonChandelier(int InitX, int InitY);

    ~DoublePlafonChandelier() {};
    //Показать люстру с двойным плафоном
    void Show() override;
    //Скрыть люстру с двойным плафоном
    void Hide() override;

    void DrawLamps() override; //Нарисовать лампочки
    void DrawPlafon() override; //Нарисовать плафон
    void DrawDecore() override;
};

// =============================================
// ДОПОЛНИТЕЛЬНЫЕ ОБЪЕКТЫ КОЛЛИЗИИ
// =============================================

// Красная краска (красный прямоугольтник)
class RedPaint : public ABC_Figure
{

public:
    // Конструктор красной краски
    RedPaint(int InitX, int InitY);

    // Деструктор
    ~RedPaint() {};

    // Показать красную краску
    void Show() override;

    // Скрыть красную краску
    void Hide() override;

    // Реализация методов интерфейса IBorder
    int GetLeft() override { return X; }
    int GetRight() override { return X + 60; }    // Ширина объекта 60 пикселей
    int GetTop() override { return Y; }
    int GetBottom() override { return Y + 60; }   // Высота объекта 60 пикселей
};

// Магазин (здание)
class Shop : public ABC_Figure
{

public:
    // Конструктор магазина
    Shop(int InitX, int InitY);

    // Деструктор
    ~Shop() {};

    // Показать магазин
    void Show() override;

    // Скрыть магазин
    void Hide() override;

    // Реализация методов интерфейса IBorder
    int GetLeft() override { return X; }
    int GetRight() override { return X + 120; }    // Ширина магазина
    int GetTop() override { return Y - 30; }       // Учет крыши магазина
    int GetBottom() override { return Y + 90; }    // Общая высота
};

class WaterDrop : public ABC_Figure
{
public:
    WaterDrop(int InitX, int InitY);
    ~WaterDrop() {};
    void Show() override;
    void Hide() override;

    // Реализация методов интерфейса IBorder
    int GetLeft() override { return X; } // Шмрина
    int GetRight() override { return X + 50; }    
    int GetTop() override { return Y; }       // Высота  
    int GetBottom() override { return Y + 75; }    
};
// =============================================
// ФУНКЦИИ ДЛЯ РАБОТЫ С КОЛЛИЗИЯМИ И ПЕРЕМЕЩЕНИЕМ
// =============================================

// Проверка столкновения между люстрой и другой фигурой
bool Collision(Chandelier& ch, ABC_Figure& st);

// Функция перетаскивания люстры с обработкой коллизий
void Drag(Chandelier* currChandelier,         // Текущая перемещаемая люстра
    ABC_Figure* conflictObjects[],      // Массив объектов для проверки коллизий
    Chandelier** arrChandeliers,        // Массив всех люстр
    int conflict_result_stat[7][4],     // Матрица перехода
    int Step);                          // Шаг перемещения