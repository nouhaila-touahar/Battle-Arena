#include "Monstre.h"

Monstre::Monstre(string n, int p, int a, int d, string t)
    : Personnage(n, p, a, d) {

    type = t;
}

void Monstre::attaquer(Personnage& cible) {

    cout << nom << " attaque le joueur !" << endl;

    cible.recevoirDegats(attaque);
}

void Monstre::afficher() const {

    cout << "\nType : " << type << endl;
    Personnage::afficher();
}
