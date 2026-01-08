# Projet Traitement Images et Videos
###### Yannick Ancel, Arthur Coquet, Isidore Gomendy, Tho Huy Hoang et Marie Revol

## Méthode utilisée

**1. Vérification de la résolution de l'image**

Nous commençons par vérifier que le scan est de même résolution que notre scan de référence. Si non, nous redimensionnons toutes nos captures des pictogrammes et nom de taille (small, medium, large) pour que le template matching qui se fait pixel par pixel puisse fonctionner.

**2. Calcul de l'angle et rotation de l'image si besoin**

Nous capturons les croix dans les angles de l'image a l'aide de la fonction template matching, nous calculons l'angle entre la droite formée entre les deux croix et une droite verticale et nous rotationnons le scan de l'angle (a-35,2°), où a désigne la valeur de l'angle actuellement calculé.

**3. Récupération du numéro de scripteur**

Nous récupérons ensuite le bandeau en haut à droite à l'aide des coordonnées, puis nous le divisons en le nombre de cases qu'il posséde au maximum. Ensuite, nous parcourons chaque portion du bandeau et regardons la couleur de l'image binarisée, si il s'agit de noir on considère qu'il n'y a pas de carré et s'il y a du blanc on ajoute au résultat la puissance de 2 correspondante au numéro de la case.

**4. Extraction des imagettes**

Nous binarisons le scan et faisons un template matching avec un carré blanc pour récupérer chaque imagette et nous stockons sa position sur le scan (ligne, colomne).

**5. Extraction des noms des pictogrammes**

Pour cette étape nous faisons un template matching entre le scan et nos captures d'écran de chaque pictogramme afin de récupérer le nom pour chaque imagette de la ligne.

**6. Extraction des tailles**

Comme pour l'étape précédente, nous faisons un template matching pour récupérer le taille (si elle est présente) de chaque imagette de la ligne.

**7. Ecriture dans un fichier texte**

Enfin, nous reportons toutes les données colléctées sur chaque imagette (nom du pictogramme, taille, numéro de scripteur...) dans un fichier texte du même nom que l'imagette PNG.

## Performances

### Taux de succès

|                    | Taille de la base  | Nombre d'éléments bien traités | Taux de succès |
|--------------------|:------------------:|:------------------------------:|:--------------:|
|Base d'images       | 806                | 793                            |98,39 %         |
|Base de test finale | 12                 | 0                              |0 %             |

### Qualité de l'extraction

Lors du test de la base d'images 13 scans contenant des imagettes à extraire n'ont pas été traités.



