// overload.h
#ifndef OVERLOAD_H
#define OVERLOAD_H
#include "istatus.h"

class Overload : public IStatus {
 private:
  int charges_;  // количество зарядов блокировки способности

 public:
  explicit Overload(int charges = 1);

  StatusType GetType() const override;  // тип статуса (Overload)
  bool IsExpired() const override;      // кончились ли заряды
  void Extend(int value) override;      // добавить заряды
  void Affect(
      int value) override;  // списать заряд при попытке юзнуть способность
  int GetValue() const override;  // вернуть остаток зарядов
};
#endif  // OVERLOAD_H