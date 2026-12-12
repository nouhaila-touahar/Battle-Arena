#pragma once
class Personnage;

class CombatADistance {
public:
    virtual void tirer(Personnage& cible) = 0;
    virtual ~CombatADistance() {}
};



