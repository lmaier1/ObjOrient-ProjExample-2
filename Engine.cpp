#include "Engine.h"

Engine::Engine(string name, string type, int value) : Item(name, type, value) {}
void Engine::Display() {
    cout << ENGINE << GetName() << "(" << GetValue() << ")" << endl;
}
