#pragma once
#include "Personnage.h"

class Monstre : public Personnage {
protected:
    string type;

public:
    Monstre(string n, int p, int a, int d, string t);
    void attaquer(Personnage& cible) override;
    void afficher() const override;
};


