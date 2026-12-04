# V1.199 — pic lumineux de la scène en direct

Base V1.198. Le joueur confirme l’exposition en jeu. Les curseurs Advanced output et le choix manuel du buffer sont retirés. Le profil choisit son format et le mod transmet les métadonnées automatiques.

Graphics → HDR → Scene contient le limiteur de pic réel. Il est éteint par défaut. Une fois activé, son réglage 100–4000 nits agit sur le signal de scène avant l’interface. Les hautes lumières sont comprimées progressivement au-dessus des trois quarts du seuil. Le facteur est commun aux canaux pour conserver leur rapport. Le blanc opaque de l’interface reste indépendant.

Essai en HDR10 : garder l’exposition à zéro et comparer 400 puis 1000 nits devant une source brillante, puis désactiver le limiteur. Vérifier les ombres, les couleurs du puits et la luminosité du HUD. Changer de famille de sortie nécessite encore une relance. Retour arrière : V1.198.
