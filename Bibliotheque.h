// Projet M2 SIA2-IM - Partie Anis (P1)
// Bibliotheque d'images sous forme de liste simplement chainee.

#ifndef BIBLIOTHEQUE_H
#define BIBLIOTHEQUE_H

#include "Image.h"

struct Noeud
{
    Image image;
    Noeud* suivant;
};

class Bibliotheque
{
private:
    Noeud* tete;
    int nombre;

public:
    Bibliotheque();
    ~Bibliotheque();

    // Copie interdite : deux listes partageraient les memes maillons
    Bibliotheque(const Bibliotheque&) = delete;
    Bibliotheque& operator=(const Bibliotheque&) = delete;

    bool ajouter(const Image& image);
    bool supprimer(int numero);
    Image* rechercher(int numero);
    const Image* rechercher(int numero) const;
    bool existe(int numero) const;
    bool changerNumero(int ancien, int nouveau);

    int taille() const;
    bool estVide() const;
    void afficher() const;
    void vider();

    // Acces direct a la tete (tri, filtres, sauvegarde des autres parties)
    Noeud* getTete() const;
    void setTete(Noeud* nouvelleTete);
};

#endif
