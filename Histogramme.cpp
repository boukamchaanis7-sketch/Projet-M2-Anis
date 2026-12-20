// Projet M2 SIA2-IM - Partie Anis (P1)

#include "Histogramme.h"

#include <cmath>
#include <fstream>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/highgui.hpp>

Histogramme::Histogramme() : nbPixels(0)
{
    for (int n = 0; n < 256; n++)
        valeurs[n] = 0;
}

// Parcours de tous les pixels : on incremente la case du niveau lu.
bool Histogramme::calculer(const cv::Mat& image)
{
    if (image.empty() || image.type() != CV_8UC1)
        return false;

    for (int n = 0; n < 256; n++)
        valeurs[n] = 0;

    for (int i = 0; i < image.rows; i++)
    {
        const unsigned char* ligne = image.ptr<unsigned char>(i);
        for (int j = 0; j < image.cols; j++)
            valeurs[ligne[j]]++;
    }

    nbPixels = image.rows * image.cols;
    return true;
}

bool Histogramme::calculerDepuisFichier(const std::string& chemin)
{
    cv::Mat image = cv::imread(chemin, cv::IMREAD_GRAYSCALE);
    return calculer(image);
}

int Histogramme::getValeur(int niveau) const
{
    if (niveau < 0 || niveau > 255)
        return 0;
    return valeurs[niveau];
}

int Histogramme::getNbPixels() const
{
    return nbPixels;
}

int Histogramme::niveauMin() const
{
    for (int n = 0; n < 256; n++)
        if (valeurs[n] > 0)
            return n;
    return -1;   // histogramme vide
}

int Histogramme::niveauMax() const
{
    for (int n = 255; n >= 0; n--)
        if (valeurs[n] > 0)
            return n;
    return -1;
}

double Histogramme::moyenne() const
{
    if (nbPixels == 0)
        return 0.0;

    double somme = 0.0;
    for (int n = 0; n < 256; n++)
        somme += static_cast<double>(n) * valeurs[n];
    return somme / nbPixels;
}

double Histogramme::ecartType() const
{
    if (nbPixels == 0)
        return 0.0;

    double m = moyenne();
    double somme = 0.0;
    for (int n = 0; n < 256; n++)
        somme += (n - m) * (n - m) * valeurs[n];
    return std::sqrt(somme / nbPixels);
}

int Histogramme::mode() const
{
    if (nbPixels == 0)
        return -1;

    int meilleur = 0;
    for (int n = 1; n < 256; n++)
        if (valeurs[n] > valeurs[meilleur])
            meilleur = n;
    return meilleur;
}

// Une barre bleue par niveau de gris, hauteur proportionnelle au plus grand pic.
// Sous le graphe, une bande montre le degrade de 0 (noir) a 255 (blanc).
cv::Mat Histogramme::dessiner(int largeur, int hauteur) const
{
    const int bande = 15;
    cv::Mat dessin(hauteur + bande, largeur, CV_8UC3, cv::Scalar(255, 255, 255));

    double largeurBarre = static_cast<double>(largeur) / 256.0;

    for (int n = 0; n < 256; n++)
    {
        int x1 = static_cast<int>(n * largeurBarre);
        int x2 = static_cast<int>((n + 1) * largeurBarre) - 1;
        if (x2 < x1)
            x2 = x1;
        cv::rectangle(dessin, cv::Point(x1, hauteur), cv::Point(x2, hauteur + bande - 1),
                      cv::Scalar(n, n, n), cv::FILLED);
    }

    int pic = 0;
    for (int n = 0; n < 256; n++)
        if (valeurs[n] > pic)
            pic = valeurs[n];
    if (pic == 0)
        return dessin;

    for (int n = 0; n < 256; n++)
    {
        int h = static_cast<int>(std::lround(
                    static_cast<double>(valeurs[n]) / pic * (hauteur - 10)));
        if (h == 0)
            continue;
        int x1 = static_cast<int>(n * largeurBarre);
        int x2 = static_cast<int>((n + 1) * largeurBarre) - 1;
        if (x2 < x1)
            x2 = x1;
        cv::rectangle(dessin, cv::Point(x1, hauteur - 1),
                      cv::Point(x2, hauteur - h),
                      cv::Scalar(200, 120, 40), cv::FILLED);
    }

    // trait de la moyenne en rouge
    int xMoy = static_cast<int>(moyenne() * largeurBarre);
    cv::line(dessin, cv::Point(xMoy, 0), cv::Point(xMoy, hauteur - 1),
             cv::Scalar(0, 0, 255), 2);

    return dessin;
}

void Histogramme::afficher(const std::string& titreFenetre) const
{
    cv::namedWindow(titreFenetre, cv::WINDOW_AUTOSIZE);
    cv::imshow(titreFenetre, dessiner());
    cv::waitKey(0);

    // Avec OpenCV + Qt, la fenetre peut deja etre fermee (croix) :
    // destroyWindow lance alors une exception, qu'on ignore.
    try
    {
        cv::destroyWindow(titreFenetre);
    }
    catch (const cv::Exception&)
    {
    }
}

bool Histogramme::sauvegarderImage(const std::string& fichier) const
{
    return cv::imwrite(fichier, dessiner());
}

bool Histogramme::sauvegarderCSV(const std::string& fichier) const
{
    std::ofstream sortie(fichier);
    if (!sortie)
        return false;

    sortie << "niveau;nombre_pixels\n";
    for (int n = 0; n < 256; n++)
        sortie << n << ';' << valeurs[n] << '\n';
    return true;
}
