
#include "Combat.h"
#include "Guerrier.h"
#include "Mage.h"
#include "Archer.h"

Combat::Combat(Personnage* j, Personnage* m) {
    joueur = j;
    monstre = m;
}

bool Combat::estVivant(Personnage* p) {
    return p != nullptr && !p->estMort();
}



void Combat::commencer() {

    cout << "\n===== DEBUT DU COMBAT =====" << endl;

    if (joueur == nullptr || monstre == nullptr) {
        cout << "Personnage invalide !" << endl;
        return;
    }

    int tour = 1;

    while (estVivant(joueur) && estVivant(monstre)) {

        cout << "\n===== TOUR " << tour << " =====" << endl;

        
        Guerrier* guerrier = dynamic_cast<Guerrier*>(joueur);
        Mage* mage = dynamic_cast<Mage*>(joueur);
        Archer* archer = dynamic_cast<Archer*>(joueur);

        if (guerrier != nullptr) {
            guerrier->coupPuissant(*monstre);
        }
        else if (mage != nullptr) {
            mage->lancerSort(*monstre);
        }
        else if (archer != nullptr) {
            archer->tirer(*monstre);
        }
        else {
            joueur->attaquer(*monstre);
        }

        if (!estVivant(monstre)) {
            cout << "Victoire ! Le monstre est vaincu !" << endl;
            break;
        }

        
        monstre->attaquer(*joueur);

        if (!estVivant(joueur)) {
            cout << "Vous avez perdu le combat !" << endl;
            break;
        }

        tour++;
    }
}


void Combat::afficherResultat() {

    cout << "\n===== RESULTAT DU COMBAT =====" << endl;

    cout << "\n--- JOUEUR ---" << endl;
    joueur->afficher();

    cout << "\n--- MONSTRE ---" << endl;
    monstre->afficher();
}
