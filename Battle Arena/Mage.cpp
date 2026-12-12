
#include "Mage.h"

Mage::Mage(string n) : Personnage(n, 110, 30, 10) {
    mana = 60;
}

void Mage::attaquer(Personnage& cible) {

    cout << nom << " lance une attaque magique !" << endl;

    cible.recevoirDegats(attaque);
}


void Mage::lancerSort(Personnage& cible) {
    if (mana >= 20) {
        cout << nom << " lance une boule de feu !" << endl;
        cible.recevoirDegats(45);
        mana -= 20;
    }
    else {
        cout << "Mana insuffisant ! Attaque normale." << endl;
        attaquer(cible);
    }
}

