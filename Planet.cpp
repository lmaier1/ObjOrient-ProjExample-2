#include "Planet.h"
#include <cstdlib>
#include <algorithm>

Planet::Planet(string name, int challenge)
    : m_name(name), m_challenge(challenge), m_isExplored(false) {}
Planet::~Planet() {}

bool Planet::Battle(Ship* ship) {
    if (!ship || m_isExplored) return false;
    cout << "Battle Commencing!" << endl;
    int difficulty = rand() % (m_challenge + 1);
    int attack = ship->GetTotal("weapon");
    int defense = ship->GetTotal("armor");
    if (difficulty > attack) {
        int damage = std::max(0, difficulty - defense);
        ship->ModifyFuel(-damage * FUEL_COST_DELTA);
        return false;
    }
    cout << "Your planetary bombardment worked. You won!" << endl;
    ship->ModifyFuel(std::max(1, difficulty) * FUEL_MULTI_WIN);
    SetIsExplored();
    return true;
}
string Planet::GetName() { return m_name; }
void Planet::SetIsExplored() { m_isExplored = true; }
bool Planet::GetIsExplored() { return m_isExplored; }
int Planet::GetChallenge() { return m_challenge; }
ostream& operator<<(ostream& output, Planet& planet) {
    return output << planet.GetName() << "(" << planet.GetType()
                  << ") Challenge: " << planet.GetChallenge();
}
