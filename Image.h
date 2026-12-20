// Projet M2 SIA2-IM - Partie Anis (P1)
// Classe Image : descripteur (fiche technique) d'une radiographie.

#ifndef IMAGE_H
#define IMAGE_H

#include <string>

class Image
{
private:
    int numero;             // identifiant unique dans la bibliotheque
    std::string titre;      // plusieurs mots
    std::string source;     // un seul mot
    double cout;            // en euros
    char acces;             // 'T' = tous, 'R' = restreint (niveau 1)
    std::string categorie;  // "Normal" ou "Pneumonie" (critere de selection)
    std::string chemin;     // chemin du fichier image

public:
    Image();
    Image(int numero, const std::string& titre, const std::string& source,
          double cout, char acces, const std::string& categorie,
          const std::string& chemin);

    // Accesseurs
    int getNumero() const;
    std::string getTitre() const;
    std::string getSource() const;
    double getCout() const;
    char getAcces() const;
    std::string getCategorie() const;
    std::string getChemin() const;

    // Modificateurs : retournent false si la valeur est refusee.
    // Pas de setNumero : le numero se change par Bibliotheque::changerNumero,
    // qui verifie qu'il reste unique.
    bool setTitre(const std::string& t);
    bool setSource(const std::string& s);
    bool setCout(double c);
    bool setAcces(char a);
    bool setCategorie(const std::string& c);
    bool setChemin(const std::string& c);

    bool estValide() const;
    void afficher() const;

    // Regles de validation, utilisables aussi pour verifier une saisie
    static bool numeroValide(int n);
    static bool titreValide(const std::string& t);
    static bool sourceValide(const std::string& s);
    static bool coutValide(double c);
    static bool accesValide(char a);
    static bool categorieValide(const std::string& c);
};

#endif
