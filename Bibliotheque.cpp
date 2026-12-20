// Projet M2 SIA2-IM - Partie Anis (P1)

#include "Bibliotheque.h"

#include <iostream>

Bibliotheque::Bibliotheque() : tete(nullptr), nombre(0)
{
}

Bibliotheque::~Bibliotheque()
{
    vider();
}

// Ajout en fin de liste pour garder l'ordre de saisie.
// Le meme parcours sert a verifier que le numero n'existe pas deja.
bool Bibliotheque::ajouter(const Image& image)
{
    if (!image.estValide())
        return false;

    Noeud* precedent = nullptr;
    Noeud* courant = tete;
    while (courant != nullptr)
    {
        if (courant->image.getNumero() == image.getNumero())
            return false;              // numero deja utilise
        precedent = courant;
        courant = courant->suivant;
    }

    Noeud* nouveau = new Noeud{image, nullptr};

    if (precedent == nullptr)
        tete = nouveau;                // liste vide
    else
        precedent->suivant = nouveau;

    nombre++;
    return true;
}

bool Bibliotheque::supprimer(int numero)
{
    Noeud* precedent = nullptr;
    Noeud* courant = tete;

    while (courant != nullptr && courant->image.getNumero() != numero)
    {
        precedent = courant;
        courant = courant->suivant;
    }

    if (courant == nullptr)
        return false;                  // numero introuvable

    if (precedent == nullptr)
        tete = courant->suivant;       // suppression en tete
    else
        precedent->suivant = courant->suivant;

    delete courant;
    nombre--;
    return true;
}

Image* Bibliotheque::rechercher(int numero)
{
    for (Noeud* p = tete; p != nullptr; p = p->suivant)
        if (p->image.getNumero() == numero)
            return &p->image;
    return nullptr;
}

const Image* Bibliotheque::rechercher(int numero) const
{
    for (const Noeud* p = tete; p != nullptr; p = p->suivant)
        if (p->image.getNumero() == numero)
            return &p->image;
    return nullptr;
}

bool Bibliotheque::existe(int numero) const
{
    return rechercher(numero) != nullptr;
}

// Le numero doit rester unique : on refuse un numero deja pris.
bool Bibliotheque::changerNumero(int ancien, int nouveau)
{
    if (!Image::numeroValide(nouveau))
        return false;

    Image* image = rechercher(ancien);
    if (image == nullptr)
        return false;
    if (ancien == nouveau)
        return true;
    if (existe(nouveau))
        return false;

    *image = Image(nouveau, image->getTitre(), image->getSource(),
                   image->getCout(), image->getAcces(),
                   image->getCategorie(), image->getChemin());
    return true;
}

int Bibliotheque::taille() const
{
    return nombre;
}

bool Bibliotheque::estVide() const
{
    return tete == nullptr;
}

void Bibliotheque::afficher() const
{
    if (estVide())
    {
        std::cout << "Bibliotheque vide." << std::endl;
        return;
    }
    for (const Noeud* p = tete; p != nullptr; p = p->suivant)
        p->image.afficher();
    std::cout << nombre << " image(s)." << std::endl;
}

void Bibliotheque::vider()
{
    while (tete != nullptr)
    {
        Noeud* aSupprimer = tete;
        tete = tete->suivant;
        delete aSupprimer;
    }
    nombre = 0;
}

Noeud* Bibliotheque::getTete() const
{
    return tete;
}

// Apres un tri ou une reorganisation, les maillons sont les memes :
// seul l'ordre change, donc on recompte simplement.
void Bibliotheque::setTete(Noeud* nouvelleTete)
{
    tete = nouvelleTete;
    nombre = 0;
    for (Noeud* p = tete; p != nullptr; p = p->suivant)
        nombre++;
}
