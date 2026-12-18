// shield.h
#ifndef SHIELD_H
#define SHIELD_H
#include "istatus.h"

class Shield : public IStatus {
 private:
  int block_amount_;  // сколько урона еще может поглотить щит

 public:
  explicit Shield(int amount);

  StatusType GetType() const override;  // тип статуса (Shield)
  bool IsExpired() const override;      // сломался ли щит
  void Extend(int value) override;      // добавить прочность щита
  void Affect(int value) override;  // уменьшить прочность при получении урона
  int GetValue() const override;    // текущая прочность щита
};
#endif  // SHIELD_H