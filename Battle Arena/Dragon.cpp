
#include "Dragon.h"

Dragon::Dragon(string n)
    : Monstre(n, 200, 35, 20, "Dragon") {
}

void Dragon::attaquer(Personnage& cible) {

    cout << nom << " attaque avec ses griffes !" << endl;

    cible.recevoirDegats(attaque);
}

void Dragon::souffleFeu(Personnage& cible) {

    cout << nom << " utilise son souffle de feu !" << endl;

    cible.recevoirDegats(50);
}
