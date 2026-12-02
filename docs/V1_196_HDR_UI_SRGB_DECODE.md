# V1.196 — décodage sRGB de la couche 2D

Base V1.195. Le relevé en jeu confirme une vue BGRA8 UNORM qui ne décode pas le sRGB. Les dessins Slate peuvent néanmoins écrire des couleurs déjà linéaires. L’essai évalue l’hypothèse d’une couche stockée en sRGB prémultiplié. Le shader divise la couleur par l’alpha, décode le sRGB, puis réapplique la couverture. Le blanc et les pixels de scène sans interface gardent leur valeur. Les tests utilisent une texture BGRA8 UNORM comme le jeu.

En HDR Auto avec la correction de l’interface activée, comparer au même blanc de référence la pause, les cœurs et le HUD en basculant Decode game UI as sRGB (experimental). Ce choix est éteint au démarrage et absent de l’INI. S’il assombrit les illustrations sans rétablir leur contraste, le laisser éteint. La couleur du puits en jeu reste à isoler dans un essai 3D distinct. Retour arrière : V1.195.
