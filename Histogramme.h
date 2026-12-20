// Projet M2 SIA2-IM - Partie Anis (P1)
// Histogramme d'une image en niveaux de gris (256 niveaux).
// Le calcul est fait a la main, OpenCV sert a lire, dessiner et afficher.

#ifndef HISTOGRAMME_H
#define HISTOGRAMME_H

#include <string>
#include <opencv2/core.hpp>

class Histogramme
{
private:
    int valeurs[256];   // valeurs[n] = nombre de pixels de niveau n
    int nbPixels;

public:
    Histogramme();

    bool calculer(const cv::Mat& image);
    bool calculerDepuisFichier(const std::string& chemin);

    int getValeur(int niveau) const;
    int getNbPixels() const;

    int niveauMin() const;
    int niveauMax() const;
    double moyenne() const;
    double ecartType() const;
    int mode() const;           // niveau le plus frequent

    cv::Mat dessiner(int largeur = 512, int hauteur = 300) const;
    void afficher(const std::string& titreFenetre) const;
    bool sauvegarderImage(const std::string& fichier) const;
    bool sauvegarderCSV(const std::string& fichier) const;
};

#endif
