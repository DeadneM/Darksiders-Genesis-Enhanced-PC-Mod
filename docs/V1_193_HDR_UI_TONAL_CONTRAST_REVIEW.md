# V1.193 — contraste des tons de l’interface HDR

Base V1.192. Le JPEG XR Game DVR du 29 novembre donne environ 160 nits sur le blanc du titre sélectionné et environ 15,5 nits sur une zone grise du panneau. Une image de la vidéo du 28 octobre à 27,5 s montre le même panneau avant l’ajout du HDR. Les scènes derrière les deux menus diffèrent, mais le contraste du panneau par rapport au texte est nettement plus fort dans la vidéo.

Le shader atténue les tons sombres et intermédiaires de la couche d’interface. Le facteur est calculé sur la couleur avant couverture et appliqué uniformément à ses trois canaux. Un gris neutre de 15,5 nits dans cette couche donne environ 4,8 nits avec un blanc à 160 nits. Le blanc et ses bords conservent leur niveau. Les pixels sans interface passent directement. La courbe de la scène derrière le panneau, les profils HDR et les réglages existants sont conservés.

Critère en jeu. En HDR10 2000, Auto et 160 nits, ouvrir la pause puis les cœurs de créature. Comparer le fond du panneau et le texte avec V1.192. Vérifier aussi la lisibilité du HUD une fois revenu en jeu. Le [ZIP V1.192](V1_192_DELIVERY_RECEIPT.md) sert de retour arrière.

Les deux variantes HLSL compilent en HDR10 et scRGB. Le test D3D11 logiciel couvre le gris opaque, le blanc, ses bords, et les pixels sans interface. Validation en jeu en attente.
