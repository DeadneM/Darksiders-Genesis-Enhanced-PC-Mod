# V1.204 — nouvelle compilation du fondu de sortie de pause

**Expérimentale, hors du canal bêta.** La V1.202 reste la référence en jeu. Le retrait du ZIP V1.203 du catalogue est enregistré dans `86d9519`. Conserver les fichiers V1.203 en quarantaine.

## Objectif

Produire un lot contrôlable du correctif HDR qui vise les silhouettes et le rectangle noir après la pause. La vidéo montre environ 570 ms entre la réapparition latérale du décor et la disparition du panneau. Le fondu de 160 ms et la fenêtre de contrôle de 800 ms restent expérimentaux.

## Périmètre

Par rapport à `b588259` (V1.202), les changements du mod sont limités à `HdrGameUiFeature.h`, `HdrGameUiShader.h`, `HdrPauseExit.h` et à l’identité de version. Les tests de composition incluent un panneau opaque à 550 ms. La compilation repart des sources sur un nouveau poste de compilation Windows. Aucun binaire V1.203 ne sert d’entrée. Le chargeur, la configuration, les raccourcis et les options de compilation sont inchangés.

## Contrôle

Le mode `[review only]` conserve le résultat dans les artefacts de compilation et évite la publication automatique dans `debug/downloads`. Vérifier les révisions d’ImGui et de MinHook, comparer les SHA-256 du ZIP et des deux fichiers à ceux du travail de compilation, puis effectuer une analyse ciblée avec les protections actives. En cas d’alerte, suspendre l’essai. Une analyse sans détection ne tranche pas l’alerte touchant la V1.203.

## Critère en jeu et retour

Sur une version autorisée pour les essais, conserver le même profil HDR10 et fermer la pause puis les cœurs devant une zone lumineuse. Le décor doit rester visible sans traces de texte ni rectangle, même après une réouverture rapide. Vérifier le HUD, les fondus de chargement et le démarrage HDR10. Jeu fermé, revenir aux deux fichiers V1.202 sauvegardés ensemble en conservant l’INI personnel.
