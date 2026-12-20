// Projet M2 SIA2-IM - Partie Anis (P1)

#include "Image.h"

#include <iostream>
#include <iomanip>
#include <cmath>
#include <sstream>

Image::Image()
    : numero(0), titre(""), source(""), cout(0.0), acces('R'),
      categorie(""), chemin("")
{
}

Image::Image(int numero, const std::string& titre, const std::string& source,
             double cout, char acces, const std::string& categorie,
             const std::string& chemin)
    : numero(numero), titre(titre), source(source), cout(cout),
      acces(acces), categorie(categorie), chemin(chemin)
{
}

// ---------- Accesseurs ----------

int Image::getNumero() const { return numero; }
std::string Image::getTitre() const { return titre; }
std::string Image::getSource() const { return source; }
double Image::getCout() const { return cout; }
char Image::getAcces() const { return acces; }
std::string Image::getCategorie() const { return categorie; }
std::string Image::getChemin() const { return chemin; }

// ---------- Regles de validation ----------

bool Image::numeroValide(int n)
{
    return n > 0;
}

bool Image::titreValide(const std::string& t)
{
    // plusieurs mots : au moins deux mots separes par des espaces
    std::istringstream flux(t);
    std::string mot;
    int nbMots = 0;
    while (flux >> mot)
        nbMots++;
    return nbMots >= 2;
}

bool Image::sourceValide(const std::string& s)
{
    // un seul mot : non vide et sans espace
    return !s.empty() && s.find_first_of(" \t") == std::string::npos;
}

bool Image::coutValide(double c)
{
    return std::isfinite(c) && c >= 0.0;
}

bool Image::accesValide(char a)
{
    return a == 'T' || a == 'R';
}

bool Image::categorieValide(const std::string& c)
{
    return c == "Normal" || c == "Pneumonie";
}

// ---------- Modificateurs ----------

bool Image::setTitre(const std::string& t)
{
    if (!titreValide(t)) return false;
    titre = t;
    return true;
}

bool Image::setSource(const std::string& s)
{
    if (!sourceValide(s)) return false;
    source = s;
    return true;
}

bool Image::setCout(double c)
{
    if (!coutValide(c)) return false;
    cout = c;
    return true;
}

bool Image::setAcces(char a)
{
    if (!accesValide(a)) return false;
    acces = a;
    return true;
}

bool Image::setCategorie(const std::string& c)
{
    if (!categorieValide(c)) return false;
    categorie = c;
    return true;
}

bool Image::setChemin(const std::string& c)
{
    if (c.empty()) return false;
    chemin = c;
    return true;
}

bool Image::estValide() const
{
    return numeroValide(numero) && titreValide(titre) && sourceValide(source)
        && coutValide(cout) && accesValide(acces)
        && categorieValide(categorie) && !chemin.empty();
}

void Image::afficher() const
{
    // std:: obligatoire ici : "cout" est aussi le nom d'un attribut
    std::cout << "No " << numero
              << " | " << titre
              << " | source : " << source
              << " | cout : " << std::fixed << std::setprecision(2) << cout << " EUR"
              << " | acces : " << acces
              << " | " << categorie << std::endl;
}
