#ifndef ROBOT_H
#define ROBOT_H
#include <memory>
#include <string>
#include <vector>

#define MIN_ROBOT_SPEED 1
#define LOW_ENERGY_DAMAGE_DIVIDER 3
#define BURN_DAMAGE_PER_TICK 10

#include "iability.h"
#include "istatus.h"
#include "level_config.h"

enum class RobotType { Player, Enemy, Friend };

class Robot {
  RobotStats stats_;        // базовые характеристики робота
  int health_;              // текущее здоровье
  int energy_;              // текущая энергия
  int experience_current_;  // накопленный опыт
  RobotType type_robot_;    // чей это робот (игрок, враг, союзник)
  int x_;                   // координата x на поле
  int y_;                   // координата y на поле
  int current_ap_;          // оставшиеся очки хода
  int aim_x_ = 0;           // координата x цели для способности
  int aim_y_ = 0;           // координата y цели для способности
  int level_ = 1;           // текущий ранг робота

  std::vector<std::unique_ptr<IAbility>>
      abilities_;  // список способностей робота
  std::vector<std::unique_ptr<IStatus>> statuses_;  // список активных статусов
  int FindStatusIndex(
      StatusType type) const;  // ищет индекс статуса нужного типа

 public:
  Robot(const RobotStats& init_stats, RobotType init_type_robot);

  void SetHealth(int val);         // задает здоровье с учетом границ
  int GetHealth() const;           // возвращает текущее здоровье
  void SetEnergy(int val);         // задает энергию с учетом границ
  int GetEnergy() const;           // возвращает текущую энергию
  int GetAttack() const;           // возвращает силу атаки
  RobotType GetTypeRobot() const;  // возвращает тип робота

  void SetX(int new_X);  // задает x
  int GetX() const;      // возвращает x

  void SetY(int new_Y);  // задает y
  int GetY() const;      // возвращает y

  void Interaction(Robot& target);  // определяет взаимодействие роботов на
                                    // поле, ничего не выводит

  bool AddExperience(int Ex);  // начисляет опыт. Если хватило на новый ранг
                               // вызывает RankUp и возвращает тру
  void RankUp();               // повышение ранга

  int GetRadiusView() const;  // получение радиуса обзора робота

  int GetSpeed() const;          // получить скорость
  void SetSpeed(int new_speed);  // задать скорость

  int GetCurrentAP()
      const;  // возвращает оставшиеся очки движения в текущем ходу
  void SetCurrentAP(int val);  // задать оставшиеся очки хода

  void SetAimTarget(int x, int y);  // сохраняет координаты цели для способности
  int GetAimX() const;              // получить x цели
  int GetAimY() const;              // получить y цели

  void AddAbility(
      std::unique_ptr<IAbility> ability);  // добавляет новую способность в
                                           // список способностей робота
  IAbility* GetAbility(
      int index) const;  // возвращает указатель на способность по индексу
  int GetAbilitiesCount() const;  // возвращает количество способностей у робота

  void ApplyDamage(
      int damage);  // наносит урон с учетом поглощения активным щитом
  void AddStatus(std::unique_ptr<IStatus>
                     status);  // добавляет статус на робота или продлевает его
  void ProcessStatuses();  // обрабатывает статусы в конце хода (урон от
                           // горения, тики) и удаляет истекшие
  bool CanMove() const;  // не запрещают ли активные статусы двигаться
  bool TryUseAbility();  // проверяет можно ли применить способность (нет ли
                         // перегрузки)

  int GetMaxHealth() const;  // возвращает максимальное здоровье

  std::string GetStatuses()
      const;  // строка с названиями всех активных статусов

  int GetLevel() const;  // текущий ранг
  void ApplyStartingRank(
      int target_level);  // апает статы до нужного стартового ранга
  void PrepareForNextLevel();  // сбрасывает статусы и регенит энергию для
                               // нового уровня
  bool HasAbility(
      AbilityType type) const;  // есть ли у робота способность такого типа
  const RobotStats& GetStats() const;  // возвращает структуру статов
  int GetExperience() const;           // возвращает текущий опыт
  const std::vector<std::unique_ptr<IStatus>>& GetActiveStatuses()
      const;  // список статусов
  void RestoreState(const RobotStats& stats, int health, int energy, int exp,
                    int level, int x, int y,
                    int current_ap);  // восстанавливает поля из сохранения
};

#endif  // ROBOT_H