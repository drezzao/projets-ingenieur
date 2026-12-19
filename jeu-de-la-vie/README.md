# Jeu de la Vie (C)

Automate cellulaire de Conway sur une grille torique (les bords sont reliés).

- Deux tampons mémoire (grille courante / suivante) échangés à chaque génération : pas de copie.
- Règles : une cellule vivante survit avec 2 ou 3 voisines, une cellule morte naît avec exactement 3.

```
make
./life 40 20 50     # largeur, hauteur, générations
```
