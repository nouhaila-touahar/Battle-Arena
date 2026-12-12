#pragma once
#include "Objet.h"

class Arme : public Objet {
private:
    int bonusAttaque;

public:
    Arme(string n, int bonus);
    void utiliser(Personnage& p) override;
};


