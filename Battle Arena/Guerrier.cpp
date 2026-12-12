
#include "Guerrier.h"

Guerrier::Guerrier(string n)
    : Personnage(n, 120, 30, 15) {
}

void Guerrier::attaquer(Personnage& cible) {

    cout << nom << " attaque avec son epee !" << endl;

    cible.recevoirDegats(attaque);
}


void Guerrier::coupPuissant(Personnage& cible) {
    cout << nom << " utilise son COUP PUISSANT !" << endl;
    cible.recevoirDegats(50);
}
