# Traitement d'images PPM en C

Programme C qui applique plusieurs filtres à une image au format PPM (Portable Pixmap ASCII — format P3). Démontre la manipulation bas-niveau d'images via des tableaux de pixels.

## Filtres implémentés

| Filtre | Effet |
|---|---|
| Niveaux de gris | Convertit l'image en noir et blanc avec la formule de luminance ITU-R BT.601 |
| Négatif | Inverse chaque composante couleur |
| Canal rouge | Conserve uniquement le canal rouge |
| Luminosité | Augmente la luminosité d'un delta |
| Rectangle gris | Dessine un rectangle gris au centre (illusion d'optique) |

## Compilation et exécution

```bash
gcc -Wall -Wextra -o filtres filtres.c ppm.c
./filtres fantome.ppm
```

Les images résultantes sont sauvegardées sous les noms `sortie_*.ppm`.

## Structure du projet

- `filtres.c` — programme principal avec les filtres (ma contribution)
- `ppm.h` — déclarations de la bibliothèque PPM (fournie par l'IUT)
- `ppm.c` — implémentation de la lecture/écriture PPM (fournie par l'IUT)
- `fantome.ppm` — image d'exemple
- `filtreGris.ppm`, `negatif.ppm` — exemples de résultats

## Visualiser les fichiers PPM

Le format PPM n'est pas affiché directement par GitHub. Pour visualiser les images, il faut utiliser :
- **macOS** : `Preview` ou `GIMP`
- **Linux** : `eog`, `feh` ou `display` (ImageMagick)
- **Conversion** : `convert image.ppm image.png` (ImageMagick)

## Concepts C utilisés

- Pointeurs sur structures
- Allocation dynamique de mémoire (`malloc` / `free`)
- Passage de fonction en paramètre (pointeur sur fonction)
- Factorisation de code pour éviter la duplication
- Bornes et protection des accès mémoire

## Contexte

TP réalisé en première année de BUT Informatique à l'IUT de Caen. La bibliothèque `ppm.h` / `ppm.c` a été fournie par l'enseignant, le fichier `filtres.c` est mon travail.
