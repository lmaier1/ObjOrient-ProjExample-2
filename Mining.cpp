#include "Mining.h"

Mining::Mining(string name, int challenge) : Planet(name, challenge) {}
string Mining::GetType() { return "mining"; }
