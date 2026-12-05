//#include "Planet.h"
#include "../../../../OneDrive/Documents/Proj 4 CMSC202/Planet.h"

Planet::Planet(string name, int challenge) {
	m_name = name;
	m_challenge = challange;
	m_isExplored = false;
}

Planet::~Planet() {

}

bool Planet::Battle(Ship*) {
	return true;
}

string Planet::GetType() {
	return "name";
}

string Planet::GetName() {
	return m_name;
}

void Planet::SetIsExplored() {
	m_isExplored = true;
}

bool Planet::GetIsExplored() {
	return m_isExplored;
}

int Planet::GetChallange() {
	return m_challange;
}

friend ostream& operator<<(ostream&, Planet& toOutput) {
	output << toOutput.GetName() << " " << toOutput.GetType() << " " << toOutput.GetChallange() << endl;
}

