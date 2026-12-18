#ifndef LEVEL_CONFIG_H
#define LEVEL_CONFIG_H

// характеристики робота
struct RobotStats {
  int max_health;    // макс здоровье
  int max_energy;    // макс энергия
  int attack_power;  // сила атаки
  int energy_cost;   // сколько энергии тратится на удар

  int exp_for_up;    // сколько опыта нужно до следующего ранга
  int bonus_hp;      // прибавка хп при апе ранга
  int bonus_en;      // прибавка энергии при апе
  int bonus_attack;  // прибавка атаки при апе

  float exp_up;     // множитель порога опыта
  float heal_mult;  // множитель лечения

  int radius_view;  // радиус обзора
  int speed;        // скорость (очки хода)
};

// конфиг генерации уровня
struct LevelConfig {
  int field_width;      // ширина поля
  int field_lenght;     // длина поля
  int impassable_cell;  // кол-во стен
  int hard_cell;        // кол-во сложных клеток

  int count_enemies;       // кол-во врагов
  int count_factories;     // кол-во фабрик
  int spawn_rate_factory;  // частота спавна на фабрике
  int count_friend;        // кол-во союзников

  int sub_en;     // цена шага в энергии
  int bonus_exp;  // опыт за убийство врага

  int cost_normal;  // цена шага по обычной клетке
  int cost_hard;    // цена шага по сложной клетке

  RobotStats player_stats;  // статы игрока
  RobotStats friend_stats;  // статы союзников
  RobotStats enemy_stats;   // статы врагов

  int enemy_start_rank = 1;          // стартовый ранг врагов
  double status_chance_bonus = 0.0;  // доп шанс появления статусов на клетках
};

#endif  // LEVEL_CONFIG_H