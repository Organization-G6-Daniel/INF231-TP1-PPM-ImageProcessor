Projet INF231 - TP3 : Traitement d’images PPM (P3)
------------------------------------------------------------
Répartition du travail entre les 6 membres du groupe

Membres :

23V2130_GEROME_DONGMO-NGUEMO

24G2251_FELIX_LASKY_ZE_ZE

24G2123_keriane_kianelle_fokou_kelefack

24G2065_Denise_sindy_Kengne_Tagu

23V2224_ABAKAR_MOUSSA

24G2057_christian_Léopold_OBELE_BOUNOUGOU 

------------------------------------------------------------
ORGANISATION GÉNÉRALE
------------------------------------------------------------
Le projet a été réalisé en langage C et organisé de manière modulaire.
Chaque membre a participé à la programmation et au Teste.
L’objectif Du TP : concevoir un programme console capable de lire, modifier et sauvegarder des images au format PPM (P3).

Structure du code :
- main.c : boucle principale et saisie utilisateur
- command.c / command.h : interprétation des commandes
- ppm.c / ppm.h : traitement des images et opérations

------------------------------------------------------------
RÉPARTITION DÉTAILLÉE DES TÂCHES
------------------------------------------------------------

1️⃣ 23V2130_GEROME_DONGMO-NGUEMO
------------------------------------------------------------
Travail effectué :
- Étude du format PPM (P3) et conception initiale des structures Pixel et PPMImage
- Implémentation des fonctions principales : readPPM(), writePPM(), freePPM(), applyMedianFilter()
- Mise en place du menu interactif et gestion des tests de commandes
- Correction des erreurs de compilation et coordination du travail d’équipe

2️⃣  24G2251_FELIX_LASKY_ZE_ZE
------------------------------------------------------------
Travail effectué :
- Implémentation des fonctions : applyNegative(), cropImage(), convertToGrayscale()
- Gestion des macros MIN/MAX pour éviter les débordements de valeurs RGB
- Mise en place du menu interactif et gestion des tests de commandes
- Participation à la rédaction de la documentation explicative

3️⃣ 24G2123_keriane_kianelle_fokou_kelefack
------------------------------------------------------------
Travail effectué :
- Création du fichier command.c et ajout des commandes : size, gris, dom, neg, cut, fil, help, quit
- Gestion des arguments et appels de fonctions
- Amélioration de l’affichage et des messages d’erreur

4️⃣ 24G2065_Denise_sindy_Kengne_Tagu
------------------------------------------------------------
Travail effectué :
- Vérification de l’allocation mémoire (malloc/free) dans ppm.c
- Ajout de contrôles d’erreurs pour la lecture et l’écriture d’images
- Tests sur les cas limites et valeurs extrêmes

5️⃣ 23V2224_ABAKAR_MOUSSA
------------------------------------------------------------
Travail effectué :
- Rédaction des commentaires dans le code source (ppm.c et command.c)
- Préparation de la documentation PDF (explication du code ligne par ligne)
- Aide à la mise en forme du README et à la cohérence du projet

6️⃣ 24G2057_christian_Léopold_OBELE_BOUNOUGOU
------------------------------------------------------------
Travail effectué :
- Réalisation des tests sur plusieurs images PPM
- Vérification du bon fonctionnement de toutes les commandes (gris, dom, neg, cut, fil)
- Comparaison visuelle des images avant/après
Contribution estimée : 10%

------------------------------------------------------------
ORGANISATION DE L’IMPLÉMENTATION
------------------------------------------------------------
- Chaque membre a développé et testé sa partie individuellement avant intégration.
- < 23V2130_GEROME_DONGMO-NGUEMO > et < 24G2251_FELIX_LASKY_ZE_ZE >  av coordonné la fusion du code et corrigé les erreurs de compilation.
- Les tests finaux ont été effectués collectivement sur VS Code avec des images PPM d’exemple.

------------------------------------------------------------
CONSINGES D’EXÉCUTION
------------------------------------------------------------
Compilation :
    gcc main.c command.c ppm.c -o ppmviewer

Exécution :
    ./ppmviewer

Exemples de commandes :
    ppmviewer > size test.ppm
    ppmviewer > gris test.ppm
    ppmviewer > dom R 40 test.ppm
    ppmviewer > neg test.ppm
    ppmviewer > cut 50 100 30 80 test.ppm
    ppmviewer > fil test.ppm
    ppmviewer > quit

------------------------------------------------------------
RÉSUMÉ GÉNÉRAL
------------------------------------------------------------
Le projet a été réalisé sur une période de 5 jours.
Tous les membres ont participé à la programmation et aux tests.
23V2130_GEROME_DONGMO-NGUEMO  et 24G2251_FELIX_LASKY_ZE_ZE avont assuré les parties  les plus techniques .
Le résultat final est complet, fonctionnel et conforme aux attentes du TP.
