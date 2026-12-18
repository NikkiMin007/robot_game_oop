#ifndef GAME_MODEL_H
#define GAME_MODEL_H

#define ENERGY_REGEN 5
#define CELL_SLOW_TURNS 1
#define CELL_BURN_TURNS 3
#define CELL_SHIELD_AMOUNT 15
#define FACTORY_SIZE 12
#define ENEMY_TELEPORT_MIN_DIST 3
#define ENEMY_HEAL_THRESHOLD_DIVIDER 2

#include <memory>
#include <random>
#include <string>
#include <vector>

#include "factory.h"
#include "field.h"
#include "game_snapshot.h"
#include "irenderer.h"
#include "level_config.h"
#include "robot.h"

class GameModel {
  LevelConfig current_config_;           // настройки текущего уровня
  Field game_field_;                     // игровое поле
  Robot player_;                         // робот игрока
  std::vector<Robot> enemies_;           // список врагов
  std::vector<FactoryRobot> factories_;  // фабрики врагов
  std::vector<Robot> friends_;           // союзные роботы

  IRenderer* renderer_;                // указатель на рендер
  std::mt19937 gen_;                   // генератор рандома
  int current_turn_speed_;             // оставшиеся очки хода игрока
  bool level_up_for_ability_ = false;  // флаг что пора выбрать улучшение

  Robot* GetRobot(int x, int y);  // ищет робота на клетке по координатам

  void RemoveDeadEnemies();  // удаляет убитых врагов и начисляет опыт на
                             // каждого (цикл идет с другой стороны)
  void ApplyCellStatus(Robot& actor);  // снимает один случчайный статус с
                                       // клетки и накладывает на робота
  void ProcessFriendsTurn();           // выполняет ход для всех друзей
  void ProcessEnemiesTurn();  // выполняет ход для всех врагов, при этом сначала
                              // пробует способность
  bool TryUseEnemyAbility(Robot& enemy);  // пробует применить способность врага
  void ProcessEndOfTurn();  // в конце хода восстанавливает энергию и
                            // обрабатывает активные статусы всех роботов
  void ProcessFactories();  // уменьшает таймеры фабрик и спавнит врага рядом с
                            // фабрикой
  GameSnapshot::RobotData PackRobot(
      const Robot& robot) const;  // упаковывает робота для сохранения
  std::unique_ptr<IAbility> CreateAbility(
      AbilityType type, RobotType owner_type,
      int upgrade_level);  // создает способность при распаковке снимка
  std::unique_ptr<IStatus> CreateStatus(
      StatusType type, int value) const;  // создает статус при распаковке
  void UnpackRobot(const GameSnapshot::RobotData& data,
                   Robot& target);  // восстанавливает робота из данных снимка

 public:
  GameModel(const LevelConfig& config,
            IRenderer* init_renderer);  // конструктор модели

  int GetPlayerEnergy() const {
    return player_.GetEnergy();
  }  // текущая энергия игрока
  int GetMoveEnergyCost() const {
    return current_config_.sub_en;
  }  // цена шага в энергии

  bool MoveRobot(Robot& actor, int dx,
                 int dy);  // двигает робота или запускает взаимодействие

  bool Update(char move);  // обрабатывает нажатую команду движения или пропуска
                           // хода, возвращает тру, если игра окончена
  void UpdateFOV();        // открывает клетки поля в радиусе видимости
  void RenderCurrentState();  // передает текущее состояние игры в рендер для
                              // отрисовки

  void GivePlayerAbility(
      std::unique_ptr<IAbility> ability);  // выдает игроку новую способность
  bool UseAbility(int index, int target_x,
                  int target_y);  // применяет способность на координаты

  bool CheckForAbility();               // проверяет на повышение ранга
  void UpgradeAbility(int index);       // улучшает способность по индексу
  int GetPlayerAbilitiesCount() const;  // число способностей робота
  std::string GetPlayerAbilityName(
      int index) const;                      // строка с названием способности
  bool IsGameOver() const;                   // проверка на конец игры
  Field& GetField() { return game_field_; }  // возвращает поле
  std::vector<Robot>& GetEnemies() {
    return enemies_;
  }  // возвращает вектор врагов

  void LoadNextLevel(
      const LevelConfig& config);  // пересоздает уровень с новым конфигом
  bool IsPlayerDead() const;       // умер ли игрок
  bool IsLevelCleared() const;     // зачищен ли уровень
  bool HasPlayerAbility(
      AbilityType type) const;  // проверка есть ли уже такая способность
  GameSnapshot CreateSnapshot(
      GameModeType mode, int current_level) const;  // собирает снимок уровня
  void RestoreFromSnapshot(
      const GameSnapshot& snapshot,
      const LevelConfig& level_config);  // загружает уровень из снимка
};

#endif  // GAME_MODEL_H