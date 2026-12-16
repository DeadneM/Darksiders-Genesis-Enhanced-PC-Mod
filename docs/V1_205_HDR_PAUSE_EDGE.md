# V1.205 — cadre résiduel à la fermeture des menus HDR

**EXPÉRIMENTALE sur debug.** Base en jeu [V1.204](V1_204_HDR_PAUSE_REVIEW.md), sources `7dbbb3c` et dossier de contrôle `c74bedb`. La V1.202 reste sur le canal bêta.

## Objectif

Retirer la dernière ombre perceptible après la fermeture de la pause ou des cœurs. Le journal confirme que la V1.204 a préparé le shader HDR10 de transition. Il ne contient pas les valeurs d’opacité du panneau.

## Hypothèses et contrôles

Dans le shader de fermeture HDR, la tolérance passe de deux niveaux d’opacité à un demi-niveau sur 255. Pour un bord irrégulier, la vérification s’étend à un seul texel vers le centre. Elle exige que la couche centrale soit présente, que le texel voisin la touche et que sa colonne couvre le haut et le bas du panneau. La protection des éléments clairs reste active.

Le test de composition D3D11 vérifie en HDR10 et scRGB les deux derniers niveaux d’opacité, les bords gauche et droit, un élément clair sur le bord, une interruption entre le panneau et une icône sombre et les fondus communs. Les durées de fondu et de surveillance restent de 160 et 800 ms. Le rendu 3D, le chemin SDR, le chargeur, l’INI et les raccourcis sont inchangés.

## Essai et retour

Avec le profil habituel, fermer la pause puis les cœurs devant le même décor clair. Le cadre doit disparaître sans emporter d’icône du HUD. Rouvrir immédiatement la pause et vérifier que le panneau est complet. En cas de retour du défaut, distinguer la persistance du panneau entier de celle de son contour avant toute autre modification.

Pour revenir en arrière, jeu fermé, rétablir ensemble `dxgi.dll` et `DarksidersGenesisMod.asi` de la V1.204. Laisser `DarksidersGenesisMod.ini` à côté de l’ASI.
