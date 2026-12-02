# V1.195 — format d’entrée de la composition HDR

Base V1.194. L’aperçu a confirmé que le voile subsiste sans scène 3D. Il est retiré. Le mélange normal de V1.191 et la configuration en direct de V1.192 servent de base.

Au premier dessin reconnu du compositeur HDR, la build inscrit le format des deux vues D3D11 dans le journal. Ce relevé utilise les interceptions de rendu existantes, ne lit aucun pixel et ne modifie aucun réglage. Il mesure le format de la vue réellement liée au shader. Une vue UNORM requiert encore de vérifier si Slate a écrit des couleurs linéaires ou encodées. Une vue sRGB établit que le décodage matériel intervient. Le relevé n’établit pas à lui seul l’origine du voile.

Critère du diagnostic : lancer depuis Steam en HDR et Auto, ouvrir la pause, puis relever la ligne HDR Slate inputs dans le journal. Contrôler ensuite les couleurs du puits séparément. Retour arrière : V1.194.
