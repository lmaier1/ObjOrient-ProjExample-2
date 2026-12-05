#include "Enemy.h"

Enemy::Enemy(string name, int challenge) : Planet(name, challenge) {}
string Enemy::GetType() { return "enemy"; }
