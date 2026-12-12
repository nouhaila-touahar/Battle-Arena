
#include "Personnage.h"

int Personnage::compteur = 0;

Personnage::Personnage(string n, int p, int a, int d) {
    nom = n;
    pv = p;
    attaque = a;
    defense = d;
    compteur++;
}

Personnage::Personnage(const Personnage& p) {
    nom = p.nom;
    pv = p.pv;
    attaque = p.attaque;
    defense = p.defense;
    compteur++;
}

Personnage::~Personnage() {
    compteur--;
}

void Personnage::recevoirDegats(int degats) {
    int resultat = degats - defense;

    if (resultat < 0)
        resultat = 0;

    pv -= resultat;

    if (pv < 0)
        pv = 0;

    cout << nom << " recoit " << resultat << " degats." << endl;
}

void Personnage::soigner(int quantite) {
    pv += quantite;
    cout << nom << " est soigne." << endl;
}

void Personnage::soigner(int quantite, string message) {
    pv += quantite;
    cout << message << endl;
    cout << nom << " est soigne de " << quantite << " PV." << endl;
}

void Personnage::afficher() const {
    cout << "Nom : " << nom << endl;
    cout << "PV : " << pv << endl;
    cout << "Attaque : " << attaque << endl;
    cout << "Defense : " << defense << endl;
}

void Personnage::afficherCompteur() {
    cout << "Nombre de personnages : " << compteur << endl;
}

bool Personnage::estMort() const {
    return pv <= 0;
}

void Personnage::augmenterAttaque(int bonus) {
    attaque += bonus;
    cout << nom << " augmente son attaque de " << bonus << " points !" << endl;
}
