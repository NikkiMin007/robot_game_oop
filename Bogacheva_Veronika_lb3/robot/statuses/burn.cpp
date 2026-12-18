// burn.cpp
#include "burn.h"

Burn::Burn(int turns) : turns_(turns) {}
StatusType Burn::GetType() const { return StatusType::Burn; }
bool Burn::IsExpired() const { return turns_ <= 0; }
void Burn::Extend(int value) { turns_ += value; }
void Burn::Affect(int value) { turns_ -= value; }
int Burn::GetValue() const { return turns_; }