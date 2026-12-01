# V1.193 — contraste des tons de l’interface HDR

Base V1.192. Le JPEG XR Game DVR du 29 novembre donne environ 160 nits sur le blanc du titre sélectionné et environ 15,5 nits sur une zone grise du panneau. Une image de la vidéo du 28 octobre à 27,5 s montre le même panneau avant l’ajout du HDR. Les scènes derrière les deux menus diffèrent, mais le contraste du panneau par rapport au texte est nettement plus fort dans la vidéo.

Le shader atténue les tons sombres et intermédiaires de la couche d’interface. Le facteur est calculé sur la couleur avant couverture et appliqué uniformément à ses trois canaux. Un gris neutre de 15,5 nits dans cette couche donne environ 4,8 nits avec un blanc à 160 nits. Le blanc et ses bords conservent leur niveau. Les pixels sans interface passent directement. La courbe de la scène derrière le panneau, les profils HDR et les réglages existants sont conservés.

Critère en jeu. En HDR10 2000, Auto et 160 nits, ouvrir la pause puis les cœurs de créature. Comparer le fond du panneau et le texte avec V1.192. Vérifier aussi la lisibilité du HUD une fois revenu en jeu. Le [ZIP V1.192](V1_192_DELIVERY_RECEIPT.md) sert de retour arrière.

Les deux variantes HLSL compilent en HDR10 et scRGB. Le test D3D11 logiciel couvre le gris opaque, le blanc, ses bords, et les pixels sans interface. Validation en jeu en attente.

## Retour en jeu du 30 novembre

V1.193 rejetée. Les menus restent blanchis avec la correction des tons. Le journal confirme le passage en direct à Standard à 18:45:54, avec HDR10 2000 toujours actif. Dans la capture JPEG XR de 18:46:01, un échantillon du texte blanc « Nouvelle partie » atteint environ 10 000 nits, le plafond du signal PQ. Standard est donc écarté comme solution. La capture Standard montre la sélection des profils et la capture précédente montre la pause. Leurs couleurs de fond ne servent pas à une comparaison pixel à pixel.

Prochaine comparaison sur un seul écran avec HDR blend actif. Basculer « Correct game menu and HUD colors » pour isoler la composition native du moteur et celle du mod. Le blanc de référence utilise des échelles différentes selon le chemin. Comparer le voile et le contraste du panneau par rapport au texte.

Le joueur confirme que le voile persiste aussi sous Auto lorsque la correction du mod est désactivée. Les deux compositeurs reçoivent donc la même couche Slate avant mélange. Le menu de pause contient deux widgets de type BackgroundBlur. Le binaire installé contient bien les CVar Slate.AllowBackgroundBlurWidgets et Slate.ForceBackgroundBlurLowQualityOverride. Test discriminant proposé avec Auto et le même profil HDR. Désactiver temporairement le flou des widgets via Slate.AllowBackgroundBlurWidgets=0, observer la pause et restaurer la valeur d'origine. Une amélioration ciblerait le traitement du flou de l'interface. Si le voile persiste, il faudra examiner la couche UI avant le passage SlateComposite.

## Vérification de la couche 2D avant mélange

Comparer, pour une même image de pause, la cible Slate `UITargetRT`, la source de scène `HDRSourceRT` et la sortie du passage `SlateComposite`. Inspecter également le format de la vue du shader D3D11 et l’alpha aux pixels du fond qui apparaissent voilés. La valeur de drapeau 9 dans la description de la cible ne suffit pas à prouver que le matériel décode le sRGB. Les tests de V1.193 simulent une vue sRGB, ce qui doit rester une hypothèse tant que le format effectif et l’encodage produit par les dessins Slate n’ont pas été confirmés.

Si le voile apparaît dans la cible Slate, revenir au dessin du panneau et à son flou. Si les couleurs et la couverture de la couche sont correctes, vérifier le mélange, l’interprétation du format et la conversion de sortie. Une comparaison finale SDR/HDR des deux menus reste nécessaire.
