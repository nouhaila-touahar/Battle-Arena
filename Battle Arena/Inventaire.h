#pragma once
#include <iostream>
#include <vector>
#include "Objet.h"

using namespace std;

class Inventaire {
private:
    vector<Objet*> objets;

public:
    Inventaire();
    ~Inventaire();

    void ajouter(Objet* o);
    void afficher() const;
    void utiliser(int position);

    Inventaire& operator+=(Objet* o);
};


