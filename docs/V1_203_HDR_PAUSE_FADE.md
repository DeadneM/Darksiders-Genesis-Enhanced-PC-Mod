# V1.203 — fermeture de la pause en HDR

**EXPÉRIMENTAL sur debug.** Base V1.202, démarrage HDR10 validé par le joueur. Objectif unique de la V1.203, retrouver le décor à la fermeture des menus sans silhouettes noires ni retour du panneau.

## Observation

Dans la vidéo fournie à 60 images par seconde, le décor revient de part et d’autre du menu vers 3,85 s. Des traces de texte sont visibles vers 4,10 s. Un rectangle noir central, d’environ 39 % de la largeur de l’image, réapparaît vers 4,30 s et disparaît vers 4,42 s.

Le filtre V1.202 comparait chaque pixel sombre à deux voisins qui pouvaient recouvrir des lettres ou une illustration. Son délai de 350 ms est inférieur aux quelque 570 ms visibles. La vidéo donne l’image composite. Elle ne permet pas de mesurer directement l’alpha de Slate ni de dater précisément le signal de reprise du moteur.

## Traitement

À la reprise, deux points centraux et deux points par colonne servent à repérer une couche haute et large par rapport aux bords de l’écran. Le fondu de 160 ms réduit progressivement sa contribution. Le contrôle reste actif au maximum 800 ms pour couvrir le retour tardif du fond noir. La réouverture de la pause ou la perte de la surface HDR annule le traitement. Un fondu commun aux bords reste en place et une protection progressive conserve les marques lumineuses du HUD.

Le passage utilise les deux textures déjà liées au compositeur. Le second registre du tampon de paramètres fournit la progression du fondu. Aucun transfert de pixels vers le processeur, aucune nouvelle interception et aucun réglage supplémentaire. Le démarrage, les profils, les niveaux HDR, le menu du mod et les raccourcis sont conservés.

La détection repose sur la forme observée. Un menu plus court ou une fermeture sans signal de reprise pourrait lui échapper. Un élément sombre au centre superposé au panneau pourrait aussi s’estomper pendant la transition.

## Vérification

Le test D3D11 WARP exerce les deux encodages HDR sur une grille synthétique. Il couvre un panneau texturé à alpha variable, ses bords, le rectangle opaque à 550 ms, un bloc court, les éléments lumineux ou latéraux et les fondus globaux. Le test temporel vérifie aussi l’annulation de la transition.

En jeu, conserver le même profil. Fermer la pause devant une zone lumineuse puis refaire le test depuis les cœurs. Le décor doit rester visible dès la fin du fondu, sans retour de rectangle ni découpe des lettres. Rouvrir aussitôt la pause et vérifier le panneau complet, le HUD et les fondus de chargement.

## Retour arrière

Jeu fermé, remettre les deux fichiers de la [V1.202](../downloads/DarksidersGenesis_V1.202_HDR10_STARTUP_TEST.zip) et conserver l’INI personnel.
