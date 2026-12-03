# V1.196 — décodage sRGB de la couche 2D

Base V1.195. Le relevé en jeu confirme une vue BGRA8 UNORM qui ne décode pas le sRGB. Les dessins Slate peuvent néanmoins écrire des couleurs déjà linéaires. L’essai évalue l’hypothèse d’une couche stockée en sRGB prémultiplié. Le shader divise la couleur par l’alpha, décode le sRGB, puis réapplique la couverture. Le blanc et les pixels de scène sans interface gardent leur valeur. Les tests utilisent une texture BGRA8 UNORM comme le jeu.

En HDR Auto avec la correction de l’interface activée, comparer au même blanc de référence la pause, les cœurs et le HUD en basculant Decode game UI as sRGB (experimental). Ce choix est éteint au démarrage et absent de l’INI. S’il assombrit les illustrations sans rétablir leur contraste, le laisser éteint. La couleur du puits en jeu reste à isoler dans un essai 3D distinct. Retour arrière : V1.195.

## Retour du 3 décembre

Le joueur rapporte une amélioration visuelle avec le décodage expérimental avant un plantage. Le rapport Unreal de 12:01:16 classe le plantage GPUCrash (DXGI_ERROR_DEVICE_HUNG, 0x887A0006). Le journal confirme V1.196 et HDR10 2000, sans enregistrer l’état du bouton de décodage ni le moment de sa bascule. Le lien entre le plantage et ce shader reste indéterminé. Expérience non validée. La branche de comparaison sans décodage reste disponible à la relance et V1.195 sert de retour arrière.
