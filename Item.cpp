#include "Item.h"

Item::Item(string name, string type, int value)
    : m_name(name), m_type(type), m_value(value) {}
Item::~Item() {}
string Item::GetType() { return m_type; }
string Item::GetName() { return m_name; }
int Item::GetValue() { return m_value; }
