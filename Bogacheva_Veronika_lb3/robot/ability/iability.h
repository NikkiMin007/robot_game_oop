#ifndef IABILITY_H
#define IABILITY_H

#include <string>

class Robot;

enum class AbilityType {
  AttackAround,
  LongRangeShot,
  Heal,
  Teleport
};  // типы способностей

// общий интерфейс для всех способностей роботов
class IAbility {
 public:
  virtual ~IAbility() = default;

  virtual bool Apply(Robot& caster) = 0;  // применяет способность, возвращает
                                          // тру если сработало
  virtual int GetEnergyCost() const = 0;  // сколько энергии нужно
  virtual void Upgrade() = 0;  // прокачивает способность при повышении ранга
  virtual AbilityType GetType() const = 0;  // возвращает тип способности
  virtual std::string GetName() const = 0;  // название для вывода в меню
  virtual int GetUpgradeLevel() const = 0;  // сколько раз уже улучшали
};

#endif  // IABILITY_H