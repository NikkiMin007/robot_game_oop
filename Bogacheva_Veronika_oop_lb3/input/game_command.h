#ifndef GAME_COMMAND_H
#define GAME_COMMAND_H

// все возможные игровые команды для привязки клавиш
enum class GameCommand {
  MoveUp,
  MoveDown,
  MoveLeft,
  MoveRight,
  EndTurn,
  SwitchDisplay,
  CancelAim,
  Ability1,
  Ability2,
  Ability3,
  Ability4,
  SaveGame,
  LoadGame,
  MainMenu,
  Quit,
  Unknown
};

#endif  // GAME_COMMAND_H