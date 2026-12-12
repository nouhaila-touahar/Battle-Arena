#pragma once
#include "Personnage.h"
#include "CapaciteMagique.h"

class Mage : public Personnage, public CapaciteMagique {
private:
    int mana;

public:
    Mage(string n);

    void attaquer(Personnage& cible) override;
    void lancerSort(Personnage& cible) override;
};




