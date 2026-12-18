# V1.206 — bord animé de la pause en HDR

**EXPÉRIMENTALE sur debug.** Base d’essai [V1.205](V1_205_HDR_PAUSE_EDGE.md), sources `d5029d1` et dossier de contrôle `bd55782`. Le reste du rendu reprend les acquis de la V1.204. La V1.202 reste au catalogue bêta.

## Observation

La vidéo du 18 décembre en 2560 × 1440 montre le trait sur le ciel turquoise vers 2,42 s, 3,64 s et 5,24 s. Pendant la deuxième fermeture, le minimum de luminosité à droite du panneau se déplace d’environ x = 1770 à x = 1790. Dans la bande du ciel entre les lignes 145 et 340, trois à quatre colonnes sont généralement plus sombres que les voisines de plus de deux niveaux de luminance vidéo. Le déplacement concorde avec le fondu du cadre. La vidéo ne permet pas d’identifier la texture ni de lire son alpha avant composition.

## Correction ciblée

Le filtre de sortie HDR exige toujours la présence du panneau central. Quand un seul des deux points de contrôle verticaux est couvert, il suit la rangée vers le centre jusqu’à cinq texels au total. Il doit atteindre une colonne couvrant les deux points sans traverser de trou. Si les deux points sont vides, la limite reste un seul voisin. Le traitement des icônes claires, les fondus communs, les durées de 160 et 800 ms, le profil HDR et la scène 3D restent inchangés.

Les tests D3D11 simulent les deux côtés, de un à six texels, un espace transparent et une marque claire en HDR10 et scRGB. La vidéo a servi à dimensionner le test, sans hypothèse sur une position fixe à l’écran.

## Contrôles du 18 décembre 2026

**CONSTRUITE ET CONTRÔLÉE, EXPÉRIMENTALE.** La [compilation Windows x64 50363870475](https://github.com/DeadneM/Darksiders-Genesis-Enhanced-PC-Mod/actions/runs/50363870475) de `cbaaeb0289eaa676c289a82e70fff7c4a7632ae6` a vérifié les deux dépendances et réussi 88 tests sur 88, dont HdrComposition et HdrStartup. Publication au catalogue ignorée. Les huit variantes du shader ont également compilé en local.

| Fichier contrôlé | SHA-256 |
| --- | --- |
| Archive de transport GitHub | `02794E8090DBF02D5E93238B2F33F6394CF157D75D93D5512CCC3830F8B573EB` |
| `DarksidersGenesis_V1.206_HDR_PAUSE_RIM_TEST.zip` | `ED56253888201F3ACFF20BB574663CC54FA1C8EB7C29A7C0E071581EC232F642` |
| `DarksidersGenesisMod.asi` | `F2AB1943A6009AA1BF6E32DAC3BA76C668B01E23121EF15EA0E7256E119BFD2A` |
| `dxgi.dll` | `DD9EC1F29BE497C904C69880E15AE14F074717DE5F80A11199C44937979174F2` |

Les quatre empreintes correspondent au journal de compilation. Microsoft Defender, signatures 1.467.58.0 et protection en temps réel active, a indiqué « found no threats » avec un code nul pour chacun des quatre fichiers. Le ZIP livré est celui d’origine, avec uniquement les deux modules x64 à sa racine. Aucune installation ni validation visuelle de cette version.

## Essai et retour

Fermer la pause devant le ciel turquoise avec le même profil. Le trait doit disparaître avec le panneau. Rouvrir rapidement le menu et contrôler le HUD après le retour au jeu. Refaire le test en sortant des cœurs.

Jeu fermé, le retour à la V1.205 consiste à remettre ses deux fichiers ensemble. Conserver `DarksidersGenesisMod.ini` à côté de l’ASI.
