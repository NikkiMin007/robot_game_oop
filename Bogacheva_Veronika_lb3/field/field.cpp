#include "Field.h"

Field::Field(int init_width, int init_lenght)
    : width_(init_width < 10 ? 10 : (init_width > 50 ? 50 : init_width)),
      lenght_(init_lenght < 10
                  ? 10
                  : (init_lenght > 50
                         ? 50
                         : init_lenght)),  // проверка на кооректность
      // ввода разе=мера поля. Если некорректно, просто делает определенные
      // значения
      grid_(width_, std::vector<Cell>(lenght_)) {}

int Field::GetWidth() const { return width_; }  // получение значечния ввысоты

int Field::GetLenght() const { return lenght_; }  // получение значения длины

bool Field::IsValidateCoordinate(
    int x, int y) const {  // проверка на выход за границы поля
  if (x >= 0 && x < width_ && y >= 0 && y < lenght_)
    return true;
  else {
    return false;
  }
}

Cell& Field::GetCell(int x, int y) {  // получение координат клетки
  if (!IsValidateCoordinate(x, y))
    return grid_[0][0];
  else
    return grid_[x][y];
}

const Cell& Field::GetCell(int x, int y) const {
  if (!IsValidateCoordinate(x, y))
    return grid_[0][0];
  else
    return grid_[x][y];
}

void Field::Reset(int new_width, int new_lenght) {
  width_ = new_width < 10 ? 10 : (new_width > 50 ? 50 : new_width);
  lenght_ = new_lenght < 10 ? 10 : (new_lenght > 50 ? 50 : new_lenght);
  grid_.assign(width_, std::vector<Cell>(lenght_));
}