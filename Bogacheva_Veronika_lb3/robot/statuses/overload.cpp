// overload.cpp
#include "overload.h"

Overload::Overload(int charges) : charges_(charges) {}
StatusType Overload::GetType() const { return StatusType::Overload; }
bool Overload::IsExpired() const { return charges_ <= 0; }
void Overload::Extend(int value) { charges_ += value; }
void Overload::Affect(int value) { charges_ -= value; }
int Overload::GetValue() const { return charges_; }