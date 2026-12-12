#pragma once
#include <iostream>
#include "Personnage.h"
#include "Mage.h"
#include "Archer.h"

using namespace std;

class Combat {
private:
    Personnage* joueur;
    Personnage* monstre;

public:
    Combat(Personnage* j, Personnage* m);
    bool estVivant(Personnage* p);
    void commencer();
    void afficherResultat();
};


