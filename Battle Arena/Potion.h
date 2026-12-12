#pragma once
#include "Objet.h"

class Potion : public Objet {
private:
    int soin;

public:
    Potion(string n, int s);
    void utiliser(Personnage& p) override;
};


