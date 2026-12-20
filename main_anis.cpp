// Projet M2 SIA2-IM - Partie Anis (P1)
// Tests de la classe Image, de la liste chainee et de l'histogramme.
//
// Compilation (MSYS2 UCRT64, a adapter) :
// g++ -std=c++17 -Wall -Wextra -Wpedantic main_anis.cpp Image.cpp Bibliotheque.cpp
//     Histogramme.cpp -o anis.exe -IC:/Users/MSI/MSYS2/ucrt64/include/opencv5
//     -LC:/Users/MSI/MSYS2/ucrt64/lib -lopencv_highgui -lopencv_imgcodecs
//     -lopencv_imgproc -lopencv_core
//
// Execution : .\anis.exe                  (avec affichage des fenetres)
//             .\anis.exe --sans-affichage

#include "Image.h"
#include "Bibliotheque.h"
#include "Histogramme.h"

#include <iostream>
#include <string>
#include <filesystem>
#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>

using namespace std;
namespace fs = std::filesystem;

int nbReussis = 0;
int nbEchecs = 0;

void verifier(const string& nom, bool condition)
{
    cout << (condition ? "  [OK]    " : "  [ECHEC] ") << nom << endl;
    if (condition)
        nbReussis++;
    else
        nbEchecs++;
}

// ---------------------------------------------------------------
// 1. Classe Image
// ---------------------------------------------------------------
void testerImage()
{
    cout << "\n=== Test 1 : classe Image ===" << endl;

    Image img(1, "Radio thorax normale", "Kaggle", 12.5, 'T', "Normal", "a.jpeg");
    verifier("image correcte valide", img.estValide());
    verifier("getters", img.getNumero() == 1 && img.getCout() == 12.5
                        && img.getAcces() == 'T');

    verifier("source de deux mots refusee", !img.setSource("Kaggle Paul"));
    verifier("source inchangee apres refus", img.getSource() == "Kaggle");
    verifier("cout negatif refuse", !img.setCout(-3.0));
    verifier("acces 'X' refuse", !img.setAcces('X'));
    verifier("categorie inconnue refusee", !img.setCategorie("Covid"));
    verifier("titre vide refuse", !img.setTitre("   "));
    verifier("titre d'un seul mot refuse", !img.setTitre("Radio"));
    verifier("titre de deux mots accepte", img.setTitre("Radio thorax"));

    Image numeroZero(0, "Radio thorax", "Kaggle", 1.0, 'T', "Normal", "a.jpeg");
    verifier("numero 0 refuse", !numeroZero.estValide());

    verifier("modification correcte", img.setCout(40.0) && img.getCout() == 40.0);

    Image vide;
    verifier("image par defaut non valide", !vide.estValide());
}

// ---------------------------------------------------------------
// 2. Liste chainee
// ---------------------------------------------------------------
void testerBibliotheque()
{
    cout << "\n=== Test 2 : bibliotheque (liste chainee) ===" << endl;

    Bibliotheque biblio;
    verifier("liste vide au depart", biblio.estVide() && biblio.taille() == 0);

    Image a(1, "Radio normale 1", "Kaggle", 0.0, 'T', "Normal", "n1.jpeg");
    Image b(2, "Radio pneumonie 1", "Kaggle", 50.0, 'R', "Pneumonie", "p1.jpeg");
    Image c(3, "Radio normale 2", "Kaggle", 150.0, 'T', "Normal", "n2.jpeg");

    verifier("ajout 1", biblio.ajouter(a));
    verifier("ajout 2", biblio.ajouter(b));
    verifier("ajout 3", biblio.ajouter(c));
    verifier("taille = 3", biblio.taille() == 3);

    verifier("ordre conserve (1, 2, 3)",
             biblio.getTete()->image.getNumero() == 1
             && biblio.getTete()->suivant->image.getNumero() == 2
             && biblio.getTete()->suivant->suivant->image.getNumero() == 3);

    Image doublon(2, "Autre radio", "Kaggle", 1.0, 'T', "Normal", "x.jpeg");
    verifier("doublon de numero refuse", !biblio.ajouter(doublon));
    verifier("image invalide refusee", !biblio.ajouter(Image()));
    verifier("taille toujours 3", biblio.taille() == 3);

    verifier("recherche numero 2", biblio.rechercher(2) != nullptr
             && biblio.rechercher(2)->getTitre() == "Radio pneumonie 1");
    verifier("recherche numero absent", biblio.rechercher(99) == nullptr);

    // modification via le pointeur retourne
    biblio.rechercher(3)->setCout(80.0);
    verifier("modification dans la liste", biblio.rechercher(3)->getCout() == 80.0);

    verifier("changer numero 3 -> 2 refuse (deja pris)", !biblio.changerNumero(3, 2));
    verifier("changer numero 3 -> 0 refuse", !biblio.changerNumero(3, 0));
    verifier("changer numero absent refuse", !biblio.changerNumero(99, 7));
    verifier("changer numero 3 -> 7 accepte", biblio.changerNumero(3, 7)
             && biblio.existe(7) && !biblio.existe(3)
             && biblio.rechercher(7)->getCout() == 80.0);
    biblio.changerNumero(7, 3);

    verifier("suppression au milieu", biblio.supprimer(2) && biblio.taille() == 2
             && !biblio.existe(2));
    verifier("suppression en tete", biblio.supprimer(1)
             && biblio.getTete()->image.getNumero() == 3);
    verifier("suppression numero absent", !biblio.supprimer(42));
    verifier("suppression du dernier", biblio.supprimer(3) && biblio.estVide());

    biblio.ajouter(a);
    biblio.ajouter(b);
    biblio.vider();
    verifier("vider()", biblio.estVide() && biblio.taille() == 0);

    // reutilisation apres vidage
    verifier("ajout apres vidage", biblio.ajouter(c) && biblio.taille() == 1);

    cout << "  Contenu final :" << endl << "  ";
    biblio.afficher();
}

