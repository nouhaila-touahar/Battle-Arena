#pragma once
#include "Monstre.h"

class Dragon : public Monstre {
public:
    Dragon(string n);

    void attaquer(Personnage& cible) override;
    void souffleFeu(Personnage& cible);
};




