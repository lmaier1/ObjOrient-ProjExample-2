#include "Weapon.h"

Weapon::Weapon(string name, string type, int value) : Item(name, type, value) {}
void Weapon::Display() {
    cout << WEAPON << GetName() << "(" << GetValue() << ")" << endl;
}
