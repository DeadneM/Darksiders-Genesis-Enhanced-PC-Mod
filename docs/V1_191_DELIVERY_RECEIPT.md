# V1.191 — livraison debug

**Construite et contrôlée.** Windows x64, 87 tests passés. Le test D3D11 logiciel vérifie les pixels HDR10 et scRGB, dont la préservation du fond, le blanc réglable, la conversion des primaires et l'alpha. Le rendu du jeu sur l'écran du joueur reste à vérifier. [Contrôle GitHub](https://github.com/DeadneM/Darksiders-Genesis-Enhanced-PC-Mod/actions/runs/46297598688).

- Le code compilé correspond à ed8122769cac5f6ae427a59ddf9c494dc466e973.
- Le ZIP est publié dans 340fcf8cec2a18d4a692055002b7c142a64ecfdd. Empreinte SHA-256 BD7CA4B3BC690D506A51A33A746CF042A0C521779C73E34F35A687CFD6571C31. [Télécharger V1.191](https://raw.githubusercontent.com/DeadneM/Darksiders-Genesis-Enhanced-PC-Mod/340fcf8cec2a18d4a692055002b7c142a64ecfdd/downloads/DarksidersGenesis_V1.191_HDR_GAME_UI_COMPOSITION_TEST.zip).
- DarksidersGenesisMod.asi et dxgi.dll sont à la racine. L'intégrité, le format PE x64 et le lien direct sont vérifiés.
- Les 297 préférences de référence et les 254 anciennes archives sont conservées. CorrectGameUI vaut 1 par défaut pour les profils HDR éligibles.

[Diagnostic, réglages et critères d'essai](V1_191_HDR_GAME_UI_COMPOSITION_REVIEW.md).
