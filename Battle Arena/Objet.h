#pragma once



#include <iostream>
#include <string>
#include "Personnage.h"
using namespace std;

class Objet {
protected:
    string nom;

public:
    Objet(string n);
    virtual ~Objet();

    virtual void utiliser(Personnage& p) = 0;
    virtual void afficher() const;
};




