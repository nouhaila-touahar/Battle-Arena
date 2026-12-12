#pragma once
class Personnage;

class CapaciteMagique {
public:
    virtual void lancerSort(Personnage& cible) = 0;
    virtual ~CapaciteMagique() {}
};


