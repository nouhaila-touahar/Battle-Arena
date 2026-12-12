#pragma once
#include "Monstre.h"

class Gobelin : public Monstre {
public:
    Gobelin(string n);
    void attaquer(Personnage& cible) override;
};


