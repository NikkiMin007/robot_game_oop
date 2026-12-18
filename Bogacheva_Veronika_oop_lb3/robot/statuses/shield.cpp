// shield.cpp
#include "shield.h"

Shield::Shield(int amount) : block_amount_(amount) {}
StatusType Shield::GetType() const { return StatusType::Shield; }
bool Shield::IsExpired() const { return block_amount_ <= 0; }
void Shield::Extend(int value) { block_amount_ += value; }
void Shield::Affect(int value) { block_amount_ -= value; }
int Shield::GetValue() const { return block_amount_; }