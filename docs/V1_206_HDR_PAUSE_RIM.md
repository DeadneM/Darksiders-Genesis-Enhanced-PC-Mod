# V1.206 — bord animé de la pause en HDR

**EXPÉRIMENTALE sur debug.** Base d’essai [V1.205](V1_205_HDR_PAUSE_EDGE.md), sources `d5029d1` et dossier de contrôle `bd55782`. Le reste du rendu reprend les acquis de la V1.204. La V1.202 reste au catalogue bêta.

## Observation

La vidéo du 18 décembre en 2560 × 1440 montre le trait sur le ciel turquoise vers 2,42 s, 3,64 s et 5,24 s. Pendant la deuxième fermeture, le minimum de luminosité à droite du panneau se déplace d’environ x = 1770 à x = 1790. Dans la bande du ciel entre les lignes 145 et 340, trois à quatre colonnes sont généralement plus sombres que les voisines de plus de deux niveaux de luminance vidéo. Le déplacement concorde avec le fondu du cadre. La vidéo ne permet pas d’identifier la texture ni de lire son alpha avant composition.

## Correction ciblée

Le filtre de sortie HDR exige toujours la présence du panneau central. Quand un seul des deux points de contrôle verticaux est couvert, il suit la rangée vers le centre jusqu’à cinq texels au total. Il doit atteindre une colonne couvrant les deux points sans traverser de trou. Si les deux points sont vides, la limite reste un seul voisin. Le traitement des icônes claires, les fondus communs, les durées de 160 et 800 ms, le profil HDR et la scène 3D restent inchangés.

Les tests D3D11 simulent les deux côtés, de un à six texels, un espace transparent et une marque claire en HDR10 et scRGB. La vidéo a servi à dimensionner le test, sans hypothèse sur une position fixe à l’écran.

## Essai et retour

Fermer la pause devant le ciel turquoise avec le même profil. Le trait doit disparaître avec le panneau. Rouvrir rapidement le menu et contrôler le HUD après le retour au jeu. Refaire le test en sortant des cœurs.

Jeu fermé, le retour à la V1.205 consiste à remettre ses deux fichiers ensemble. Conserver `DarksidersGenesisMod.ini` à côté de l’ASI.
