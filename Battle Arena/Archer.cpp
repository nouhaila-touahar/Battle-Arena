
#include "Archer.h"

Archer::Archer(string n)
    : Personnage(n, 100, 25, 10) {

    fleches = 10;
}

void Archer::attaquer(Personnage& cible) {

    cout << nom << " attaque avec son arc !" << endl;

    cible.recevoirDegats(attaque);
}


void Archer::tirer(Personnage& cible) {
    if (fleches > 0) {
        cout << nom << " tire une fleche puissante !" << endl;
        cible.recevoirDegats(40);
        fleches--;
    }
    else {
        cout << "Plus de fleches ! Attaque normale." << endl;
        attaquer(cible);
    }
}
