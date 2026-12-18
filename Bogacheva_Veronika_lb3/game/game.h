#ifndef GAME_H
#define GAME_H

#include <concepts>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "game_model.h"
#include "game_snapshot.h"

enum class GameState { Playing, Won, Lost };  // текущее состояние игры

template <typename T>
concept LevelStrategyConcept = requires(const T& gen, int idx) {
  { gen.IsEndless() } -> std::same_as<bool>;
  { gen.GetLevelsCount() } -> std::same_as<int>;
  { gen.GetLevel(idx) } -> std::same_as<std::optional<LevelConfig>>;
};  // концепт для проверки генератора уровней

template <LevelStrategyConcept LevelStrategy>
class Game {
 private:
  LevelStrategy generator_;               // стратегия генерации уровней
  GameModel model_;                       // сама игровая логика текущего уровня
  int current_level_ = 0;                 // индекс текущего уровня (с нуля)
  GameState state_ = GameState::Playing;  // состояние сессии

  void CheckLevelTransition() {  // проверяет смерть игрока или зачистку уровня
                                 // и делает переход
    if (model_.IsPlayerDead()) {
      state_ = GameState::Lost;
      return;
    }

    if (model_.IsLevelCleared()) {
      current_level_++;

      if (generator_.IsEndless()) {
        auto next_cfg = generator_.GetLevel(current_level_);
        if (next_cfg) {
          model_.LoadNextLevel(next_cfg.value());
        }
      } else {
        auto next_cfg = generator_.GetLevel(current_level_);
        if (next_cfg) {
          model_.LoadNextLevel(next_cfg.value());
        } else {
          state_ = GameState::Won;
        }
      }
    }
  }

 public:
  Game(LevelStrategy generator, IRenderer* init_renderer)
      : generator_(std::move(generator)),
        model_(generator_.GetLevel(0).value(), init_renderer) {
  }  // инициализирует игру с первого уровня

  bool Update(char move) {  // передает ход в модель и проверяет переход уровня
    if (state_ != GameState::Playing) {
      return true;
    }
    model_.Update(move);
    CheckLevelTransition();
    return state_ != GameState::Playing;
  }

  bool UseAbility(
      int index, int target_x,
      int target_y) {  // использует способность игрока и проверяет конец уровня
    if (state_ != GameState::Playing) {
      return false;
    }
    bool success = model_.UseAbility(index, target_x, target_y);
    if (success) {
      CheckLevelTransition();
    }
    return success;
  }

  void UpdateFOV() { model_.UpdateFOV(); }  // обновить туман войны
  void RenderCurrentState() {
    model_.RenderCurrentState();
  }  // вызвать отрисовку
  void GivePlayerAbility(std::unique_ptr<IAbility> ability) {
    model_.GivePlayerAbility(std::move(ability));
  }  // выдать игроку способность
  bool CheckForAbility() {
    return model_.CheckForAbility();
  }  // проверка на повышение ранга
  void UpgradeAbility(int index) {
    model_.UpgradeAbility(index);
  }  // улучшить способность по индексу

  int GetPlayerEnergy() const {
    return model_.GetPlayerEnergy();
  }  // текущая энергия игрока
  int GetMoveEnergyCost() const {
    return model_.GetMoveEnergyCost();
  }  // стоимость шага в энергии
  int GetPlayerAbilitiesCount() const {
    return model_.GetPlayerAbilitiesCount();
  }  // сколько способностей у игрока
  std::string GetPlayerAbilityName(int index) const {
    return model_.GetPlayerAbilityName(index);
  }  // название способности по индексу
  Field& GetField() { return model_.GetField(); }  // ссылка на поле
  std::vector<Robot>& GetEnemies() {
    return model_.GetEnemies();
  }  // ссылка на список врагов

  bool IsGameOver() const {
    return state_ != GameState::Playing;
  }  // закончилась ли игра
  GameState GetState() const {
    return state_;
  }  // текущее состояние (Playing/Won/Lost)
  int GetCurrentLevel() const {
    return current_level_ + 1;
  }  // номер текущего уровня (с единицы)
  bool HasPlayerAbility(AbilityType type) const {
    return model_.HasPlayerAbility(type);
  }  // есть ли уже такая способность у игрока
  int GetTotalLevels() const {
    return generator_.GetLevelsCount();
  }  // всего уровней (-1 для бесконечного)
  GameSnapshot CreateSnapshot(GameModeType mode) const {
    return model_.CreateSnapshot(mode, current_level_);
  }  // делает снимок состояния для сохранения

  bool RestoreFromSnapshot(
      const GameSnapshot& snapshot) {  // восстанавливает игру из снимка
    auto cfg = generator_.GetLevel(snapshot.current_level);
    if (!cfg) {
      return false;
    }
    current_level_ = snapshot.current_level;
    model_.RestoreFromSnapshot(snapshot, cfg.value());
    state_ = GameState::Playing;
    if (model_.IsPlayerDead()) {
      state_ = GameState::Lost;
    } else if (!generator_.IsEndless()) {
      if (model_.IsLevelCleared() && !generator_.GetLevel(current_level_ + 1)) {
        state_ = GameState::Won;
      }
    }
    return true;
  }
};

#endif  // GAME_H