# V1.205 — cadre résiduel à la fermeture des menus HDR

**EXPÉRIMENTALE sur debug.** Base en jeu [V1.204](V1_204_HDR_PAUSE_REVIEW.md), sources `7dbbb3c` et dossier de contrôle `c74bedb`. La V1.202 reste sur le canal bêta.

## Objectif

Retirer la dernière ombre perceptible après la fermeture de la pause ou des cœurs. Le journal confirme que la V1.204 a préparé le shader HDR10 de transition. Il ne contient pas les valeurs d’opacité du panneau.

## Hypothèses et contrôles

Dans le shader de fermeture HDR, la tolérance passe de deux niveaux d’opacité à un demi-niveau sur 255. Pour un bord irrégulier, la vérification s’étend à un seul texel vers le centre. Elle exige que la couche centrale soit présente, que le texel voisin la touche et que sa colonne couvre le haut et le bas du panneau. La protection des éléments clairs reste active.

Le test de composition D3D11 vérifie en HDR10 et scRGB les deux derniers niveaux d’opacité, les bords gauche et droit, un élément clair sur le bord, une interruption entre le panneau et une icône sombre et les fondus communs. Les durées de fondu et de surveillance restent de 160 et 800 ms. Le rendu 3D, le chemin SDR, le chargeur, l’INI et les raccourcis sont inchangés.

## Contrôles du 16 décembre 2026

**CONSTRUITE ET CONTRÔLÉE, EXPÉRIMENTALE.** La [compilation Windows x64 49904457942](https://github.com/DeadneM/Darksiders-Genesis-Enhanced-PC-Mod/actions/runs/49904457942) du commit `d5029d1934bd6123a72ccd3931a27388b443a164` a vérifié les deux dépendances et réussi 88 tests sur 88, dont HdrComposition et HdrStartup. Le catalogue bêta reste inchangé. Les huit variantes du shader ont aussi compilé localement.

| Fichier contrôlé | SHA-256 |
| --- | --- |
| Archive de transport GitHub | `DBFE346526092A871CF60AA4D23E84B2757EEDFAD4233A67C4EF8D453F677DDE` |
| `DarksidersGenesis_V1.205_HDR_PAUSE_EDGE_TEST.zip` | `37EEDCABAF69167F85602B5CB876F644B23C45D76C918DF9436BEA17AEAC1773` |
| `DarksidersGenesisMod.asi` | `72860DAE6231679CFC18B9C1289721F93D88EA39CEE4EC491ECE489230EDDAC8` |
| `dxgi.dll` | `EB7749D49F4558FAD2CDF611A0296F4AB4A078CD7D05E1226B7AA373B27C40AE` |

Les quatre empreintes correspondent au journal de compilation. Microsoft Defender, signatures 1.467.24.0 et protection en temps réel active, a indiqué « found no threats » avec un code nul pour chacun des quatre fichiers. Ce contrôle porte sur la V1.205. Le ZIP livré est celui d’origine, avec uniquement les deux modules x64 à sa racine. Aucune installation ni validation visuelle de cette version.

## Retour du 18 décembre

Les deux empreintes du jeu correspondent à la V1.205. Le journal de 19 h 22 confirme le démarrage HDR10 et la préparation du shader. La vidéo de 19 h 24 montre un trait sombre qui accompagne la fermeture de la pause à trois reprises. [Mesures et suite](V1_206_HDR_PAUSE_RIM.md).

## Essai et retour

Avec le profil habituel, fermer la pause puis les cœurs devant le même décor clair. Le cadre doit disparaître sans emporter d’icône du HUD. Rouvrir immédiatement la pause et vérifier que le panneau est complet. En cas de retour du défaut, distinguer la persistance du panneau entier de celle de son contour avant toute autre modification.

Pour revenir en arrière, jeu fermé, rétablir ensemble `dxgi.dll` et `DarksidersGenesisMod.asi` de la V1.204. Laisser `DarksidersGenesisMod.ini` à côté de l’ASI.
