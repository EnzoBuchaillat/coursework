# Traitement d'images PPM en C

Applique plusieurs filtres à une image au format PPM ASCII (P3). Une bonne intro à la manipulation d'images via des tableaux de pixels en C.

## Filtres

| Filtre | Effet |
|---|---|
| Niveaux de gris | Conversion noir et blanc avec la formule de luminance ITU-R BT.601 |
| Négatif | Inversion de chaque composante couleur |
| Canal rouge | Conserve uniquement le canal rouge |
| Luminosité | Augmente la luminosité d'un delta |
| Rectangle gris | Dessine un rectangle gris au centre (illusion d'optique) |

## Compilation

```bash
gcc -Wall -Wextra -o filtres filtres.c ppm.c
./filtres fantome.ppm
```

Les résultats sont sauvegardés sous `sortie_*.ppm`.

## Structure

- `filtres.c` — programme principal, les filtres (ma contribution)
- `ppm.h` / `ppm.c` — lecture/écriture PPM (fournies par l'IUT)
- `fantome.ppm` — image d'exemple
- `filtreGris.ppm`, `negatif.ppm` — exemples de résultats

## Visualiser les .ppm

GitHub n'affiche pas le format PPM. Pour le lire :
- macOS : Preview ou GIMP
- Linux : `eog`, `feh`, ou `display` (ImageMagick)
- Conversion PNG : `convert image.ppm image.png`
