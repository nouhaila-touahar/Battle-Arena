
#include "Potion.h"

Potion::Potion(string n, int s) : Objet(n) {
    soin = s;
}

void Potion::utiliser(Personnage& p) {
    cout << nom << " restaure " << soin << " points de vie." << endl;
    p.soigner(soin);
}
