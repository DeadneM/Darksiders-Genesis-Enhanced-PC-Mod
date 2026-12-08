# V1.199 — pic lumineux de la scène en direct

Base V1.198. Le joueur confirme l’exposition en jeu. Les curseurs Advanced output et le choix manuel du buffer sont retirés. Le profil choisit son format et le mod transmet les métadonnées automatiques.

Graphics → HDR → Scene contient le limiteur de pic réel. Il est éteint par défaut. Une fois activé, son réglage 100–4000 nits agit sur le signal de scène avant l’interface. Les hautes lumières sont comprimées progressivement au-dessus des trois quarts du seuil. Le facteur est commun aux canaux pour conserver leur rapport. Le blanc opaque de l’interface reste indépendant.

Essai en HDR10 : garder l’exposition à zéro et comparer 400 puis 1000 nits devant une source brillante, puis désactiver le limiteur. Vérifier les ombres, les couleurs du puits et la luminosité du HUD. Changer de famille de sortie nécessite encore une relance. Retour arrière : V1.198.

## Calibration après validation du limiteur

Le joueur confirme l’effet du limiteur sur les blancs de V1.199 et demande une calibration classique. La version de travail présente le pic blanc HDR, le gris moyen et le niveau du noir dans HDR → Scene. L’exposition et le blanc de l’interface restent disponibles. Les nouveaux réglages sont neutres par défaut (gris 18 nits et noir 0 nit) et agissent avant la composition de l’interface. Le gris règle un point fixe de la courbe, avec raccord à la courbe existante à 100 nits. Le réglage du noir relève le niveau minimal et son effet s’estompe jusqu’au gris moyen. Les quatre variantes HLSL compilent. Les nouveaux tests de rendu et l’effet en jeu restent à vérifier.
