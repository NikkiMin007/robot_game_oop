// burn.h
#ifndef BURN_H
#define BURN_H
#include "istatus.h"

class Burn : public IStatus {
 private:
  int turns_;  // сколько ходов еще горит

 public:
  explicit Burn(int turns);

  StatusType GetType() const override;  // тип статуса (Burn)
  bool IsExpired() const override;      // кончилось ли горение
  void Extend(int value) override;      // добавить ходы горения
  void Affect(int value) override;      // уменьшить счетчик ходов
  int GetValue() const override;        // вернуть остаток ходов
};
#endif  // BURN_H