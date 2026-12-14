# V1.201 — fermeture des menus en HDR

**EXPÉRIMENTAL sur debug.** Le joueur confirme le rendu HDR de V1.200 et signale un rectangle noir temporaire à l’emplacement des menus du jeu après leur fermeture. Le journal de cette version montre le compositeur Slate en HDR10 et plusieurs retours de pause. Il ne contient pas les pixels du rectangle.

## Objectif

Revoir immédiatement la scène à la fermeture de la pause et des cœurs, en conservant le HUD, le rendu des menus ouverts et la calibration de V1.200.

## Réglages

Dans **Graphics → HDR**, choisir le profil puis régler les quatre niveaux en direct. Ctrl + clic permet la saisie précise. Chaque bouton **Default** rétablit uniquement sa ligne.

| Réglage | Effet | Défaut |
|---|---|---|
| Peak white | Limite progressivement les hautes lumières de la scène, de 100 à 4 000 nits. Tout à gauche, le limiteur est désactivé. | Off |
| Middle gray | Éclaircit ou assombrit les tons moyens. | 18 nits |
| Black level | Relève les ombres les plus sombres. | 0 nit |
| Menu / HUD white | Règle le blanc de l’interface du jeu de 1 à 2 000 nits. | 400 nits |

**Exposure & display info** conserve l’exposition de la scène de −2 à +2 EV et les diagnostics. Le changement de format de sortie nécessite toujours une relance. Les profils, le stockage INI et les raccourcis restent identiques.

## Technique et limites

La caméra fournit déjà l’état de pause en vue native et en TPS. En HDR actif, le passage de la pause au jeu ouvre une fenêtre de 350 ms. La réouverture et la perte de la surface HDR l’annulent. Aucun nouveau point d’interception ni lecture de pixels sur le processeur.

Une variante temporaire du shader examine uniquement la couche 2D avant mélange. Pour un pixel quasi noir, elle compare la couverture à celle de deux voisins éloignés et des bords de l’écran. Si une zone sombre uniforme couvre localement la scène, elle conserve le fond commun des bords. La scène suit le même réglage de luminosité. Si la variante est indisponible, le compositeur habituel reste actif.

Cette détection repose sur la forme et l’opacité supposées du résidu. Elle peut manquer une trace déjà présente avant la reprise, une zone texturée ou un menu qui ne suspend pas le monde. Contrôler également les grands aplats sombres du HUD pendant la reprise.

## Vérification et retour

Les tests D3D11 WARP comparent un panneau local, un fondu global, un écran noir, une icône et un élément coloré sur des textures synthétiques en HDR10 et scRGB. Les tests ImGui exercent la disposition et la conservation des valeurs sur plusieurs tailles.

Le premier essai Windows a révélé un conflit avec les macros min et max. Le suivant a échoué sur le panneau ouvert. Les anciennes textures d’un pixel masquaient une inversion dans le test. Le sommet envoyait la position avant les UV alors que les deux compositeurs du jeu lisent les UV dans le premier registre. Sur une grille de 33 × 33 pixels, l’essai local WARP a reproduit la lecture du coin transparent. Avec les UV en premier, un panneau noir d’alpha 192/255 sur une scène de 200 nits donne environ 49,4 nits ouvert et 200 nits à la reprise. Un fondu commun d’alpha 64/255 laisse environ 149,8 nits après retrait du panneau. Ce contrôle reste synthétique.

En jeu, ouvrir puis fermer la pause devant une zone claire. Refaire le test depuis les cœurs, puis rouvrir aussitôt la pause. La scène doit réapparaître sans rectangle et le panneau rouvert doit rester complet. Vérifier la lisibilité du HUD et les fondus de chargement.

Jeu fermé, le retour arrière consiste à remettre les deux binaires de [V1.200](../downloads/DarksidersGenesis_V1.200_HDR_SCENE_CALIBRATION_TEST.zip) en gardant son INI.
