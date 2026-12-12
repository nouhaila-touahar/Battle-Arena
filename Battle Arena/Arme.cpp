
#include "Arme.h"

Arme::Arme(string n, int bonus) : Objet(n) {
    bonusAttaque = bonus;
}

void Arme::utiliser(Personnage& p) {
    cout << "Vous utilisez " << nom << " !" << endl;
    p.augmenterAttaque(bonusAttaque);
}
