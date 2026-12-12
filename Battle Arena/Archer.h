#pragma once
#include "Personnage.h"
#include "CombatADistance.h"

class Archer : public Personnage, public CombatADistance {
private:
    int fleches;

public:
    Archer(string n);

    void attaquer(Personnage& cible) override;
    void tirer(Personnage& cible) override;
};




