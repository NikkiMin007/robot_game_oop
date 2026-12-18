#ifndef FIELD_H
#define FIELD_H

#include <vector>

#include "cell.h"

class Field {
  int lenght_;  // длина поля
  int width_;   // ширина поля

  std::vector<std::vector<Cell>> grid_;  // двумерный массив клеток поля

 public:
  Field(int init_lenght,
        int init_widht);  // создает поле нужного размера с проверкой границ
  int GetWidth() const;   // получить ширину
  int GetLenght() const;  // получить длину

  bool IsValidateCoordinate(
      int x, int y) const;  // проверка, не вышли ли координаты за границы поля
  Cell& GetCell(int x, int y);  // возвращает ссылку на клетку по координатам
  const Cell& GetCell(int x,
                      int y) const;  // константная версия получения клетки
  void Reset(int new_width,
             int new_lenght);  // пересоздает сетку поля под новый уровень
};

#endif  // FIELD_H