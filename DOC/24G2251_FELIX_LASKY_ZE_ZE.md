Nom : ZE ZE FELIX LASKY
Matricule : 24G2251
Groupe : TP1 – PPM Image Processor
Matière : INF231


------------------------------------------------------------
OBJECTIF GÉNÉRAL DU PROJET
------------------------------------------------------------
Développer en langage C un programme console permettant de manipuler des images au format PPM (P3).
L’application permet plusieurs opérations : lecture, affichage, conversion en gris, négatif, découpage et filtrage.

------------------------------------------------------------
RÔLE ET TÂCHES PERSONNELLES
------------------------------------------------------------
J’ai principalement participé à la compréhension du fonctionnement du format PPM (P3) et à l’implémentation de certaines fonctions du fichier ppm.c. 
J’ai également aidé à la correction des erreurs de compilation et à la mise en place du menu interactif (commande -> fonction).

------------------------------------------------------------
FONCTIONS RÉALISÉES 
------------------------------------------------------------
Fonction : convertToGrayscale()
→ Calcule la moyenne (r+g+b)/3 pour chaque pixel, et met cette valeur sur les 3 canaux.

Fonction : applyNegative()
→ Inverse la couleur de chaque pixel (255 - valeur). Permet d’obtenir un effet négatif.

Fonction : cropImage()
→ Découpe une partie d’image selon les coordonnées saisies par l’utilisateur.

------------------------------------------------------------
DIFFICULTÉS RENCONTRÉES
------------------------------------------------------------
- Difficulté à lire le format PPM au début (gestion des espaces et sauts de ligne)
- Confusion entre __min / __max et macros standard MIN/MAX
- Problème d’allocation mémoire corrigé dans freePPM()
- Manque de clarté sur l’ordre des arguments pour certaines commandes

------------------------------------------------------------
COMPÉTENCES ET APPRENTISSAGES
------------------------------------------------------------
Ce projet m’a permis de renforcer mes compétences en langage C, particulièrement sur :
- La manipulation des fichiers texte (fopen, fscanf, fprintf)
- La gestion dynamique de la mémoire avec malloc et free
- La structuration modulaire d’un programme
- Le travail en équipe sur un projet structuré

------------------------------------------------------------
CONCLUSION
------------------------------------------------------------
Toutes les fonctionnalités du TP ont été implémentées et testées avec succès.
Le programme fonctionne correctement sur plusieurs images PPM.
Je considère que mes objectifs personnels ont été atteints pour ce TP.
