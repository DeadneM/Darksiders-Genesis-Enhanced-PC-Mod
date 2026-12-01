# V1.194 — aperçu de la couche 2D HDR

Diagnostic expérimental sur la base de V1.192 pour les réglages HDR en direct, avec le mélange de V1.191. Les ajustements de contraste rejetés sont retirés. RenderDoc a planté au démarrage et n'est pas nécessaire pour cet essai.

En HDR Auto, activer la correction de l'interface et conserver le même blanc de référence. Sur la pause, comparer une capture normale et une capture avec Preview game UI over black. Fermer le menu du mod avant chaque capture. Désactiver l'aperçu ensuite. Il est désactivé au démarrage et absent de l'INI.

L'aperçu affiche la texture d'interface prémultipliée sur noir avec la conversion HDR actuelle. Il écarte la scène 3D du mélange final. Il ne valide pas à lui seul l'encodage de la texture ni le rendu des éléments translucides sur le décor. Si le voile persiste dans les éléments du menu sur noir, vérifier la couleur et l'alpha de la texture Slate et les passes de dessin qui la produisent. S'il disparaît, vérifier la contribution du décor au mélange.

Retour arrière : ZIP V1.192 sur debug.
