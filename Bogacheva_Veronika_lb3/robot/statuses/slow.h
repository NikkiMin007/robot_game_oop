// slow.h
#ifndef SLOW_H
#define SLOW_H
#include "istatus.h"

class Slow : public IStatus {
 private:
  int turns_;  // сколько ходов робот не может двигатся

 public:
  explicit Slow(int turns = 1);

  StatusType GetType() const override;  // тип статуса (Slow)
  bool IsExpired() const override;      // закончилось ли замедление
  void Extend(int value) override;      // продлить замедление
  void Affect(int value) override;      // уменьшить счетчик ходов
  int GetValue() const override;        // вернуть остаток ходов
};
#endif  // SLOW_H