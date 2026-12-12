
#include "Inventaire.h"

Inventaire::Inventaire() {}

Inventaire::~Inventaire() {
    for (int i = 0; i < objets.size(); i++) {
        delete objets[i];
    }
    objets.clear();
}

void Inventaire::ajouter(Objet* o) {
    if (o != nullptr) {
        objets.push_back(o);
        cout << "Objet ajoute a l'inventaire !" << endl;
    }
}

void Inventaire::afficher() const {
    cout << "\n===== INVENTAIRE =====" << endl;

    if (objets.empty()) {
        cout << "Inventaire vide." << endl;
    }

    for (int i = 0; i < objets.size(); i++) {
        cout << i + 1 << ". ";
        objets[i]->afficher();
    }
}

void Inventaire::utiliser(int position) {
    if (position >= 1 && position <= objets.size()) {
        cout << "Selection de l'objet :" << endl;
        objets[position - 1]->afficher();
    }
    else {
        cout << "Position invalide !" << endl;
    }
}

Inventaire& Inventaire::operator+=(Objet* o) {
    ajouter(o);
    return *this;
}
