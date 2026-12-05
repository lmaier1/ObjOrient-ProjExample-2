#include "Game.h"
#include <cstdlib>
#include <limits>
#include <sstream>

Game::Game(string itemFile, string planetFile)
    : m_ship(nullptr), m_fileItems(itemFile), m_filePlanets(planetFile),
      m_winEngine(0), m_curPlanet(nullptr) {
}

Game::~Game() {
    delete m_ship;
    for (Item* item : m_items)
        delete item;
    for (Planet* planet : m_planets)
        delete planet;
}

void Game::LoadItems() {
    ifstream file(m_fileItems);
    if (!file) {
        cerr << "Unable to open " << m_fileItems << endl;
        return;
    }
    string line, name, type;
    int value;
    while (getline(file, line)) {
        istringstream row(line);
        if (!getline(row, name, DELIMITER) ||
            !getline(row, type, DELIMITER) || !(row >> value))
            continue;
        if (type == "armor")
            m_items.push_back(new Armor(name, type, value));
        else if (type == "engine")
            m_items.push_back(new Engine(name, type, value));
        else if (type == "weapon")
            m_items.push_back(new Weapon(name, type, value));
    }
    cout << m_items.size() << " items loaded" << endl;
}

void Game::LoadPlanets() {
    ifstream file(m_filePlanets);
    if (!file) {
        cerr << "Unable to open " << m_filePlanets << endl;
        return;
    }
    string line, name, type;
    int challenge;
    while (getline(file, line)) {
        istringstream row(line);
        if (!getline(row, name, DELIMITER) ||
            !getline(row, type, DELIMITER) || !(row >> challenge))
            continue;
        if (type == "gas")
            m_planets.push_back(new Gas(name, challenge));
        else if (type == "mining")
            m_planets.push_back(new Mining(name, challenge));
        else if (type == "enemy")
            m_planets.push_back(new Enemy(name, challenge));
    }
    cout << m_planets.size() << " planets loaded." << endl;
}

void Game::ShipCreation() {
    string name;
    cout << "Ship Name: ";
    if (!getline(cin, name))
        return;
    m_ship = new Ship(name);
    m_ship->AddItem(m_items.at(START_ENGINE));
    m_ship->AddItem(m_items.at(START_ARMOR));
    m_ship->AddItem(m_items.at(START_WEAPON));
}

void Game::StartGame() {
    cout << "Welcome to Super Space Exploration!" << endl;
    LoadPlanets();
    LoadItems();
    if (m_planets.empty() || m_items.size() <= START_WEAPON ||
        m_items[START_ARMOR]->GetType() != "armor" ||
        m_items[START_ENGINE]->GetType() != "engine" ||
        m_items[START_WEAPON]->GetType() != "weapon") {
        cerr << "Missing planets or required starting items." << endl;
        return;
    }
    ShipCreation();
    if (!m_ship)
        return;
    m_curPlanet = m_planets[START_PLANET];
    m_winEngine = UTOPIA_MIN + rand() % (UTOPIA_MAX - UTOPIA_MIN + 1);
    cout << *m_curPlanet << endl;
    Action();
}

void Game::Action() {
    bool playing = true;
    while (playing && m_ship->GetFuel() > 0) {
        cout << "What would you like to do?" << endl
             << "1. Examine Items\n2. Move\n3. Attack Planet\n"
             << "4. Travel to Utopia\n5. Check Stats\n6. Quit" << endl;
        int choice;
        if (!(cin >> choice)) {
            if (cin.eof())
                break;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid selection. Please try again." << endl;
            continue;
        }
        switch (choice) {
            case 1: DisplayShipItems(); break;
            case 2: Move(); break;
            case 3: AttackPlanet(); break;
            case 4: if (TravelUtopia() != 0) playing = false; break;
            case 5: Stats(); break;
            case 6: playing = false; break;
            default: cout << "Invalid selection. Please try again." << endl;
        }
    }
    if (m_ship->GetFuel() <= 0)
        cout << "You ran out of fuel. Please play again!" << endl;
    cout << "Good bye!" << endl;
}

void Game::Move() {
    m_curPlanet = m_planets[rand() % m_planets.size()];
    cout << "You travel to the next planet." << endl;
    cout << *m_curPlanet << endl;
    m_ship->ModifyFuel(MOVE_FUEL);
}

void Game::AttackPlanet() {
    if (m_curPlanet->GetIsExplored()) {
        cout << "This planet has already been defeated." << endl
             << "You should move to a new planet." << endl;
        return;
    }
    if (m_curPlanet->Battle(m_ship)) {
        IdentifyItem(m_curPlanet->GetChallenge());
    } else {
        cout << "You attacked but didn't win the battle." << endl;
    }
}

void Game::IdentifyItem(int challenge) {
    vector<Item*> candidates;
    for (Item* item : m_items) {
        if (item->GetValue() == challenge)
            candidates.push_back(item);
    }
    if (candidates.empty()) {
        cout << "No matching items found." << endl;
        return;
    }
    Item* item = candidates[rand() % candidates.size()];
    cout << "You have found: " << item->GetName() << "("
         << item->GetType() << ") " << item->GetValue() << endl;
    m_ship->AddItem(item);
}

void Game::Stats() {
    m_ship->DisplayShip();
}

int Game::TravelUtopia() {
    int engine = m_ship->GetTotal("engine");
    if (engine < UTOPIA_MIN) {
        cout << "You are not prepared to try to travel to Utopia yet." << endl
             << "Perhaps develop your engines more?" << endl;
        return 0;
    }
    cout << "Your ship attempts to make it to Utopia." << endl;
    if (engine > m_winEngine) {
        cout << "You successfully reached Utopia! You won!" << endl;
        return 1;
    }
    cout << "The engines just weren't powerful enough." << endl
         << "You eventually ran out of food and fuel and died." << endl
         << "Please play again!" << endl;
    return -1;
}

void Game::DisplayShipItems() {
    if (m_ship->GetItemCount() == 0)
        cout << "No Items Found" << endl;
    else
        m_ship->DisplayItems();
}
