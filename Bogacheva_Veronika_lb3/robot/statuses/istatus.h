#ifndef ISTATUS_H
#define ISTATUS_H

enum class StatusType { Slow, Overload, Burn, Shield };

// интерфейс для всех статусов
class IStatus {
 public:
  virtual ~IStatus() = default;

  virtual StatusType GetType() const = 0;  // Тип статуса
  virtual bool IsExpired() const = 0;      // Закончилось ли действие статуса
  virtual void Extend(
      int value) = 0;  // Продлить / усилить статус при повторном наложении
  virtual void Affect(
      int value) = 0;  // Уменьшить счётчик (ходов, зарядов или прочности щита)
  virtual int GetValue()
      const = 0;  // Текущее значение (ходы, заряды или прочность щита)
};

#endif  // ISTATUS_H