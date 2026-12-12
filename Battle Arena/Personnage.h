#pragma once
#include <iostream>
#include <string>
using namespace std;

class Personnage {

protected:
    string nom;
    int pv;
    int attaque;
    int defense;

private:
    static int compteur;

public:
    Personnage(string n, int p, int a, int d);
    Personnage(const Personnage& p);
    virtual ~Personnage();

    virtual void attaquer(Personnage& cible) = 0;
    bool estMort() const;
    void recevoirDegats(int degats);
    void soigner(int quantite);
    void soigner(int quantite, string message);
    virtual void afficher() const;
    void augmenterAttaque(int bonus);
    static void afficherCompteur();

};

