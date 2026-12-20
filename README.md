# Projet informatique M2 SIA2-IM

## Contribution individuelle - Anis Boukamcha (P1)

### 1. Présentation du projet

Ce projet universitaire consiste à développer une application en C++ permettant la gestion et le traitement d'une bibliothèque d'images.

Les images utilisées sont des radiographies thoraciques issues du dataset Chest X-Ray Images (Pneumonia) de Kaggle.

Ma contribution concerne trois éléments :

- La classe Image (descripteur d'une image).
- La bibliothèque d'images sous forme de liste simplement chaînée.
- Le calcul de l'histogramme d'une image (traitement d'image).

---

## 2. Organisation des fichiers

| Fichier | Description |
|---|---|
| Image.h / Image.cpp | Classe Image : descripteur d'une image |
| Bibliotheque.h / Bibliotheque.cpp | Bibliothèque d'images en liste simplement chaînée |
| Histogramme.h / Histogramme.cpp | Calcul, affichage et sauvegarde de l'histogramme |
| main_anis.cpp | Programme de tests individuels |

---

## 3. Classe Image

Caractéristiques imposées par le cahier des charges :

| Attribut | Type | Règle |
|---|---|---|
| numero | int | entier strictement positif, unique dans la bibliothèque |
| titre | string | plusieurs mots |
| source | string | un seul mot |
| cout | double | réel positif ou nul |
| acces | char | T (tous les utilisateurs) ou R (restreint au niveau 1) |

Caractéristiques ajoutées :

| Attribut | Type | Justification |
|---|---|---|
| categorie | string | Normal ou Pneumonie : critère de sélection d'une sous-liste |
| chemin | string | chemin du fichier image associé au descripteur |

Les attributs sont privés. Chaque modification passe par une méthode qui vérifie la valeur et la refuse si elle est incorrecte.

---

## 4. Bibliothèque (liste simplement chaînée)

| Méthode | Rôle |
|---|---|
| ajouter | Ajoute un descripteur en fin de liste, refuse un numéro déjà utilisé |
| supprimer | Supprime un descripteur et libère sa mémoire |
| rechercher / existe | Recherche un descripteur par son numéro |
| changerNumero | Modifie un numéro sans créer de doublon |
| taille / estVide | Nombre de descripteurs |
| afficher | Affiche tous les descripteurs |
| vider / destructeur | Libère toute la mémoire de la liste |
| getTete / setTete | Accès à la tête de liste pour le tri et les filtres |

La copie d'une bibliothèque est interdite pour éviter que deux objets libèrent les mêmes maillons.

Complexité : O(n) pour l'ajout, la recherche et la suppression ; O(1) pour la taille.

---

## 5. Histogramme

L'histogramme est calculé manuellement, sans fonction OpenCV de calcul : un tableau de 256 compteurs est rempli en parcourant chaque pixel de l'image en niveaux de gris.

Indicateurs calculés : niveau minimum, niveau maximum, moyenne, écart-type, mode.

OpenCV est utilisé pour la lecture des images (imread), le dessin (rectangle, line), l'affichage (imshow) et la sauvegarde (imwrite).

Complexité : O(H x L), où H est la hauteur et L la largeur de l'image.

---

## 6. Validation

- Image constante, image à deux niveaux, dégradé : résultats connus à l'avance.
- Image aléatoire : somme des cases égale au nombre de pixels et comparaison avec cv::calcHist (utilisée uniquement comme référence).
- Refus des images vides ou en couleur.
- Application sur une radiographie de chaque catégorie.
- Tests de la classe Image et de la liste chaînée : valeurs valides et invalides, doublons, suppressions.

Remarque : les descripteurs utilisés dans main_anis.cpp (titres, coûts, accès, chemins) sont uniquement des exemples de test. Les descripteurs définitifs seront fournis par le fichier de la bibliothèque.

---

## 7. Compilation et exécution

```powershell
g++ -std=c++17 -Wall -Wextra -Wpedantic main_anis.cpp Image.cpp Bibliotheque.cpp Histogramme.cpp -o anis.exe -IC:/msys64/ucrt64/include/opencv5 -LC:/msys64/ucrt64/lib -lopencv_highgui -lopencv_imgcodecs -lopencv_imgproc -lopencv_core
```

```powershell
.\anis.exe
.\anis.exe --sans-affichage
```

Exemple correspondant à mon installation Windows : les chemins doivent être adaptés à l'environnement de chaque utilisateur.

---

## 8. Dataset

Nom : Chest X-Ray Images (Pneumonia).

Source : https://www.kaggle.com/datasets/paultimothymooney/chest-xray-pneumonia

Le dataset n'est pas inclus dans ce dépôt. Organisation attendue :

    chest_xray/
    └── train/
        ├── NORMAL/
        └── PNEUMONIA/

---

## 9. État d'avancement

- [x] Classe Image.
- [x] Bibliothèque en liste simplement chaînée.
- [x] Histogramme.
- [x] Tests individuels.
- [ ] Intégration dans le projet commun.
- [ ] Documentation Doxygen.
- [ ] Finalisation du rapport.

---

## Auteur

Anis Boukamcha

Contribution : classe Image, bibliothèque chaînée, histogramme.
