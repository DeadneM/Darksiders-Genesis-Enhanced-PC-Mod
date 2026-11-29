# V1.191 — composition HDR des menus et du HUD

Base cumulative V1.190. Le lancement du 29 novembre confirme le profil HDR10 2000, le moteur 1/4/2, le buffer RGB10A2 et le signal PQ accepté par DXGI. Le joueur confirme que le problème restant concerne les menus ou le HUD. Certains réglages donnent également peu de retour visible.

## Composition de l'interface

Le cache global PCD3D_SM5 du jeu contient FCompositePS0 pour PQ et FCompositePS1 pour scRGB. Le code natif crée UITargetRT en BGRA8 sRGB et HDRSourceRT dans le format du viewport. Le shader lit l'interface au slot t0, la scène HDR au slot t1 et une LUT de composition au slot t2. Le gain d'interface se trouve à b0 + 0xAC. Le composeur natif utilise la LUT sur l'interface et atténue la scène sous les pixels partiellement transparents en fonction du gain. Sa formule contient une division par le gain.

Le candidat remplace uniquement la liaison de ces deux shaders reconnus par taille, CRC et empreinte complète. Le remplacement est limité au profil HDR déjà négocié par le mod. Il lit la couche d'interface sRGB en lumière linéaire et compose sa couverture avec la scène. Les pixels sans couverture d'interface ressortent à l'identique. Le HDR10 convertit les couleurs de l'interface vers BT.2020 et encode le résultat en PQ. Le scRGB utilise les primaires Rec.709 linéaires. Les lames, la caméra et la protection Alt+Tab reprennent le code V1.190.

## Réglages

- **Correct game menu and HUD colors** bascule la composition corrigée en direct. La case décochée retrouve le composeur natif HDR.
- **Game UI reference white** règle en nits la luminosité du blanc des menus du jeu et du HUD. Le gain enregistré est conservé. Un gain de 1 correspond à 160 nits. Le gain appliqué reste positif pour le composeur natif.
- **Output profile** choisit la courbe de scène HDR10 ou scRGB à 1000 ou 2000 nits. Auto demande la composition HDR du jeu quand la signalisation du mod est utilisée.
- Le buffer, la signalisation et les métadonnées HDR10 s'appliquent au redémarrage. Les métadonnées décrivent le contenu et l'écran peut les ignorer. [Comportement DXGI des métadonnées](https://learn.microsoft.com/en-us/windows/win32/api/dxgi1_5/nf-dxgi1_5-idxgiswapchain4-sethdrmetadata).

## Critères d'essai et retour arrière

Garder HDR10 2000 et Auto. Comparer la même page d'inventaire et le HUD avec la correction activée puis désactivée. Avec la correction active, comparer le blanc à 80 et à 160 nits en laissant le profil d'image identique. Vérifier l'indication de liaison du shader dans Diagnostics. Le contrôle D3D11 logiciel vérifie les pixels en HDR10 et scRGB avec des fonds synthétiques. L'écran du joueur et le chargement des shaders par le jeu demandent un essai. Le [ZIP V1.190](V1_190_DELIVERY_RECEIPT.md) sert de retour arrière.