// ---------------------------------------------------------------
// 3. Histogramme sur des images dont on connait le resultat
// ---------------------------------------------------------------
void testerHistogramme()
{
    cout << "\n=== Test 3 : histogramme (validation) ===" << endl;

    Histogramme h;
    verifier("image vide refusee", !h.calculer(cv::Mat()));

    cv::Mat couleur(10, 10, CV_8UC3, cv::Scalar(0, 0, 0));
    verifier("image couleur refusee", !h.calculer(couleur));

    // Image constante 100x50 a 128 : un seul pic
    cv::Mat constante(50, 100, CV_8UC1, cv::Scalar(128));
    h.calculer(constante);
    verifier("constante : 5000 pixels au niveau 128", h.getValeur(128) == 5000);
    verifier("constante : min = max = mode = 128",
             h.niveauMin() == 128 && h.niveauMax() == 128 && h.mode() == 128);
    verifier("constante : moyenne 128, ecart-type 0",
             h.moyenne() == 128.0 && h.ecartType() == 0.0);

    // Image moitie noire / moitie blanche
    cv::Mat deux(40, 40, CV_8UC1, cv::Scalar(0));
    deux(cv::Rect(20, 0, 20, 40)).setTo(255);
    h.calculer(deux);
    verifier("deux niveaux : 800 pixels a 0 et a 255",
             h.getValeur(0) == 800 && h.getValeur(255) == 800);
    verifier("deux niveaux : moyenne 127.5, ecart-type 127.5",
             h.moyenne() == 127.5 && h.ecartType() == 127.5);

    // Degrade : chaque niveau 0..255 apparait exactement 4 fois
    cv::Mat degrade(4, 256, CV_8UC1);
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 256; j++)
            degrade.at<unsigned char>(i, j) = static_cast<unsigned char>(j);
    h.calculer(degrade);
    bool tousAQuatre = true;
    for (int n = 0; n < 256; n++)
        if (h.getValeur(n) != 4)
            tousAQuatre = false;
    verifier("degrade : 4 pixels par niveau", tousAQuatre);

    // Somme des cases = nombre de pixels, et comparaison avec OpenCV
    cv::Mat aleatoire(300, 400, CV_8UC1);
    cv::randu(aleatoire, 0, 256);
    h.calculer(aleatoire);

    long somme = 0;
    for (int n = 0; n < 256; n++)
        somme += h.getValeur(n);
    verifier("somme des cases = 120000 pixels", somme == 120000);

    // reference : cv::calcHist (utilisee seulement pour la validation)
    cv::Mat reference;
    int taille = 256;
    float plage[] = {0, 256};
    const float* plages[] = {plage};
    int canal = 0;
    cv::calcHist(&aleatoire, 1, &canal, cv::Mat(), reference, 1, &taille, plages);

    bool identique = true;
    for (int n = 0; n < 256; n++)
        if (h.getValeur(n) != static_cast<int>(reference.at<float>(n)))
            identique = false;
    verifier("identique a cv::calcHist sur image aleatoire", identique);
}

// ---------------------------------------------------------------
// 4. Histogramme d'une vraie radiographie (si le dataset est present)
// ---------------------------------------------------------------
string premiereRadio(const string& categorie)
{
    fs::path dossier = "chest_xray/train/" + categorie;
    if (!fs::is_directory(dossier))
        dossier = "chest_xray/chest_xray/train/" + categorie;
    if (!fs::is_directory(dossier))
        return "";

    string choisi;
    for (const auto& f : fs::directory_iterator(dossier))
    {
        string ext = f.path().extension().string();
        if (f.is_regular_file() && (ext == ".jpeg" || ext == ".jpg"))
            if (choisi.empty() || f.path().string() < choisi)
                choisi = f.path().string();
    }
    return choisi;
}

void histogrammeRadio(const string& categorie, bool affichage)
{
    string chemin = premiereRadio(categorie);
    if (chemin.empty())
    {
        cout << "  " << categorie << " : dataset absent, test ignore." << endl;
        return;
    }

    Histogramme h;
    if (!h.calculerDepuisFichier(chemin))
    {
        verifier(categorie + " : lecture de " + chemin, false);
        return;
    }

    fs::create_directories("resultats_anis");
    h.sauvegarderImage("resultats_anis/histogramme_" + categorie + ".png");
    h.sauvegarderCSV("resultats_anis/histogramme_" + categorie + ".csv");

    cout << "  " << categorie << " (" << chemin << ")" << endl
         << "    pixels : " << h.getNbPixels()
         << " | min : " << h.niveauMin() << " | max : " << h.niveauMax()
         << " | moyenne : " << h.moyenne() << " | ecart-type : " << h.ecartType()
         << " | mode : " << h.mode() << endl;
    verifier(categorie + " : histogramme calcule", h.getNbPixels() > 0);

    if (affichage)
        h.afficher("Histogramme " + categorie + " (espace pour continuer)");
}

int main(int argc, char* argv[])
{
    bool affichage = !(argc > 1 && string(argv[1]) == "--sans-affichage");

    cout << "PROJET M2 - PARTIE ANIS : Image, Bibliotheque, Histogramme" << endl;

    testerImage();
    testerBibliotheque();
    testerHistogramme();

    cout << "\n=== Test 4 : radiographies reelles ===" << endl;
    histogrammeRadio("NORMAL", affichage);
    histogrammeRadio("PNEUMONIA", affichage);

    cout << "\nBILAN : " << nbReussis << " reussi(s), " << nbEchecs << " echec(s)" << endl;
    return nbEchecs == 0 ? 0 : 1;
}
