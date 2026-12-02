# V1.194 — aperçu de la couche 2D HDR

Diagnostic expérimental sur la base de V1.192 pour les réglages HDR en direct, avec le mélange de V1.191. Les ajustements de contraste rejetés sont retirés. RenderDoc a planté au démarrage et n'est pas nécessaire pour cet essai.

En HDR Auto, activer la correction de l'interface et conserver le même blanc de référence. Sur la pause, comparer une capture normale et une capture avec Preview game UI over black. Fermer le menu du mod avant chaque capture. Désactiver l'aperçu ensuite. Il est désactivé au démarrage et absent de l'INI.

L'aperçu affiche la texture d'interface prémultipliée sur noir avec la conversion HDR actuelle. Il écarte la scène 3D du mélange final. Il ne valide pas à lui seul l'encodage de la texture ni le rendu des éléments translucides sur le décor. Si le voile persiste dans les éléments du menu sur noir, vérifier la couleur et l'alpha de la texture Slate et les passes de dessin qui la produisent. S'il disparaît, vérifier la contribution du décor au mélange.

Retour arrière : ZIP V1.192 sur debug.

## Retour du 1er décembre

Le journal confirme V1.194, HDR10 2000, et la création du shader d’aperçu. Il confirme l’usage de la correction HDR mais ne distingue pas la variante réellement affichée lors de la capture. À 21:20:03, le panneau est voilé sur noir. À 21:19:57, le puits est cyan en jeu et le joueur signale une perte de couleurs. Les deux captures représentent des états distincts et ne forment pas un A/B de la pause. La composition normale conserve strictement la valeur du pixel de scène quand la couverture de l’interface est nulle. L’aperçu retire la scène entière, ce qui le distingue de la capture du puits.

Le joueur confirme que l’aperçu supprime simplement la 3D. Le diagnostic ne change pas la conversion de la couche 2D et n’est pas un correctif. Le test oriente la suite vers le dessin et l’encodage de la couche 2D. Le défaut de couleur du puits reste à isoler dans le chemin 3D.
