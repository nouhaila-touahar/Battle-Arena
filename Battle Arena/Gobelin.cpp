
#include "Gobelin.h"

Gobelin::Gobelin(string n)
    : Monstre(n, 60, 15, 5, "Gobelin") {
}

void Gobelin::attaquer(Personnage& cible) {
    cout << nom << " attaque rapidement avec son couteau !" << endl;
    cible.recevoirDegats(attaque);
}
