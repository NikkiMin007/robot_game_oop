#include "cell.h"

#include <random>  // для удаления статуса

Cell::Cell(Passability init_type) : type_(init_type), explored_(false) {}

Passability Cell::GetType() const { return this->type_; }

bool Cell::IsPassable() const {  // проверка на проходимость(фабрики и стены
                                 // считаются непроходимыми)
  if (type_ == Passability::Impassable || type_ == Passability::Factory) {
    return false;
  } else
    return true;
}

void Cell::SetType(Passability new_type) {
  type_ = new_type;
}  // изменение типа клетки

bool Cell::IsExplored() const { return explored_; }  // исследована ли клетка

void Cell::SetExplored(bool state) {
  explored_ = state;
}  // изменение значения исследования клетки

void Cell::AddStatus(StatusType status) {
  statuses_.push_back(status);
}  // добавление  статусса на клетку

std::vector<StatusType> Cell::GetStatus() const {
  return statuses_;
}  // получение значения статуса с клетки, для дальнейших проверок

StatusType Cell::RemoveStatus() {  // удаление рандомного статуса
  if (statuses_.empty()) {
    return StatusType::Slow;
  }

  std::random_device rd;
  std::mt19937 gen(rd());
  std::uniform_int_distribution<int> dist(
      0, static_cast<int>(statuses_.size()) - 1);

  int index = dist(gen);
  StatusType removed = statuses_[index];
  statuses_.erase(statuses_.begin() + index);
  return removed;
}