# V1.195 — format d’entrée de la composition HDR

Base V1.194. L’aperçu a confirmé que le voile subsiste sans scène 3D. Il est retiré. Le mélange normal de V1.191 et la configuration en direct de V1.192 servent de base.

Au premier dessin reconnu du compositeur HDR, la build inscrit le format des deux vues D3D11 dans le journal. Ce relevé utilise les interceptions de rendu existantes, ne lit aucun pixel et ne modifie aucun réglage. Il mesure le format de la vue réellement liée au shader. Une vue UNORM requiert encore de vérifier si Slate a écrit des couleurs linéaires ou encodées. Une vue sRGB établit que le décodage matériel intervient. Le relevé n’établit pas à lui seul l’origine du voile.

Critère du diagnostic : lancer depuis Steam en HDR et Auto, ouvrir la pause, puis relever la ligne HDR Slate inputs dans le journal. Contrôler ensuite les couleurs du puits séparément. Retour arrière : V1.194.

## Résultat en jeu du 2 décembre

À 10:03:42, V1.195 a relevé UI view format=87 et scene view format=24. La couche Slate est lue via DXGI_FORMAT_B8G8R8A8_UNORM, sans décodage sRGB matériel. La source scène HDR10 est DXGI_FORMAT_R10G10B10A2_UNORM. Le journal confirme le profil HDR10 2000 et la composition Auto appliquée. Les tests existants supposent une vue sRGB et ne reproduisent donc pas le format de la couche réelle. Il reste à établir le gamma écrit par les shaders Slate sur cette cible et à aligner le test sur le format et les valeurs effectivement écrits avant de modifier la conversion.

Suite d’audit statique. Le shader Slate courant dispose d’un chemin sRGB et d’un chemin sans conversion, sélectionnés par GammaValues.y. Les instructions du moteur à 0x145EC14–0x145EC37 et 0x14601DA–0x1460227 montrent que la valeur peut dépendre de l’état du renderer et des drapeaux du dessin. La seule valeur 87 du journal ne détermine pas quel chemin produit les pixels du panneau. Le test de composition a été aligné sur BGRA8 UNORM avec des entrées de référence linéaires explicites. Cela vérifie le contrat de notre shader, pas celui des dessins Slate. Éviter un décodage global tant que la valeur du panneau n’a pas été établie.
