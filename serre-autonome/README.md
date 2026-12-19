# Serre autonome (projet technique, 2024-2025)

Projet mené de la définition du besoin à la mise en service.

## Objectif
Maintenir automatiquement des conditions de culture correctes (température, humidité, luminosité) sans intervention humaine.

## Architecture
- Capteurs : température, humidité, luminosité.
- Actionneurs : arrosage, ventilation.
- Microcontrôleur : lit les capteurs et pilote les actionneurs.

## Logique de pilotage (principe)
```
toutes les N secondes :
    lire température, humidité, luminosité
    si humidité < seuil_bas           -> arrosage ON pendant une durée limitée
    si température > seuil_haut         -> ventilation ON
    si température < seuil_haut - marge -> ventilation OFF   (hystérésis)
```
L'hystérésis évite que les actionneurs s'allument et s'éteignent en boucle autour d'un seuil.

## Ce que j'ai fait
Cahier des charges, sélection des capteurs, intégration des actionneurs, conception de la logique de pilotage et mise en service.
