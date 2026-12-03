# V1.198 — exposition directe de la scène HDR

Base V1.197. Le joueur valide le reste, mais ne voit pas d’effet avec les options HDR. Le journal de 13 h 42 confirme HDR10 2000, et l’INI contient le réglage de caméra à +1 EV. Les métadonnées n’altèrent pas les pixels du jeu.

Scene exposure agit désormais sur la lumière de la scène dans le compositeur Slate HDR, avant la superposition de l’interface. −1 EV divise sa luminance par deux et +1 EV la multiplie par deux, avec écrêtage aux limites de l’encodage. La plage est de −2 à +2 EV. À 0 EV le shader habituel sert directement. Le réglage de caméra V1.197 est de nouveau accessible sous post-traitement. Les modes de sortie restent soumis à leurs contraintes de format. Les paramètres du blanc de l’interface de V1.197 restent actifs.

Essai en HDR10 : même caméra devant le puits, comparer −1, 0 et +1 EV. Le puits doit s’assombrir puis s’éclaircir, avec la même luminosité sur le blanc opaque du HUD. Vérifier le retour à l’image habituelle à 0 EV. Retour arrière : V1.197.
