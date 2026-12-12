#pragma once
#include <iostream>
#include "Joueur.h"
#include "Combat.h"
#include "Gobelin.h"
#include "Dragon.h"

using namespace std;

class Jeu {
private:
    Joueur* joueur;

public:
    Jeu();
    ~Jeu();
    void choisirPersonnage();
    void afficherMenu();
    void lancer();
};



