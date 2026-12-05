#include "Gas.h"

Gas::Gas(string name, int challenge) : Planet(name, challenge) {}
string Gas::GetType() { return "gas"; }
