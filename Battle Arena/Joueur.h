#pragma once
#include <iostream>
#include <string>
#include "Personnage.h"
#include "Inventaire.h"

using namespace std;

class Joueur {
private:
    string pseudo;
    Personnage* personnage;
    Inventaire inventaire;

public:
    Joueur(string p, Personnage* perso);
    ~Joueur();

    void afficherProfil() const;
    void ajouterObjet(Objet* o);
    void afficherInventaire() const;
    void utiliserObjet(int position);
    void attaquer(Joueur& adversaire);
    Personnage* obtenirPersonnage();
};



