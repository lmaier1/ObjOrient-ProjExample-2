#include "Planet.h"
#include <cstdlib>
#include <algorithm>

Planet::Planet(string name, int challenge)
    : m_name(name), m_challenge(challenge), m_isExplored(false) {}
Planet::~Planet() {}

bool Planet::Battle(Ship* ship) {
    if (!ship || m_isExplored)
        return false;

    cout << "Battle Commencing!" << endl;

    int attack = ship->GetTotal("weapon");
    int defense = ship->GetTotal("armor");

    int playerRoll = rand() % 5 + 1;
    int planetRoll = rand() % 5 + 1;

 
    int playerStrength = attack + playerRoll;
    int planetStrength = m_challenge * 3 + planetRoll;

    if(m_challenge == 1){
        planetStrength -= 1;
    }


    cout << "Ship combat strength: " << playerStrength << endl;
    cout << "Planet combat strength: " << planetStrength << endl;

    if (planetStrength > playerStrength) {
        int damage = std::max(1,
            planetStrength - playerStrength - defense);

        cout << "Your planetary bombardment failed!" << endl;

        ship->ModifyFuel(-damage * FUEL_COST_DELTA);
        return false;
    }

    cout << "Your planetary bombardment worked. You won!" << endl;

    ship->ModifyFuel(m_challenge * FUEL_MULTI_WIN);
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
