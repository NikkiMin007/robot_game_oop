#ifndef FACTORY_H
#define FACTORY_H

class FactoryRobot {
 private:
  int x_;  // координата x левого верхнего угла фабрики
  int y_;  // координата y левого верхнего угла фабрики

  int spawn_time_;     // через сколько ходов спавнить нового врага
  int current_timer_;  // сколько осталось до следующего спавна

 public:
  FactoryRobot(int init_x, int init_y, int init_rate);  // конструктор фабрики
  int Get_X() const;                                    // получить x
  int Get_Y() const;                                    // получить y

  int GetCurrentTime()
      const;  // возвращает сколько ходов осталось до спавна врага

  bool Tick();  // уменьшает таймер на 1 ход. Возвращает тру и сбрасывает
                // таймер, когда пора спавнить врага
  int GetSpawnTime() const;  // возвращает базовый интервал спавна
  void SetCurrentTime(
      int timer);  // задает текущий таймер (нужно для загрузки сохранения)
};

#endif  // FACTORY_H