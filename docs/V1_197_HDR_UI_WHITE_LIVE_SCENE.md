# V1.197 — blanc de l’interface et exposition HDR

Base V1.196. Le joueur a confirmé que le décodage sRGB marche après un premier plantage GPU. La cause de ce plantage reste indéterminée.

Le décodage sRGB, la composition HDR de Slate et la signalisation DXGI sont automatiques pour les profils HDR du mod. Les anciennes cases ne sont plus affichées. Le blanc va de 1 à 2000 nits en direct et le bouton Default le fixe à 400 nits. Une valeur personnalisée existante reste conservée. Le test D3D11 vérifie le blanc à 2000 nits en HDR10 et scRGB.

Graphics → HDR → Scene regroupe le réglage d’exposition existant, appliqué au post-traitement de la caméra en direct. Le réglage est partagé avec le SDR. Le passage 1000/2000 nits dans la même famille reste en direct sur une sortie compatible. Le changement de famille ou de format de la sortie demande encore une relance. Les métadonnées HDR10 décrivent le signal et n’agissent pas sur le rendu de la scène.

Essai : pause et cœurs à 400, puis 800 et 2000 nits. Revenir à 400. En jeu, changer Scene exposure devant le puits, puis revenir à la valeur d’origine. Passer de 1000 à 2000 nits en gardant la famille HDR. Le retour arrière est le ZIP V1.196.
