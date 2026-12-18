// slow.cpp
#include "slow.h"

Slow::Slow(int turns) : turns_(turns) {}
StatusType Slow::GetType() const { return StatusType::Slow; }
bool Slow::IsExpired() const { return turns_ <= 0; }
void Slow::Extend(int value) { turns_ += value; }
void Slow::Affect(int value) { turns_ -= value; }
int Slow::GetValue() const { return turns_; }