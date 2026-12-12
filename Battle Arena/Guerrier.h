#pragma once
#include "Personnage.h"
class Guerrier :
    public Personnage
{
public:
    Guerrier(string n);

    void attaquer(Personnage& cible) override;
    void coupPuissant(Personnage& cible);
};

