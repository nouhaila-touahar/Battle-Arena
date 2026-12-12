
#include "Objet.h"

Objet::Objet(string n) {
    nom = n;
}

Objet::~Objet() {}

void Objet::afficher() const {
    cout << "Objet : " << nom << endl;
}

