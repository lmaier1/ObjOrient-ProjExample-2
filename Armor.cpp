#include "Armor.h"

Armor::Armor(string name, string type, int value) : Item(name, type, value) {}
void Armor::Display() {
    cout << ARMOR << GetName() << "(" << GetValue() << ")" << endl;
}
