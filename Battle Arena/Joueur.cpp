

#include "Joueur.h"

Joueur::Joueur(string p, Personnage* perso) {
    pseudo = p;
    personnage = perso;
}

Joueur::~Joueur() {
    delete personnage;
}

void Joueur::afficherProfil() const {
    cout << "\n===== PROFIL JOUEUR =====" << endl;
    cout << "Pseudo : " << pseudo << endl;

    if (personnage != nullptr) {
        personnage->afficher();
    }
}

void Joueur::ajouterObjet(Objet* o) {
    inventaire.ajouter(o);
}

void Joueur::afficherInventaire() const {
    inventaire.afficher();
}

void Joueur::utiliserObjet(int position) {
    inventaire.utiliser(position);
}

Personnage* Joueur::obtenirPersonnage() {
    return personnage;
}

void Joueur::attaquer(Joueur& adversaire) {
    if (personnage != nullptr && adversaire.personnage != nullptr) {
        personnage->attaquer(*adversaire.personnage);
    }
}
