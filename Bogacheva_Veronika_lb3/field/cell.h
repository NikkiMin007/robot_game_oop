#ifndef CELL_H
#define CELL_H

#include <vector>

#include "istatus.h"

enum class Passability { Normal, Hard, Impassable, Factory };

class Cell {
  Passability type_;  // тип клетки (обычная, сложная, стена, фабрика)
  bool explored_;     // исследована ли клетка
  std::vector<StatusType> statuses_;  // контейнер статусов на клетке

 public:
  explicit Cell(Passability init_type =
                    Passability::Normal);  // конструктор создаает клетку
  Passability GetType() const;             // возвращает тип клетки
  void SetType(Passability new_type);      // меняет тип клетки

  bool IsPassable() const;  // булевое значение проходима ли клетка

  bool IsExplored() const;       // исследована ли клетка
  void SetExplored(bool state);  // меняет значение исследования

  void AddStatus(StatusType status);  // добавляет статус на клетку
  std::vector<StatusType> GetStatus()
      const;                  // возвращает список всех статусов клетки
  StatusType RemoveStatus();  // удаляет рандомный статус и возвращает его
};

#endif  // CELL_H