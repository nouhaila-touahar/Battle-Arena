
#include "Jeu.h"
#include "Guerrier.h"
#include "Mage.h"
#include "Archer.h"
#include "Potion.h"
#include "Arme.h"
#include "Gobelin.h"
#include "Dragon.h"

Jeu::Jeu() {
    joueur = nullptr;
}

Jeu::~Jeu() {
    delete joueur;
}

void Jeu::choisirPersonnage() {
    int choix;

    cout << "\n===== BATTLE ARENA =====" << endl;
    cout << "Choisissez votre personnage :" << endl;
    cout << "1. Guerrier" << endl;
    cout << "2. Mage" << endl;
    cout << "3. Archer" << endl;
    cout << "Votre choix : ";
    cin >> choix;

    if (choix == 1) {
        joueur = new Joueur("Player", new Guerrier("Thor"));
    }
    else if (choix == 2) {
        joueur = new Joueur("Player", new Mage("Merlin"));
    }
    else if (choix == 3) {
        joueur = new Joueur("Player", new Archer("Legolas"));
    }
    else {
        cout << "Choix invalide ! Guerrier selectionne par defaut." << endl;
        joueur = new Joueur("Player", new Guerrier("Thor"));
    }

    joueur->ajouterObjet(new Potion("Potion de vie", 30));
    joueur->ajouterObjet(new Arme("Epee magique", 15));
}

void Jeu::afficherMenu() {
    cout << "\n========== BATTLE ARENA ==========" << endl;
    cout << "1. Afficher mon profil" << endl;
    cout << "2. Afficher mon inventaire" << endl;
    cout << "3. Utiliser un objet" << endl;
    cout << "4. Combattre un Gobelin" << endl;
    cout << "5. Combattre un Dragon" << endl;
    cout << "0. Quitter" << endl;
    cout << "Votre choix : ";
}

void Jeu::lancer() {
    choisirPersonnage();

    int choix;

    do {
        afficherMenu();
        cin >> choix;

        switch (choix) {

        case 1:
            joueur->afficherProfil();
            break;

        case 2:
            joueur->afficherInventaire();
            break;

        case 3: {
            int position;
            joueur->afficherInventaire();

            cout << "Numero de l'objet : ";
            cin >> position;

            joueur->utiliserObjet(position);
            break;
        }

        case 4: {
            if (joueur->obtenirPersonnage()->estMort()) {
                cout << "Votre personnage est KO ! Utilisez une potion." << endl;
                break;
            }

            Gobelin monstre("Gobby");
            Combat combat(joueur->obtenirPersonnage(), &monstre);

            combat.commencer();
            combat.afficherResultat();
            break;
        }

        case 5: {
            if (joueur->obtenirPersonnage()->estMort()) {
                cout << "Votre personnage est KO ! Utilisez une potion." << endl;
                break;
            }

            Dragon monstre("Smaug");
            Combat combat(joueur->obtenirPersonnage(), &monstre);

            combat.commencer();
            combat.afficherResultat();
            break;
        }

        case 0:
            cout << "Merci d'avoir joue a Battle Arena !" << endl;
            break;

        default:
            cout << "Choix invalide !" << endl;
            break;
        }

    } while (choix != 0);
}
