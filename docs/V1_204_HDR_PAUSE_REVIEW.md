# V1.204 — nouvelle compilation du fondu de sortie de pause

**Expérimentale, hors du canal bêta.** La V1.202 reste la référence en jeu. Le retrait du ZIP V1.203 du catalogue est enregistré dans `86d9519`. Conserver les fichiers V1.203 en quarantaine.

## Objectif

Produire un lot contrôlable du correctif HDR qui vise les silhouettes et le rectangle noir après la pause. La vidéo montre environ 570 ms entre la réapparition latérale du décor et la disparition du panneau. Le fondu de 160 ms et la fenêtre de contrôle de 800 ms restent expérimentaux.

## Périmètre

Par rapport à `b588259` (V1.202), les changements du mod sont limités à `HdrGameUiFeature.h`, `HdrGameUiShader.h`, `HdrPauseExit.h` et à l’identité de version. Les tests de composition incluent un panneau opaque à 550 ms. La compilation repart des sources sur un nouveau poste de compilation Windows. Aucun binaire V1.203 ne sert d’entrée. Le chargeur, la configuration, les raccourcis et les options de compilation sont inchangés.

## Contrôle

Le mode `[review only]` conserve le résultat dans les artefacts de compilation et évite la publication automatique dans `debug/downloads`. Vérifier les révisions d’ImGui et de MinHook, comparer les SHA-256 du ZIP et des deux fichiers à ceux du travail de compilation, puis effectuer une analyse ciblée avec les protections actives. En cas d’alerte, suspendre l’essai. Une analyse sans détection ne tranche pas l’alerte touchant la V1.203.

## Résultats du 16 décembre 2026

**CONSTRUITE ET CONTRÔLÉE, EXPÉRIMENTALE.** La [compilation Windows x64](https://github.com/DeadneM/Darksiders-Genesis-Enhanced-PC-Mod/actions/runs/49825360623) de `7dbbb3c2dcf0093209facd093edf53c30bcbb0dc` a vérifié les deux révisions attendues et réussi 88 tests, dont HdrComposition et HdrStartup. L’étape de publication au catalogue a été ignorée.

Les empreintes des quatre premiers éléments correspondent au journal de compilation. Le ZIP de compilation est la seule archive à installer. L’ancien lot local avec guide et modèle d’INI est archivé pour la traçabilité.

| Fichier | SHA-256 |
|---|---|
| Artefact Actions 17012379403 | `CA1D8AC1F6008ABF80D61A1D68E8FB2799032C4CF3E83AF0DA888796BF24EF3A` |
| ZIP de compilation | `7701777774428F5F7E02A728B388F5BB045436F16FE4C1C376D0A0C153ABF36A` |
| dxgi.dll | `0BBA23AABC339116067C71C03B536844351650C3365E28406DFE73901A3DBE60` |
| DarksidersGenesisMod.asi | `B89D364225BFA77D498101978ED454AEF4C68449343507D14694B05E4E15AD3D` |
| Ancien ZIP local retiré | `54968BBCA7FD48C8E821E289454D3D993C657F32D90607B6642CD9A92AACA548` |

Microsoft Defender Antivirus, signatures 1.467.24.0, protection en temps réel active, a analysé séparément ces cinq éléments. Chaque analyse a indiqué explicitement « found no threats » avec un code de retour nul. Aucun événement de détection V1.204 n’était présent au contrôle. Ces résultats sont limités à cet environnement et à cette date. La V1.203 reste en quarantaine. Le jeu n’a pas été lancé ni modifié.

## Retour du 16 décembre

Le joueur trouve le résultat satisfaisant à l’exception d’un cadre noir très léger à la fermeture du menu HDR. Le journal de 21 h 45 confirme la V1.204, le démarrage HDR10 et la préparation du shader de sortie. [Suivi en V1.205](V1_205_HDR_PAUSE_EDGE.md).

## Critère en jeu et retour

Le ZIP contient uniquement `dxgi.dll` et `DarksidersGenesisMod.asi` à la racine. Le mod lit et écrit `DarksidersGenesisMod.ini` dans le même dossier que l’ASI. Conserver ce fichier en place à chaque mise à jour.

Sur une version autorisée pour les essais, conserver le même profil HDR10 et fermer la pause puis les cœurs devant une zone lumineuse. Le décor doit rester visible sans traces de texte ni rectangle, même après une réouverture rapide. Vérifier le HUD, les fondus de chargement et le démarrage HDR10. Jeu fermé, revenir aux deux fichiers V1.202 sauvegardés ensemble en conservant l’INI personnel.
