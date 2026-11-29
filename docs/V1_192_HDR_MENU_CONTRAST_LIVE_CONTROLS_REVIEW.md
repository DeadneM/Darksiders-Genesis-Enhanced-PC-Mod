# V1.192 — contraste des menus et réglages HDR en direct

Base cumulative V1.191. Le 29 novembre, le journal confirme le HDR10 2000, le buffer 10 bits et la liaison du shader corrigé. Le joueur confirme que le curseur 80/160 nits agit et que la scène 3D lui convient. Les menus des cœurs de monstres et de pause lui paraissent blanchis.

## Contraste sous les panneaux

La V1.191 compose la scène HDR en lumière linéaire. Un fond de 1600 nits couvert à 50 % par un panneau noir fournit encore environ 800 nits à travers le panneau. V1.192 comprime les hautes lumières de la scène en fonction du blanc de l'interface et de la couverture du panneau. La compression s'insère progressivement entre 5 % et 50 % de couverture. Les pixels sans interface ressortent à l'identique. La scène autour des menus suit le profil HDR actif.

## Réglages actifs

Les courbes 1000 et 2000 nits du même format HDR, la composition native et les métadonnées HDR10 s'appliquent pendant la session. La préférence est transmise au fil principal par une notification de la fenêtre du jeu. Le setter typé et les identifiants de fil sont vérifiés sur l'exécutable pris en charge. Le menu annonce la courbe et la composition lues sur le fil de rendu. La signalisation DXGI existante sert pour toute la famille de profils. Les métadonnées sont envoyées quand leurs valeurs changent et peuvent être ignorées par l'écran. [Métadonnées DXGI](https://learn.microsoft.com/en-us/windows/win32/api/dxgi1_5/nf-dxgi1_5-idxgiswapchain4-sethdrmetadata).

Les changements de famille HDR10/scRGB, de buffer, de signalisation ou de voie native/SDR s'appliquent au lancement dans cette version. Ces transitions demandent de reconfigurer la chaîne de présentation et les cibles de rendu. [Redimensionnement DXGI](https://learn.microsoft.com/en-us/windows/win32/api/dxgi/nf-dxgi-idxgiswapchain-resizebuffers).

## Essai et retour arrière

Avec le profil HDR10 et la composition Auto, comparer la pause et les cœurs de monstres dans une scène lumineuse, avec Correct game menu and HUD colors activé. Passer de 2000 à 1000 nits et vérifier la mise à jour du profil actif sans relance. Tester Standard puis Auto pendant la même session pour contrôler l'application de la composition. La luminosité du blanc reste réglable. L'essai logiciel compare les pixels HDR10 et scRGB sous des panneaux et hors interface. Le [ZIP V1.191](V1_191_DELIVERY_RECEIPT.md) est le retour arrière.
