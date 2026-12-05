#include "Ship.h"
#include <limits>

Ship::Ship(string name) : m_fuel(STARTING_FUEL), m_name(name) {
    m_shipItems.reserve(MAX_ITEMS);
}

string Ship::GetName() {
    return m_name;
}

int Ship::GetTotal(string type) {
    int total = 0;
    for (Item* item : m_shipItems) {
        if (item->GetType() == type)
            total += item->GetValue();
    }
    return total;
}

void Ship::AddItem(Item* item) {
    if (item == nullptr)
        return;
    if (m_shipItems.size() < MAX_ITEMS)
        m_shipItems.push_back(item);
    else
        ReplaceItem(item);
}

void Ship::ReplaceItem(Item* item) {
    if (item == nullptr || m_shipItems.empty())
        return;
    cout << "Which item would you like to replace?" << endl;
    DisplayItems();
    int choice;
    while (true) {
        if (cin >> choice) {
            if (choice >= 1 && choice <= GetItemCount()) {
                // Game owns the items; only replace the borrowed pointer.
                m_shipItems[choice - 1] = item;
                return;
            }
        } else {
            if (cin.eof() || cin.bad())
                return;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        cout << "Invalid selection. Please try again." << endl;
    }
}

int Ship::GetFuel() {
    return m_fuel;
}

void Ship::ModifyFuel(int amount) {
    m_fuel += amount;
    cout << "Your fuel has been modified by " << amount << " fuel" << endl;
}

void Ship::DisplayItems() {
    if (m_shipItems.empty()) {
        cout << "No Items Found" << endl;
        return;
    }
    for (size_t i = 0; i < m_shipItems.size(); ++i) {
        cout << i + 1 << ". ";
        m_shipItems[i]->Display();
    }
}

int Ship::GetItemCount() {
    return static_cast<int>(m_shipItems.size());
}

void Ship::DisplayShip() {
    cout << "**************************" << endl
         << "Name: " << m_name << endl
         << "Fuel: " << m_fuel << endl
         << "Attack: " << GetTotal("weapon") << endl
         << "Defense: " << GetTotal("armor") << endl
         << "Engine: " << GetTotal("engine") << endl
         << "*************************" << endl;
    DisplayItems();
}
