## V1.206 — bord animé du menu

- [x] Mesurer la largeur et le déplacement du trait sur les trois fermetures de la V1.205.
- [x] Ajouter les cas de bords irréguliers, d’interruption et d’icône claire au test de composition.
- [x] Vérifier les 88 tests Windows, le contenu du ZIP, les empreintes et les analyses locales de la V1.206.
- [ ] Vérifier la fermeture de la pause et des cœurs sur fond clair, le HUD et la réouverture rapide. [Protocole](V1_206_HDR_PAUSE_RIM.md).

## V1.205 — ombre à la fermeture des menus HDR

- [x] Relever le défaut résiduel en V1.204 et ajouter les cas de faible opacité et de bord discontinu au test de composition.
- [x] Contrôler les 88 tests Windows, le contenu du ZIP, les empreintes et les analyses locales de la V1.205.
- [x] Constater la persistance du trait dans la vidéo du 18 décembre. Reprendre le contrôle du HUD et de la réouverture en V1.206.

## V1.204 — contrôle du fondu HDR

- [x] Retirer le ZIP V1.203 de la liste bêta et conserver la V1.202.
- [x] Examiner les changements de sources par rapport à la V1.202 et séparer la compilation de la publication.
- [x] Vérifier le [lot V1.204](V1_204_HDR_PAUSE_REVIEW.md) et documenter les résultats des analyses Defender.
- [x] Limiter la livraison au ZIP d’origine à deux fichiers et vérifier l’emplacement de l’INI personnel à côté de l’ASI.
- [x] Recueillir le retour en jeu. Le cadre est encore très léger, suivi en V1.205.

## V1.203 — fermeture de la pause en HDR

- [x] Vérifier les mises en quarantaine et les empreintes des fichiers V1.202 installés.
- [ ] Obtenir un verdict sur le ZIP V1.203 avant toute reprise des essais. [Alerte Defender](V1_203_HDR_PAUSE_FADE.md#alerte-defender).

- [x] Confirmer le retour du HDR10 en V1.202 et repérer le retour du fond noir dans la vidéo.
- [ ] Valider la transition sans silhouettes, rectangle tardif ou disparition du HUD. [Test V1.203](V1_203_HDR_PAUSE_FADE.md).

## V1.202 — démarrage HDR10

- [x] Identifier dans le journal V1.201 le refus de la présentation HDR10 malgré le tampon RGB10A2.
- [x] Démarrage en HDR10 confirmé par le joueur et le journal V1.202. Le défaut de fermeture est repris en V1.203. [Procédure](V1_202_HDR10_STARTUP.md).

## V1.201 — menus HDR

- [x] Rendu HDR de V1.200 confirmé par le joueur.
- [ ] Valider la disparition du fond noir sans altération du HUD, des fondus ou des réglages sauvegardés. [Procédure](V1_201_HDR_MENU_EXIT.md).

## V1.168 — VALIDÉE, promotion main et release

Validation globale de l’utilisateur enregistrée. Build Windows Release existante réutilisée à l’identique : 85/85 tests, TAA/netteté désormais validés en jeu. Publication stable sans recompilation ni remplacement des fichiers installés. [Périmètre et empreinte](V1_168_MAIN_RELEASE.md).

---

## V1.168 installée — TAA optionnel à tester

85/85 suites Windows, aucun avertissement/erreur C++ détecté. Deux binaires contrôlés et installés avec sauvegarde, INI personnel et raccourcis conservés. TAA/netteté OFF par défaut ; rendu EXPÉRIMENTAL, validation en jeu à faire. Main V1.167 et 232 anciennes archives intactes. [Livraison, ZIP et test](V1_168_DELIVERY_RECEIPT.md).

---

## V1.168 préparée — TAA optionnel, chargeur inchangé, sans build

Depuis main V1.167 validée : case TAA/netteté OFF par défaut, deux réglages globaux avec restauration native. Contrats EXE vérifiés hors jeu, 252 anciennes valeurs préservées. Aucun build/test C++ ni essai en jeu ; trois clés ajoutées au profil du dépôt seulement. Audit dxgi : proxy système + chargement ASI + Skip Logos précoce ; pas de dépendance privée obligatoire de l’ASI, cause de l’ancien échec Ultimate Loader non établie. [Périmètre, preuves et essais futurs](V1_168_TAA_LOADER_REVIEW.md).

---

## Main V1.167 publié — recherche communautaire terminée, sans build

Validation globale enregistrée, main `6795f47` publié avec le ZIP testé inchangé ; aucune exécution Actions déclenchée pour cette promotion. Étude sur debug : TAA/netteté et budget de textures sont des candidats optionnels ; DXVK exige d'abord un examen du chargeur, DX12 un backend compatible. Aucun nouveau correctif, réglage ou téléchargement de DLL appliqué. [Résultats, sources, compatibilité et suite](COMMUNITY_FIX_REVIEW_2026_11_13.md).

---

## V1.167 — validation globale, promotion main sans build

L'utilisateur valide tout le lot le 13 novembre et demande sa publication sur main, sans compilation. Les réserves de test précédentes sont levées par cette validation globale ; les scénarios précis non décrits ne sont pas inventés. ZIP/sources V1.167 existants réutilisés à l'identique. Suite sur debug : recherche de correctifs communautaires, sans build pour l'instant. [Périmètre et promotion](V1_167_MAIN_PROMOTION.md).

---

## V1.167 — écharpe Stoneskin VALIDÉE

Retour utilisateur du 13 novembre : correction réussie. Écharpe V1.167 retenue ; synergie et sons des chevaux V1.166 restent acquis. Base debug à préserver : V1.167. Contre-esquive encore à tester ; coop complète en dernier. Aucune nouvelle build, installation ou promotion main. [Validation et portée](V1_167_USER_VALIDATION.md).

---

## V1.167 disponible sur debug — écharpe Molten de même famille

**CONSTRUIT / CONTRÔLÉ : 84/84 suites Windows ; rendu EXPÉRIMENTAL.** Candidat Gold rejeté retiré : shader natif double face MM_Basic et copie complète du revêtement Molten, sans transfert partiel. Sans Molten, feu explicitement coupé. Corps/FX, synergie et sons validés conservés ; Contre-esquive encore non testée. 252 valeurs inchangées, main V1.164 intacte. [ZIP](https://raw.githubusercontent.com/DeadneM/Darksiders-Genesis-Enhanced-PC-Mod/700335bc5fa08bd4b579b512459dd738e9cfe77c/downloads/DarksidersGenesis_V1.167_NATIVE_MOLTEN_CLOTH_TEST.zip) · [Livraison, limites et essais](V1_167_DELIVERY_RECEIPT.md).

---

## V1.167 préparée — correction de la régression écharpe Molten

V1.166 : synergie et sabots VALIDÉS par l'utilisateur ; Contre-esquive encore NON TESTÉE ; écharpe sans feu REJETÉE. Candidat Gold retiré au profit d'un shader double face de la même famille que Molten, avec copie complète du revêtement natif. Nettoyage de la traduction partielle, séparation sans feu/avec Molten, corps et fonctions validées conservés. **PRÉPARÉ / EXPÉRIMENTAL, contrôles Windows à venir.** Main V1.164 et 252 valeurs inchangées. [Diagnostic, périmètre et tests](V1_167_REVIEW.md).

---

## V1.166 disponible sur debug — lot options natives, écharpe et sabots

**CONSTRUIT / CONTRÔLÉ : 84/84 suites Windows ; EXPÉRIMENTAL en jeu.** Refus écharpe par padding corrigé, sabots sur le sol privé, Contre-esquive Vanilla/OFF et synergie Vanilla/Inverted/No Swap. Deux nouvelles clés natives par défaut, 250 anciennes valeurs conservées ; main V1.164 et INI personnel intacts. [ZIP](https://raw.githubusercontent.com/DeadneM/Darksiders-Genesis-Enhanced-PC-Mod/c8834113d659aa0e7daf4762cf17f0af4565ac55/downloads/DarksidersGenesis_V1.166_NATIVE_ABILITY_OPTIONS_TEST.zip) · [Livraison, limites et tests](V1_166_DELIVERY_RECEIPT.md).

---

## V1.165 disponible sur debug — découverte allégée et écharpe double face

**CONSTRUIT / CONTRÔLÉ : 83/83 suites Windows, aucun avertissement C++ détecté. EXPÉRIMENTAL en jeu.** Optimisation des lectures de découverte et des reprises d'assets ; candidat écharpe cumulé. Bugs natifs étudiés, aucun nouveau patch moteur sans preuve. 250 valeurs et acquis V1.164 conservés, main inchangée. [ZIP](https://raw.githubusercontent.com/DeadneM/Darksiders-Genesis-Enhanced-PC-Mod/78c13a4f6240fd7c5e9b730188e31f7087a6ecf1/downloads/DarksidersGenesis_V1.165_DISCOVERY_CLOTH_TEST.zip) · [Contrôles, limites et test regroupé](V1_165_DELIVERY_RECEIPT.md).

---

## V1.165 debug — optimisation globale et candidat écharpe

Réduction des lectures de découverte des capacités, reprise de ressources en attente/épuisée allégée, candidat écharpe double face cumulé. Étude des bugs natifs effectuée ; pas de nouveau patch moteur sans preuve. **PRÉPARÉ / EXPÉRIMENTAL, compilation et contrôles GitHub à venir.** 250 valeurs et acquis V1.164 conservés ; main inchangée. [Périmètre, limites et test regroupé](V1_165_REVIEW.md).

---

## Seconde revue du candidat écharpe — sans compilation

Contrôles préparés pour Abyssal et la restauration exacte. Le chemin de recherche évite désormais les vérifications du chargeur/menus pendant les délais de reprise ou après épuisement des essais ; budget et règles de reprise conservés. Copie complète toujours unique par MID. Aucun build ni test C++ exécuté, aucun gain de FPS mesuré. [Résultats comparés et file de suite](SCARF_PREBUILD_SECOND_REVIEW.md).

---

## Écharpe double face — candidat debug, sans build

Implémentation préparée : matériau privé double face cuit, textures natives du skin équipé, émission Molten ciblée et repli vers le revêtement précédent. Corps/particules/marche aérienne/configuration inchangés. NON CONSTRUIT, NON VALIDÉ ; tests ajoutés mais pas exécutés, coût de copie et rendu à vérifier. Main reste la V1.164 validée, compilation toujours différée. [Périmètre, limites et tests](NEXT_STONESKIN_SCARF_REVIEW.md).

---

## Suite debug sans build — écharpe Stoneskin

Main V1.164 publié au commit e0ac8a44a9fc79425218c452efab7128acecb56f, sources/ZIP inchangés et aucune exécution Actions déclenchée. Recherche de tissu double face poursuivie sur les fichiers locaux : candidats identifiés, compatibilité des masques/du feu à résoudre avant modification. Aucun correctif de rendu annoncé ni binaire créé. [Étude et prochaine étape](NEXT_STONESKIN_SCARF_REVIEW.md).

---

## V1.164 validée — promotion main sans nouvelle compilation

Marche/course aérienne sur sol privé validée par l’utilisateur le 12 novembre 2026. Publication de la base exacte testée sur main demandée, sans build ; ZIP et sources V1.164 existants réutilisés, réglages inchangés. Suite sur debug : envers de l’écharpe Stoneskin, sans build pour l’instant. [Validation, périmètre et absence de compilation](V1_164_MAIN_PROMOTION.md).

---

## V1.164 disponible sur debug — sol invisible sous le cheval

**CONSTRUIT / CONTRÔLÉ : 83/83 suites Windows, aucun avertissement C++ détecté ; EXPÉRIMENTAL en jeu.** Remplace le vol et les réglages V1.163 rejetés par Walking natif sur un plan privé. Même option/Saut/délai, 250 valeurs inchangées, main et archives intactes. Aucun acteur/asset créé. [ZIP](https://raw.githubusercontent.com/DeadneM/Darksiders-Genesis-Enhanced-PC-Mod/1b081e9b34b27ff2082227469414a2d9e096a541/downloads/DarksidersGenesis_V1.164_MOUNTED_PRIVATE_FLOOR_TEST.zip) · [Reçu et test de marche/course](V1_164_DELIVERY_RECEIPT.md).

---

## V1.164 — marche native sur un sol invisible

V1.163 rejetée comme correction du flottement. Remplacement du vol par Walking natif sur un plan privé sous la capsule ; retrait des deux hooks de réglage V1.163. Maintien/sauts/délai conservés, aucun acteur/asset créé, configuration inchangée. EXPÉRIMENTAL, contrôles Windows GitHub à venir ; animations et physique à vérifier en jeu. [Périmètre et preuves](V1_164_REVIEW.md).

---

## V1.163 disponible sur debug — réponse au sol de la marche aérienne

**CONSTRUIT / CONTRÔLÉ : 83/83 suites Windows GitHub, aucun avertissement C++ détecté ; EXPÉRIMENTAL en jeu.** Friction/freinage au sol et vitesse de marche appliqués pendant la marche aérienne, sprint natif conservé. Maintien, sauts, délai et 250 valeurs de configuration inchangés. Base V1.162 appréciée, main V1.159 et anciennes archives intactes. [ZIP](https://raw.githubusercontent.com/DeadneM/Darksiders-Genesis-Enhanced-PC-Mod/b1177206ad04c5d11df9886e5f89982c50089f79/downloads/DarksidersGenesis_V1.163_MOUNTED_GROUND_RESPONSE_TEST.zip) · [Reçu et test comparatif](V1_163_DELIVERY_RECEIPT.md).

---

## V1.163 — marche aérienne, réponse au sol

Base V1.162 appréciée ; correction ciblée du flottement : valeurs natives de friction/freinage au sol et vitesse de marche, sprint natif conservé. Maintien, sauts et délai de relâchement inchangés ; aucun paramètre INI ajouté. EXPÉRIMENTAL, contrôles Windows GitHub à venir. Main V1.159 intacte, écharpe toujours ouverte. [Périmètre et test](V1_163_REVIEW.md).

---

## V1.162 disponible sur debug — chevaux dans le vide

**CONSTRUIT / CONTRÔLÉ : 83/83 suites Windows GitHub, aucun avertissement C++ détecté ; EXPÉRIMENTAL en jeu.** Gameplay → Horse : marche aérienne OFF par défaut, action Saut native et délai de chute réglable 0–1 s (0,2 s par défaut). Base V1.161 conservée ; deux nouvelles clés, anciennes valeurs/commandes identiques, main V1.159 et 226 anciennes archives intactes. Envers d'écharpe toujours ouvert ; pas d'optimisation moteur annoncée. [ZIP](https://raw.githubusercontent.com/DeadneM/Darksiders-Genesis-Enhanced-PC-Mod/772b831f6e67750e2e951fa299dfbe67c7211051/downloads/DarksidersGenesis_V1.162_MOUNTED_AIR_WALK_TEST.zip) · [Reçu et tests](V1_162_DELIVERY_RECEIPT.md).

---

## V1.162 — marche aérienne expérimentale des chevaux

Option indépendante OFF par défaut, action Jump native, délai de chute réglable 0–1 s (0,2 s par défaut). Base V1.161 conservée ; saut et coop acceptés, main V1.159 intacte. Lecture native réussie sans modification du jeu. Implantation prête pour contrôles GitHub, PAS encore validée en jeu. Envers d’écharpe et étude de performance restent ouverts. [Périmètre et tests](V1_162_REVIEW.md).

---

## V1.161 disponible sur debug — premier lancement Stoneskin

**CONSTRUIT / CONTRÔLÉ : 82/82 suites Windows GitHub, aucun avertissement C++ détecté. EXPÉRIMENTAL en jeu pour ce correctif.** Courte attente du premier statut natif avant création de l'explosion ; pas de relance du pouvoir. Saut/raccourci validés et coop acceptée conservés, peau/écharpe/aura/dégâts inchangés. Main reste V1.159. [ZIP](https://raw.githubusercontent.com/DeadneM/Darksiders-Genesis-Enhanced-PC-Mod/050ff8edf221d4bf21763e7da0eb071adba12078/downloads/DarksidersGenesis_V1.161_STONESKIN_FIRST_STATUS_TEST.zip) · [Reçu et test ciblé](V1_161_DELIVERY_RECEIPT.md).

---

## V1.161 — première explosion Stoneskin

V1.160 : saut validé, raccourci OK ; première explosion absente, suivantes présentes. Attente bornée du premier statut natif pour éviter l'abandon prématuré du ticket. **EXPÉRIMENTAL, contrôles GitHub à venir.** Aucun changement des acquis. [Périmètre](V1_161_REVIEW.md).

---

## V1.160 bêta disponible sur debug

**CONSTRUIT / CONTRÔLÉ : 82/82 suites GitHub Windows, aucun avertissement C++ détecté. EXPÉRIMENTAL en jeu pour ce lot.** Saut Mayhem/Rampage, défaut D-pad bas sans écraser les profils existants, reprise bornée des explosions Stoneskin refusées. Écharpe/aura/dégâts conservés ; coop de base acceptée. Main reste V1.159 ; aucun jeu installé/lancé ni ancien paquet retéléchargé. [ZIP](https://raw.githubusercontent.com/DeadneM/Darksiders-Genesis-Enhanced-PC-Mod/1e8c3b672e86e4ad95bb1948faf7add96bae047c/downloads/DarksidersGenesis_V1.160_MOUNT_JUMP_STONE_RETRY_TEST.zip) · [Reçu et trois essais](V1_160_DELIVERY_RECEIPT.md).

---

## V1.160 bêta en préparation

Base V1.159 ; saut Mayhem/Rampage, visée sans tir sur D-pad bas par défaut et reprise bornée des créations d'explosion Stoneskin refusées. Coop/P2 validée par l'utilisateur. **EXPÉRIMENTAL, compilation GitHub à venir.** Main et anciens ZIP conservés. [Périmètre](V1_160_REVIEW.md).

---

## 11 novembre — coop/P2 validée

L'utilisateur confirme le point coop/P2 : « cest verifier tout est ok ». Validation enregistrée ; saut des quatre chevaux et D-pad bas restent préparés localement, explosion Stoneskin à finaliser avant compilation. Aucun nouveau build livré.

---

## 11 novembre — suite locale de V1.159

Saut : Mayhem/Rampage ajoutés au filtre existant ; visée sans tir : D-pad bas seul par défaut, réglages personnels conservés. **PRÉPARÉ LOCAL / NON COMPILÉ / NON VALIDÉ EN JEU.** Explosion Stoneskin intermittente distincte de l'aura Molten, à traiter ; coop/P2 différée. Aucun téléchargement ni installation. [État et suite](OPEN_REPAIRS_2026_11_11.md).

---

## V1.159 stable disponible sur main

**CONSTRUIT / CONTRÔLÉ / PUBLIÉ : 82/82 suites GitHub Windows x64, aucun avertissement C++ détecté.** Même code de gameplay que la V1.158 acceptée, identifiant stable ; réglages conservés. ZIP deux binaires sans INI/README, lien public et découverte updater vérifiés, anciennes archives préservées. Écharpe/menu acceptés, cheval favorable avec réserve ; ancienne intermittence Molten non reproduite, coop différée. Aucun nouvel essai en jeu du binaire recompilé ni installation automatique. [ZIP stable](https://raw.githubusercontent.com/DeadneM/Darksiders-Genesis-Enhanced-PC-Mod/327a913a91af57980fc2e6b3471e3999484a89ed/downloads/DarksidersGenesis_V1.159_STABLE_CUMULATIVE.zip) · [Reçu et limites](V1_159_DELIVERY_RECEIPT.md).

---

## V1.159 stable — promotion de la V1.158 acceptée

Publication sur main et compilation Windows x64 explicitement demandées. Même code de gameplay que la dernière bêta, nouveau numéro stable pour conserver son archive. **CONSTRUCTION ET CONTRÔLES À VENIR.** Écharpe/menu acceptés, cheval favorable avec réserve ; aura Molten passée sur le dernier essai, intermittence historique non reproduite, coop différée. Réglages et anciennes archives conservés. [Périmètre et limites](V1_159_MAIN_PROMOTION.md).

---

## Finition V1.158 — aura Molten retestée avec succès

Retour utilisateur : « ca a marcher a chaque fois » pour l'aura de lave de Strife. Capture autorisée en lecture seule : aura Molten niveau 2 active et non masquée ; aucun nouveau correctif nécessaire démontré. Ancien défaut intermittent non reproduit, sans cause annoncée réparée. Écharpe/menu validés, cheval favorable avec réserve ; coop différée. **Même binaire V1.158, aucun build ni réglage modifié.** [Essai et limites](V1_158_FINAL_REVIEW.md).

---

## Retour utilisateur V1.158 — écharpe et menu acceptés

**VALIDÉ par l'utilisateur : écharpe, menu.** Cheval : retour favorable « a l'air OK », à conserver avec cette réserve. Nouveau suivi distinct : effet de lave au sol parfois absent pendant Stoneskin, probablement lié à un cœur ; cause non établie. Les données natives identifient une aura Molten Hound séparée des matériaux pierre/feu. Aucun nouveau correctif, build ou relevé en jeu dans ce retour. GPU déjà accepté ; coop différée. [Retour, piste native et références des quatre chevaux](V1_158_USER_FEEDBACK_AURA.md).

---

## V1.158 installée — feu natif, chargement à cheval, caméra sous le menu

**CONSTRUIT / CONTRÔLÉ / INSTALLÉ : 82/82 tests GitHub, aucun avertissement C++ détecté. EXPÉRIMENTAL en jeu.** Substitution de texture rejetée retirée, deux sources natives Stoneskin A ; disponibilité des passifs du cheval au chargement ; orbite manette sous le menu et souris réservée à l'édition. Sauvegarde V1.157, INI/raccourcis/Engine.ini/PAK préservés. Clics acceptés, GPU validé, coop différée. 248 valeurs et 222 anciennes archives conservées, main V1.153 intacte. [Livraison et trois essais](V1_158_DELIVERY_RECEIPT.md).

---

## V1.158 en préparation — feu, chargement à cheval et orbite manette

Clics du menu V1.157 validés, actions favorables avec réserve ; feu de l'écharpe absent et cheval sans flammes restent ouverts. Substitution de texture rejetée retirée, deux sources Stoneskin A natives, reprise bornée de l'initialisation des passifs du cheval, orbite au stick sous le menu avec souris réservée à l'édition. **EXPÉRIMENTAL, contrôles GitHub à venir.** GPU accepté, coop différée, main V1.153 conservée. [Périmètre et preuves](V1_158_MOUNT_CLOTH_PAD_REVIEW.md).

---

## V1.157 installée — menu, cheval et écharpe

**CONSTRUIT / CONTRÔLÉ / INSTALLÉ : 82/82 tests GitHub, aucun avertissement C++ détecté. EXPÉRIMENTAL en jeu.** Clics souris et F1–F12 sous le menu, lifecycle dash/stomp ; corrections cheval/écharpe V1.156 cumulées. Sauvegarde V1.155 vérifiée, INI/raccourcis/Engine.ini/PAK préservés, pas de relance du jeu. GPU accepté, coop différée. 248 valeurs et 221 anciennes archives conservées, main reste V1.153. [ZIP, reçu et essais](V1_157_DELIVERY_RECEIPT.md).

---

## V1.157 en préparation — menu à reprendre avant installation

Retour V1.155 : clics souris cassés et fonctions encore suspendues sous l'éditeur. Réparation du routage DOWN/UP, maintien du lifecycle dash via Runtime, raccourcis F1–F12 hors saisie/capture. Cheval et écharpe V1.156 repris. **GPU après fermeture/redémarrage VALIDÉ par l'utilisateur ; coop différée.** Nouvelle compilation GitHub à venir, rien installé. [Périmètre et limites](V1_157_MENU_INPUT_REVIEW.md).

---

## V1.156 en préparation — cheval natif et écharpe

Capture en lecture seule : effets du premier Despair chargés mais inactifs ; rappel natif rétablit les effets selon l'utilisateur. Reprise unique de la liste passive native après possession stable, et texture propre à l'écharpe conservée dans le MID Stoneskin. **EXPÉRIMENTAL, contrôles GitHub et validation en jeu à venir.** INI/défauts conservés, main V1.153 intacte. [Périmètre, preuves et limites](V1_156_NATIVE_MOUNT_SCARF_REVIEW.md).

---

## V1.155 disponible sur debug — 5 novembre 2026

**CONSTRUIT et CONTRÔLÉ : 81/81 tests GitHub, aucun avertissement de compilation détecté. EXPÉRIMENTAL en jeu.** Séparation des règles de gameplay et de la capture des commandes du menu ; navigation manette brute, maintien des règles TPS et reprises d'état. 248 valeurs conservées, ZIP deux binaires, updater/Defender contrôlés ; main reste V1.153. Poussières V1.154 validées sur Strife à pied. Flammes natives du cheval et transparence d'écharpe Stoneskin restent ouverts. [Livraison et essais](V1_155_DELIVERY_RECEIPT.md) · [Suivi des effets natifs](V1_155_OPEN_NATIVE_VISUALS.md).

---

## V1.155 en préparation — menu et règles de gameplay

V1.154 : poussières de dash validées par l'utilisateur sur Strife à pied ; confusion avec le stomp levée. Capture en lecture seule : huit rendus, Hidden et Native observés, 1 124 échantillons sans erreur. Nouvelle bêta V1.155 : séparation du maintien des règles de gameplay et de la capture des commandes par le menu ; contrôles GitHub en cours. Main reste sur V1.153. Flammes manquantes à la première apparition du cheval et transparence de l'écharpe sous Stoneskin sont ajoutées à la file d'analyse. [Périmètre et limites](V1_155_MENU_RUNTIME_REVIEW.md).

---

## V1.154 disponible sur debug — 5 novembre 2026

**CONSTRUIT et CONTRÔLÉ**, 81/81 tests Windows GitHub, aucun avertissement de compilation détecté. Base V1.153 désormais sur main. Nouveau choix commun aux deux héros : huit poussières de dash natives, Native et Hidden ; compatibilité de l'ancien masquage conservée. ZIP deux binaires sans INI/README, téléchargement/updater/Defender vérifiés, 247 anciens défauts préservés. **EXPÉRIMENTAL en jeu pour ces apparences.** [ZIP, limites et essais](V1_154_DELIVERY_RECEIPT.md).

---

## V1.154 en préparation sur debug — 5 novembre 2026

Base V1.153 acceptée désormais sur main. Nouvelle bêta : huit rendus natifs de poussière de dash, communs aux deux héros, dans Appearance → Effect appearances → Other effects. Défaut Native, ancien masquage prioritaire, mêmes 460 assets et fabrique existante. Aucun changement du dash, de la visée ou de Stoneskin. **EXPÉRIMENTAL, contrôles GitHub et essai en jeu à venir.** [Périmètre et test groupé](V1_154_NATIVE_DASH_APPEARANCES_REVIEW.md).

---

## V1.153 sur main - 5 novembre 2026

Promotion explicitement autorisee de la derniere beta acceptee. Sources et ZIP V1.153 identiques, 81/81 controles GitHub existants ; pas de recompilation. Les nouveaux effets restent sur debug pour la prochaine beta. [Base, livraison et limites](V1_153_MAIN_PROMOTION.md).

---

## 5 novembre 2026 — retour V1.153 et suite apparences

**VALIDÉ par l'utilisateur sur ses derniers essais, sans problème majeur observé.** Récupérations coffre/dash acceptées avec sa réserve sur le résultat ; aucun gain chronométré annoncé. Deux passes sur 11 fichiers récents (1 121 lignes) : aucune nouvelle suppression démontrée, code conservé. Recherche native : huit rendus de poussière de dash partagés par les deux héros, exports et notifications vérifiés ; aucun nouveau choix au menu dans ce relevé. Coop/P2 reste différé, persistance GPU à confirmer. [Double audit](V1_153_DOUBLE_AUDIT.md) · [Inventaire et limites](NATIVE_APPEARANCE_RESEARCH_2026_11_05.md).

---

## 5 novembre 2026 — V1.153 disponible sur debug

**CONSTRUIT et CONTRÔLÉ**, 81 tests Windows GitHub. Le rework dash/stomp V1.152 est VALIDÉ par l'utilisateur et dispose maintenant de sa case ON par défaut. Player Movement est réorganisé. Stoneskin reçoit une reprise bornée des refus, une protection des statuts incomplets et des caches de fonctions. **EXPÉRIMENTAL en jeu** pour ces modifications et le coût CPU. [Livraison et essais](V1_153_DELIVERY_RECEIPT.md).

---

## 5 novembre 2026 — V1.152 disponible sur debug

**CONSTRUIT et CONTRÔLÉ** par 81 tests Windows GitHub. **EXPÉRIMENTAL en jeu.** Appui court/maintenu pour le dash aérien de Strife, reprise de visée après interruption, matériaux natifs de Stoneskin. Le filtre Moloch validé est repris de V1.151. GPU après fermeture à tester. [ZIP, contrôles et essais](V1_152_DELIVERY_RECEIPT.md).

---

## V1.151 — trait/arc natif, réception aérienne et GPU après fermeture

**CONSTRUIT / CONTRÔLÉ sur debug : 78/78 suites GitHub, aucun avertissement de compilation détecté sur la source finale. EXPÉRIMENTAL en jeu.** Base cumulative V1.150, protection Moloch validée conservée. Catalogue des 168 variantes natives du trait/arc ; essais dash/stomp et sortie de pose Strife ; écriture GPU après fermeture ; Moloch Boss Crash Fix renommé, défaut ON. ZIP deux binaires sans INI/README, 246 valeurs et 55 actions conservées, anciennes archives/main/archive intacts. [Livraison et test groupé](V1_151_DELIVERY_RECEIPT.md). Aucun jeu lancé ni fichier du jeu installé par l'agent.

---

## V1.150 — reprise ciblée des ressources visuelles

**CONSTRUIT / CONTRÔLÉ sur debug : 78/78 suites GitHub, aucun avertissement de compilation détecté.** Base cumulative V1.149 et garde sous-titres V1.148 VALIDÉ conservés. Reprise ciblée des ressources sélectionnées et des dépendances actives Stoneskin, demandes bornées et séparées par joueur/armure. **EXPÉRIMENTAL en jeu** : ni disponibilité/rendu ni coût FPS validés. ZIP/updater/Defender contrôlés ; 246 clés et 55 actions conservées, main/archive intacts. [Livraison et test groupé](V1_150_DELIVERY_RECEIPT.md). Pose et dash/stomp restent ouverts ; aucune installation automatique.

---

## V1.149 — correctif sous-titres validé, menu System et préférence GPU au démarrage

**CONSTRUIT / CONTRÔLÉ sur debug : 77/77 suites GitHub, aucun avertissement de compilation détecté.** Base V1.148 et correctif sous-titres VALIDÉ par l'utilisateur, conservé ; case déplacée dans Gameplay → System and startup. GPU appliqué avant lecture de la configuration UE et préférence sauvegardée immédiatement ; filtre de visée invalidé lors des changements de contexte natifs. Ces deux corrections restent **EXPÉRIMENTALES en jeu**. ZIP/updater/Defender contrôlés, 246 clés et 55 actions conservées, main/archive intacts. [Livraison et essais](V1_149_DELIVERY_RECEIPT.md). [Pose, Stoneskin et dash aérien encore ouverts](V1_149_OPEN_REPAIRS_AUDIT.md).


---

## V1.148 — essai du crash sous-titres et palette du bouclier épurée

**CONSTRUIT / CONTRÔLÉ sur debug : 75/75 suites GitHub ; correctif EXPÉRIMENTAL en jeu, non installé par l'agent.** Base V1.147 validée hors crash. Garde désactivable de la commande stencil invalide capturée ; sous-titres conservés, aucun réglage du jeu forcé. Quatre variantes Vampiric et Grasping shadows retirées de la seule palette Legion : 23 choix visibles et IDs restants stables. ZIP/updater vérifiés, 245 anciennes valeurs et 55 actions conservées ; code machine du proxy identique à V1.147. [Livraison et essai avec sous-titres réactivés](V1_148_DELIVERY_RECEIPT.md).


---

## V1.147 — bouclier : référence native réelle, original réglable et chargement ciblé

**CONSTRUIT / CONTRÔLÉ, EXPÉRIMENTAL en jeu ; disponible sur debug, non installé par l'agent.** Base V1.146 bouclier repris après retour non validé : vrai composant+0x78, ancien garde+0x58 nul corrigé, rendu privé et réglages actifs. Taille0 bouclier/Léviathan ; Native et Original réglable distincts ; 28 choix/26 effets, chargement du seul effet sélectionné. **74/74 suites GitHub**, ZIP/updater contrôlés, 245 valeurs et 55 actions conservées, main/archive intacts. [Livraison, limites et essais](V1_147_DELIVERY_RECEIPT.md). Crash RenderThread après cinématique du 3 novembre analysé et sauvegardé, cause non confirmée ; aucun correctif RHI annoncé. Autres sujets ouverts inchangés.

---

## V1.146 livrée — contrôles terminés, essai en jeu attendu

Profils taille/position bouclier et Léviathan Strife/War, recherche des assets tardifs : 72/72 contrôles GitHub, ZIP/updater vérifiés. Water sphere retenue et Stinger validé conservés. Retour au natif après chargement encore à tester ; Belial/Dagon restent indisponibles si non chargés. Voir [livraison et suite](V1_146_DELIVERY_RECEIPT.md). Stoneskin intermittent, pose et dash aérien restent ouverts/reportés. Aucune installation ni capture mémoire.

**V1.145 disponible sur debug, non installée par l’agent.** [Livraison et essais](V1_145_DELIVERY_RECEIPT.md).

## V1.145 - Borrower réduit et disparition liée au bouclier natif

**CONSTRUIT / CONTRÔLÉ, EXPÉRIMENTAL en jeu. GitHub : 71/71 contrôles, aucun avertissement détecté ; ZIP publié.** Stinger validé conservé ; Rampage/Chaos retirés du choix de barrière, remplacés par Belial/Dagon/eau. Borrower=4 conservé, taille 60 %. Suivi borné des seuls composants de remplacement, fin liée à la référence de particules du statut natif. [Preuves, périmètre et essais](V1_145_OWNED_SHIELD_TEST.md).

Stoneskin pierre/feu intermittent, cause non établie ; pas de lien confirmé avec le choix de barrière. Garde des matériaux inchangé ; aucun relevé VM_READ démarré après la demande d’attendre. Pose et dash aérien toujours ouverts/reportés. Aucun fichier de jeu/INI personnel modifié par l’agent.

---

**V1.144 disponible sur debug, non installée par l’agent.** [Livraison, lien et essais](V1_144_DELIVERY_RECEIPT.md).

## V1.144 - barrières alternatives et Stinger validé

**CONSTRUIT / CONTRÔLÉ, variantes EXPÉRIMENTALES en jeu. GitHub : 70/70 contrôles, aucun avertissement détecté ; ZIP publié.** Remplace la Fire aura rejetée par trois véritables boucliers : Rampage, Chaos et sphère Borrower, dans le groupe dédié en bas d’Appearance et pour les deux vues. Native=0/Hidden=1 conservés ; Stinger validé inchangé. [Objectif, preuves, limites et essais](V1_144_SHIELD_VARIANTS_TEST.md).

Pose après changement de munition toujours en diagnostic, aucun correctif annoncé. Le défaut concerne tout le haut du corps avec un ou deux pistolets. Dash aérien reporté. V1.143 observée dans le dernier journal ; baisse du coût CPU Stoneskin échantillonné, sans preuve FPS/GPU. Aucun fichier de jeu/INI personnel remplacé par l’agent.

---

**Livraison V1.143 disponible sur debug, non installée.** [ZIP, contrôles et essais](V1_143_CORE_DELIVERY_RECEIPT.md).

## V1.143 - lot Stoneskin et visuels de cœurs

**CONSTRUIT / CONTRÔLÉ, EXPÉRIMENTAL en jeu. GitHub Windows : 70/70 contrôles et ZIP publié, aucun avertissement détecté.** Optimisation CPU Stoneskin, bouclier Porte-bouclier de la Légion (ShieldDemon : Native/Hidden/Fire aura) et cristal Stinger (Native/Hidden). Deux groupes en bas d’Appearance après Leviathan, dans les deux vues. [Objectif, preuves, limites, essais et repli](V1_143_STONESKIN_CORE_VISUALS_TEST.md).

Pose de visée après changement de munition encore ouverte ; aucune correction sans preuve. Dash aérien reporté explicitement. V1.142 reste installée ; aucun fichier de jeu ni INI personnel remplacé. Le lot complet passe aussi 70/70 contrôles ; aucun gain de fluidité ou rendu visuel n’est encore validé en jeu.

---

## V1.143 — préparation Stoneskin, bouclier et pose

**CONSTRUIT / CONTRÔLÉ sur GitHub : 70/70 contrôles, aucun avertissement détecté. EXPÉRIMENTAL en jeu. Aucun ZIP ni installation.** Le journal V1.142 mesure un coût CPU important dans stoneskin-observe ; classification des classes de statut désormais mémorisée avec identités vérifiées, sans changer rendu/cadence/capacité. Gain en jeu non validé. [Preuves, tests et sujets ouverts](V1_143_STONESKIN_STATUS_CACHE_REVIEW.md).

Cœur responsable du bouclier à identifier ; blocage de pose en attente du relevé autorisé après « prêt ». Aucun remplacement visuel ou correctif de pose annoncé. V1.142 reste l'installation et le téléchargement courant ; INI/raccourcis, anciens ZIP et branches protégées conservés.

---

## Installation locale V1.142 — 1er novembre 2026

**INSTALLÉE à la demande explicite de l'utilisateur, jeu fermé ; empreintes ASI/proxy conformes au ZIP contrôlé.** Sauvegarde V1.141 et INI dans le dossier local before-V1.142-20261101-231817-8451d5. INI personnel/raccourcis, README local, EXE original, Engine.ini et inventaire PAK conservés. Aucun lancement du jeu ni validation du menu déduit de la copie. [Preuve d'installation](evidence/V1_142_INSTALL_CHECK.json).

---

## V1.142 — aim assist accessible et ZIP à deux fichiers

**CONSTRUITE / CONTRÔLÉE : [70/70 contrôles Windows, zéro avertissement/erreur MSVC](https://github.com/DeadneM/Darksiders-Genesis-Enhanced-PC-Mod/actions/runs/41336835208). À VALIDER EN JEU.** [ZIP cumulatif à deux binaires vérifié](https://raw.githubusercontent.com/DeadneM/Darksiders-Genesis-Enhanced-PC-Mod/78229baae6258fa8bb51750a2f4134d6604cfb63/downloads/DarksidersGenesis_V1.142_AIM_ASSIST_MENU_BINARY_PACKAGE_TEST.zip) — [Reçu et transition](V1_142_DELIVERY_RECEIPT.md). Base V1.141 acceptée : aim assist présenté comme les autres options, avec case visible et réglages Global/Per ammunition. INI et README retirés des nouveaux ZIP ; documentation et référence des défauts conservées sur GitHub. Updater embarqué compatible nouveau format et archives historiques, copie/restauration uniquement de l'ASI et du proxy. [Périmètre et limites](V1_142_AIM_ASSIST_MENU_BINARY_PACKAGE_TEST.md).

Transition manuelle unique depuis V1.141 explicitement acceptée par l'utilisateur, sans nouvel updater autonome. INI personnel conservé ; s'il est absent, création par l'ASI au prochain lancement. Valeurs approuvées, 228 clés, 55 Hotkeys, anciennes archives et branches protégées inchangées. Updater debug/Defender vérifiés ; aucun lancement, installation ou promotion main par l'agent.

---

## V1.141 — défauts approuvés et lisibilité du menu

**CONSTRUITE / CONTRÔLÉE : [70/70 contrôles Windows, zéro avertissement/erreur MSVC](https://github.com/DeadneM/Darksiders-Genesis-Enhanced-PC-Mod/actions/runs/41332088332). Défauts APPROUVÉS ; présentation EXPÉRIMENTALE, à valider en jeu.** [ZIP cumulatif vérifié](https://raw.githubusercontent.com/DeadneM/Darksiders-Genesis-Enhanced-PC-Mod/89a973bd2c0dcf09ef0148c893d5fba4bd04c3cb/downloads/DarksidersGenesis_V1.141_APPROVED_DEFAULTS_MENU_REFRESH_TEST.zip) — [Reçu et essais](V1_141_DELIVERY_RECEIPT.md). Base V1.140. Les 72 choix confirmés sont intégrés : 48 valeurs changent, 180 restent identiques. INI généré/livré, reset, runtime et boutons Default cohérents. Menu plus contrasté, groupes et états plus visibles, style entièrement restauré à la fermeture. [Périmètre et limites](V1_141_APPROVED_DEFAULTS_MENU_REFRESH_TEST.md).

Updater debug et Defender contrôlés ; aucune installation, lancement ou promotion main par l'agent. INI personnel conservé : ses valeurs explicites restent prioritaires. Les nouveaux défauts s'appliquent à un nouveau profil ou à une remise à zéro volontaire après sauvegarde. Fonctions natives, 55 identifiants Hotkeys, anciens ZIP et branches protégées conservés.

---

## V1.140 — coût Strife et Stoneskin Abyssal

**CONSTRUITE / CONTRÔLÉE : [70/70 contrôles Windows, zéro avertissement/erreur MSVC](https://github.com/DeadneM/Darksiders-Genesis-Enhanced-PC-Mod/actions/runs/41323327523). EXPÉRIMENTALE, À VALIDER EN JEU.** [ZIP cumulatif vérifié](https://raw.githubusercontent.com/DeadneM/Darksiders-Genesis-Enhanced-PC-Mod/35428f8142a685bf8833d4268be14c99a4187e02/downloads/DarksidersGenesis_V1.140_STRIFE_COST_ABYSSAL_STONESKIN_TEST.zip) — [Reçu et essais](V1_140_DELIVERY_RECEIPT.md). Base source V1.139 ; cause Abyssale confirmée par capture en lecture seule et noms de slots exacts pris en charge. Allègements du contrôle trait/arc et du cache de champs, mesures de coût échantillonnées. Aucun gain de FPS ni rendu corrigé déclaré validé ; visée/animations et INI/55 Hotkeys conservés. [Périmètre et limites](V1_140_STRIFE_COST_ABYSSAL_STONESKIN_TEST.md).

Updater debug et Defender vérifiés. Aucune installation/lancement automatique : V1.139 et INI personnel inchangés. Main/archive, anciennes archives et PAK conservés. Prochain essai : fluidité à pied et revêtement Stoneskin après sélection Abyssale ; la revue des défauts reste mise de côté.

---

## V1.139 — réglage natif par munition

**CONSTRUITE / CONTRÔLÉE : [70/70 contrôles Windows, zéro avertissement/erreur MSVC](https://github.com/DeadneM/Darksiders-Genesis-Enhanced-PC-Mod/actions/runs/41302161292). EXPÉRIMENTALE, À VALIDER EN JEU.** [ZIP vérifié](https://raw.githubusercontent.com/DeadneM/Darksiders-Genesis-Enhanced-PC-Mod/a21569fa47ef6c4072c7af5290366fa0de3c5abf/downloads/DarksidersGenesis_V1.139_NATIVE_AMMO_ACQUISITION_TEST.zip) — [Reçu et essais](V1_139_DELIVERY_RECEIPT.md). Updater debug et Defender vérifiés ; non installée par l'agent. Base cumulative V1.138 ; aucun changement du ciblage à OFF/100 %. Correction de la couverture des requêtes communes : identification de la munition par les actions natives, sans touches imposées, nouvel appel moteur ou hook. Portée/chaînes Statique et acquis conservés. [Périmètre, limites et essais](V1_139_NATIVE_AMMO_ACQUISITION_TEST.md).

L'essai sans ASI donne « identique je pense » selon l'utilisateur ; une régression native imputable au TPS n'est pas établie. V1.138 a été rétablie, empreintes et INI préservés. Stoneskin reste intermittent, V1.138 en cours de test ; aucune validation déduite. Compilation exclusivement GitHub ; aucune installation V1.139 prévue automatiquement.

---

## 1er novembre 2026 — Statique : test natif en cours

**V1.138 RÉTABLIE après l'essai sans ASI, jeu fermé et empreintes/INI vérifiés.** Retour utilisateur sans mod : « identique je pense », comparaison probable à confirmer. Le ciblage natif est conservé ; la couverture optionnelle par munition reste à réparer. Aucun nouveau build/C++ ; Statique reste ouverte. La capture enregistre les déviations sans verrouillage forcé, et le défaut persiste avec Vanilla Aim / 3D ON/OFF. [Résultats, limites et restauration](STATIC_LOCK_AND_BASELINE_2026_11_01.md). Retour utilisateur : Stoneskin sans défaut en V1.136 lors d'un essai, mais intermittent ; V1.138 en cours, non validée.

---

## V1.138 — revêtement Stoneskin après chargement

**CONSTRUITE / CONTRÔLÉE : [70/70 contrôles Windows, zéro avertissement/erreur MSVC](https://github.com/DeadneM/Darksiders-Genesis-Enhanced-PC-Mod/actions/runs/41297934297). EXPÉRIMENTALE, À VALIDER EN JEU.** [ZIP cumulatif vérifié](https://raw.githubusercontent.com/DeadneM/Darksiders-Genesis-Enhanced-PC-Mod/9f9d97875443f29d806c059cec158a1e47e953cd/downloads/DarksidersGenesis_V1.138_STONESKIN_ASSET_RECOVERY_TEST.zip) — [Reçu et tests](V1_138_DELIVERY_RECEIPT.md). Updater debug et Defender vérifiés ; aucune installation par l'agent. Même correction candidate que V1.137 : retrouver les ressources tardives et vérifier le vrai matériau minéral requis, avec recherche limitée au joueur concerné. Deux avertissements de nommage V1.137 corrigés par renommage du paramètre de temps. Son archive et ses 70/70 contrôles sont conservés. [Périmètre, limites et tests](V1_138_STONESKIN_ASSET_RECOVERY_TEST.md).

Peau de pierre/feu absente chez Dagan selon l'utilisateur, à retester ; aucune réparation visuelle validée en jeu. Statique observée dans les deux vues avec ASI, enquête native encore ouverte. INI/55 Hotkeys et autres acquis préservés, aucune installation ; main/archive inchangées.

---

## V1.137 — Stoneskin après chargement, visée encore ouverte

**PRÉPARÉE / EXPÉRIMENTALE ; contrôles GitHub en attente.** Correction du scan de ressources manquant des objets réutilisés et des vrais matériaux requis par Stoneskin sur Strife. Boss Dagan à retester, cause exacte encore non capturée. Aucun geste/statistique modifié. [Périmètre, limites et essai](V1_137_STONESKIN_ASSET_RECOVERY_TEST.md).

Le comparatif complet confirme l'accrochage Statique dans les deux vues, ajustement OFF. Le journal complet compte 1 124 points observés : le retrait global de l'observateur dans le précédent nettoyage est annulé ; seul le test fictif du pistolet normal est retiré ; les portées des autres interfaces ne sont pas supprimées sans preuve. Les chemins utilisés des capacités/Lava restent. Option OFF : sélecteur original direct ; aucun filtre de portée/chaînes. Aucune correction Statique annoncée. [Relevé et rectification](evidence/NATIVE_COMPARISON_2026_11_01.json).

Compilation GitHub uniquement, INI/55 Hotkeys et autres acquis conservés ; aucune installation ni lecture d'un nouveau jeu lancée. main/archive et anciennes archives protégées. Les états suivants sont historiques.

---

## V1.136 — rejet confirmé, priorité à l'intégration native

**REJETÉE POUR LA VISÉE ; DIAGNOSTIC OBSERVÉ, NON CORRIGÉ.** Les essais groupés sont faits. Le journal confirme 200 % appliqué au sélecteur pour Standard/Statique ; cela ne valide pas son effet final. À 100 %, les 35 échantillons de faisceau Statique suivent tous l'ennemi sélectionné, tandis que la correction des pistolets peut remplacer leur résultat natif. L'interface réelle du pistolet ne passe pas par le résolveur supposé par V1.136 : cette substitution n'était pas fondée. [Preuves, limites et ordre de réparation](V1_136_CORRELATED_NATIVE_PATH.md).

Décision utilisateur : rétablir d'abord la cohérence de la chaîne native, puis l'ajustement optionnel. Aucun nouveau build/hook/rollback/installation, ni fichier de jeu/INI modifié ; lecture externe autorisée après signal prêt. Autres acquis protégés ; cause historique initiale encore ouverte. Les reçus ci-dessous sont historiques.


**Préparation source suivante :** retrait du hook de point V1.136 et des portées/tests qui simulaient son usage ; sélecteur et calculs de tir libre/Charge/Lava conservés. Compilation et 70/70 contrôles Windows GitHub réussis, zéro avertissement MSVC ; package/publication omis (`[check only]`). Aucun ZIP ni changement d’installation ; correction visible encore ouverte. L’utilisateur confirme le défaut seulement en TPS ; comparaison mémoire des deux vues en attente du jeu ouvert. [Périmètre et comparaison native/TPS encore nécessaire](NATIVE_AIM_CLEANUP_2026_10_31.md).
---

## V1.136 — chaîne native de ciblage TPS

**CONSTRUITE / CONTRÔLÉE ; EXPÉRIMENTALE, À VALIDER EN JEU.** [70/70 suites Windows x64](https://github.com/DeadneM/Darksiders-Genesis-Enhanced-PC-Mod/actions/runs/41230908006), zéro avertissement/erreur MSVC. [ZIP cumulatif vérifié](https://raw.githubusercontent.com/DeadneM/Darksiders-Genesis-Enhanced-PC-Mod/0f990303aa719ef42d341c85cc1fd0c5c28acb26/downloads/DarksidersGenesis_V1.136_NATIVE_TPS_TARGET_PIPELINE_TEST.zip) - [Reçu](V1_136_DELIVERY_RECEIPT.md). Remplace le recentrage/cache V1.134–135 : recherche native sous le réticule restaurée dans la déprojection TPS, direction d'origine du sélecteur conservée, point assisté uniquement lorsqu'il est consommé par l'appel natif courant. Aucun filtre de contact Statique ni diminution de portée ; réglage natif global/par munition conservé. Autres fonctions validées,228clés/55Hotkeys inchangés. [Objectif, risques, nettoyage et essai](V1_136_NATIVE_TPS_TARGET_PIPELINE_TEST.md). Installation ensuite demandée et vérifiée ci-dessous, INI personnel conservé, aucun lancement ni build local ; main/archive et anciens ZIP conservés.

**Installation locale demandée le 31 octobre 2026 : V1.136 installée et relue**, sauvegarde V1.135 `before-V1.136-20261031-195714-d9cfabb3` ; ASI/DXGI/README vérifiés, INI/raccourcis identiques octet pour octet, EXE original et inventaire PAK conservés. Jeu non lancé ; comportement encore à valider en jeu. [Preuve](evidence/V1_136_INSTALL_CHECK.json).

---

## Enquête Statique avant le premier signalement — 31 octobre 2026

**AUDIT HISTORIQUE CONTRÔLÉ ; cause initiale non isolée en jeu.** Premier retour situé sur V1.126. Comparaison de dix versions : trois fichiers de visée identiques V1.79–128, cinq fonctions principales identiques V1.79–126 ; aucun renforcement récent du sélecteur trouvé. Piste antérieure concrète : depuis V1.53, le correctif TPS ne couvre que la branche libre du faisceau, contournée par sa cible native affectée. La collision des destructibles constitue une seconde piste distincte. [Chronologie, preuves et limites](STATIC_PRE_REPORT_HISTORY_2026_10_31.md). Aucun code/INI/fichier de jeu changé, aucun build ; V1.129 et suivantes exclues comme origine initiale.

---

## Audit après essai V1.135 — guidage Statique par défaut

**AUDIT CONTRÔLÉ ; correction non construite.** Le réglage semble agir selon l'utilisateur, mais le guidage par défaut reste contesté. Deux passes confirment que OFF/100 conserve les angles natifs tout en remplaçant encore direction de recherche et point final : ce n'est pas une référence native complète.311utilisations du point ajoutées au journal, toutes munitions/réglages confondus ; cause unique non prouvée. V1.135 installée vérifiée par hash. [Constats, limites et suite](STATIC_DEFAULT_GUIDANCE_AUDIT_2026_10_30.md). Aucun code/INI/fichier du jeu modifié, aucun build ; historique ci-dessous conservé.

---

## V1.135 - retour a l'acquisition native

**CONSTRUITE / CONTROLEE : [69/69 suites Windows x64](https://github.com/DeadneM/Darksiders-Genesis-Enhanced-PC-Mod/actions/runs/41117665955), zero avertissement/erreur MSVC. [ZIP cumulatif verifie](https://raw.githubusercontent.com/DeadneM/Darksiders-Genesis-Enhanced-PC-Mod/f4a32cf5a72015c99cecb146ff960526df2ea834/downloads/DarksidersGenesis_V1.135_NATIVE_ACQUISITION_TEST.zip) - [Recu](V1_135_DELIVERY_RECEIPT.md). Updater debug et Defender controles. Nouveau comportement EXPERIMENTAL, NON VALIDE EN JEU ; aucune installation par l'agent.**

**CONSTRUITE / CONTROLEE ; NON VALIDEE EN JEU.** Remplace le filtre de cible Statique et l'aide ajoutee par le selecteur natif et son point socket/bornes. Option0..200%,100%=reference native, OFF par defaut ; Global ou sept munitions. Deux hooks obsoletes retires, un hook natif garde ; portee/poids/degats/chaines non ajustes. Profil actif et proprietaires confirmes par1785echantillons en lecture seule, sans erreur.

Portee du nouvel ajustement : Strife a pied P1/P2 ; monture/ultime gardent le selecteur natif.218autres valeurs /55Hotkeys et fonctions validees conserves. Schema d'aide neuf,228cles. [Perimetre, nettoyage, limites et tests](V1_135_NATIVE_ACQUISITION_TEST.md). GitHub seulement, V1.133 reste installee ; aucun INI ou fichier de jeu remplace. main/archive et anciennes archives preserves.

---

## V1.134 - retour a l'acquisition native

**PREPAREE / CONTROLES GITHUB EN ATTENTE ; NON VALIDEE EN JEU.** Remplace le filtre de cible Statique et l'aide ajoutee par le selecteur natif et son point socket/bornes. Option0..200%,100%=reference native, OFF par defaut ; Global ou sept munitions. Deux hooks obsoletes retires, un hook natif garde ; portee/poids/degats/chaines non ajustes. Profil actif et proprietaires confirmes par1785echantillons en lecture seule, sans erreur.

Portee du nouvel ajustement : Strife a pied P1/P2 ; monture/ultime gardent le selecteur natif.218autres valeurs /55Hotkeys et fonctions validees conserves. Schema d'aide neuf,228cles. [Perimetre, nettoyage, limites et tests](V1_134_NATIVE_ACQUISITION_TEST.md). GitHub seulement, V1.133 reste installee ; aucun INI ou fichier de jeu remplace. main/archive et anciennes archives preserves.

---

## Audit Statique - 30 octobre 2026

**REGRESSION SIGNALEE V1.133 ; AUDIT CONTROLE, REPARATION NON CONSTRUITE.** Le journal compte5166applications d'aide, mais2637/2637cibles principales Statique retirees. Le filtre V1.130 modifie le chemin natif de longueur et le cycle des chaines ; sa preservation n'est plus consideree comme correcte. Les curseurs V1.131..133 ajoutent une correction, ils ne reglent pas le natif. Objectif revise : restaurer selection/cycle natifs puis ajustement optionnel,100%=natif, sans changer portee/degats/rebonds. [Audit et limites](STATIC_NATIVE_BEHAVIOR_AUDIT_2026_10_30.md). Autres acquis conserves ; V1.133 reste installee, aucune nouvelle compilation/installation/capture. Verification du contrat natif de parametres avant implementation.

---

## V1.133 - visibilite et profondeur de l'aide TPS

**CONSTRUITE / CONTROLEE : [68/68 suites Windows x64](https://github.com/DeadneM/Darksiders-Genesis-Enhanced-PC-Mod/actions/runs/40959653744), zero avertissement/erreur MSVC. [ZIP cumulatif verifie](https://raw.githubusercontent.com/DeadneM/Darksiders-Genesis-Enhanced-PC-Mod/7f3b9ec2cc71ef997543cfe5d2751a867190db6f/downloads/DarksidersGenesis_V1.133_AIM_ASSIST_TARGET_DEPTH_TEST.zip) - [Recu](V1_133_DELIVERY_RECEIPT.md). Updater debug et Defender controles ; correction EXPERIMENTALE, NON VALIDEE EN JEU. V1.133 installee sur demande ; V1.130 reste la base acceptee.**

**CONSTRUITE / CONTROLEE ; NON VALIDEE EN JEU.** Retour V1.131 : valeur augmentee puis remise a zero, aucune application journalisee. Le garde exigeant un contact bloquant avec l'ennemi est incompatible avec des profils natifs Projectile Overlap/Ignore. Verification remplacee par absence d'obstacle avant la cible ; journal des valeurs utilisees et raisons de refus. Cela reste une correction a tester, pas la preuve de l'unique cause en jeu.

Le point assiste garde aussi la profondeur finie du candidat : convergence depuis le canon et solveur natif Lava ne visent pas le mur/ciel derriere un ennemi non bloquant. Un obstacle plus proche sur le rayon partiel garde la priorite.

Base acceptee V1.130 ; mode Global / sept munitions V1.131, valeurs par defaut et INI personnel conserves. Cone, priorite aux collisions proches, contact Statique, cameras/input, pose UI et pouvoirs inchanges. [Perimetre et essai](V1_133_AIM_ASSIST_TARGET_DEPTH_TEST.md), [deux passes](evidence/V1_133_STATIC_REVIEW.json). Compilation GitHub ; V1.133 installee sur demande, INI conserve, jeu non lance ; main/archive/anciens ZIP preserves.

Installation demandee le 30 octobre 2026 : V1.133 installee et relue, sauvegarde V1.131 `before-V1.133-20261030-194838-8270be80` ; INI/raccourcis byte-identiques, EXE original et PAK preserves, jeu non lance. [Preuve](evidence/V1_133_INSTALL_CHECK.json).

---

## V1.132 - visibilite de l'aide TPS

**PREPAREE / CONTROLES GITHUB EN ATTENTE ; NON VALIDEE EN JEU.** Retour V1.131 : valeur augmentee puis remise a zero, aucune application journalisee. Le garde exigeant un contact bloquant avec l'ennemi est incompatible avec des profils natifs Projectile Overlap/Ignore. Verification remplacee par absence d'obstacle avant la cible ; journal des valeurs utilisees et raisons de refus. Cela reste une correction a tester, pas la preuve de l'unique cause en jeu.

Base acceptee V1.130 ; mode Global / sept munitions V1.131, valeurs par defaut et INI personnel conserves. Cone, priorite aux collisions proches, contact Statique, cameras/input, pose UI et pouvoirs inchanges. [Perimetre et essai](V1_132_AIM_ASSIST_VISIBILITY_TEST.md), [deux passes](evidence/V1_132_STATIC_REVIEW.json). GitHub seulement ; aucune installation V1.132 ni jeu lance, main/archive/anciens ZIP preserves.

---

## V1.131 - potar TPS a valider

**CONSTRUITE / CONTROLEE : [68/68 suites Windows x64](https://github.com/DeadneM/Darksiders-Genesis-Enhanced-PC-Mod/actions/runs/40947674176), zero avertissement/erreur MSVC. [ZIP cumulatif public verifie](https://raw.githubusercontent.com/DeadneM/Darksiders-Genesis-Enhanced-PC-Mod/73c494fb4acdd7d33125427dd2b084b921a434bc/downloads/DarksidersGenesis_V1.131_TPS_AIM_ASSIST_TEST.zip) - [Recu](V1_131_DELIVERY_RECEIPT.md). Updater debug et Defender controles. Nouvelle aide EXPERIMENTALE, NON VALIDEE EN JEU ; V1.131 ensuite installee sur demande, INI conserve, jeu non lance. main reste V1.124.**

**CONSTRUITE / CONTROLEE ; NOUVELLE AIDE NON VALIDEE EN JEU.** V1.130 explicitement validee par l'utilisateur devient la base. Ajout demande : aide TPS0..100%, Global ou Per ammunition (sept valeurs), saisie manuelle/Default ;0 par defaut conserve V1.130. Meme calcul de cible3D pour les consommateurs, cible native visible dans un cone borne ; aucune rotation d'acteur ou nouveau hook.

Neuf nouvelles cles /227 au total ;218 anciennes valeurs et 55ID Hotkeys conserves. Modeles/pose UI/Statique V1.130, cameras/input et autres acquis preserves. [Perimetre, limites et essai](V1_131_TPS_AIM_ASSIST_TEST.md), [validation V1.130](evidence/V1_130_USER_VALIDATION.json). Construction GitHub seulement ; V1.131 installee sur demande, INI conserve, jeu non lance. main reste V1.124, archive et anciens ZIP intacts. Les sections suivantes sont historiques.

Installation V1.131 demandee et verifiee : sauvegarde V1.130 `before-V1.131-20261029-212759-8dd7d05e`, ASI/DXGI/README relus, INI personnel byte-identique, PAK/EXE preserves. [Preuve](evidence/V1_131_INSTALL_CHECK.json).

---

## V1.130 - Statique et main vide restent a valider

**CONSTRUITE / CONTROLEE : [67/67 suites Windows x64](https://github.com/DeadneM/Darksiders-Genesis-Enhanced-PC-Mod/actions/runs/40807486983), zero avertissement/erreur MSVC. [ZIP cumulatif public verifie](https://raw.githubusercontent.com/DeadneM/Darksiders-Genesis-Enhanced-PC-Mod/0aac20c4f76f6d10ce11f2ac5fbf718beaf2360e/downloads/DarksidersGenesis_V1.130_STATIC_CONTACT_UNARMED_PAUSE_TEST.zip) - [Recu](V1_130_DELIVERY_RECEIPT.md). Updater debug et Defender controles. Statique/pose UI EXPERIMENTAUX, NON VALIDES EN JEU. Masquage modele V1.129 confirme conserve ; installation locale ensuite demandee et verifiee, INI conserve, jeu non lance. main reste V1.124.**

**CONSTRUITE / CONTROLEE ; EXPERIMENTALE, NON VALIDEE EN JEU.** Retour V1.129 : Statique et pose de main vide toujours incorrects ; utilisateur confirme que le modele masque reste cache. Masquage/modeles V1.129 conserves. Filtre initial remplace par le controle de contact pendant les reassignations natives du faisceau principal ; conservation de la derniere pose desarmee valide pendant UI/focus uniquement.

Base cumulative V1.129 ;218 valeurs INI /55 Hotkey ID et autres acquis preserves. [Causes, preuves, limites et tests](V1_130_STATIC_CONTACT_UNARMED_PAUSE_TEST.md). Construction GitHub seulement, installation locale demandee et verifiee, jeu non lance ; main reste V1.124, archive et anciens ZIP preserves. Coop plus tard. Les sections suivantes sont historiques.

V1.130 installee sur demande explicite, sauvegarde V1.129 `before-V1.130-20261029-034821-7254d2ef` verifiee ; ASI/DXGI/README relus, INI personnel identique octet pour octet, PAK/EXE preserves. [Preuve d'installation](evidence/V1_130_INSTALL_CHECK.json).

---

## V1.129 - deux corrections ciblees a valider

**CONSTRUITE / CONTROLEE : [67/67 suites Windows x64](https://github.com/DeadneM/Darksiders-Genesis-Enhanced-PC-Mod/actions/runs/40801514118), zero avertissement/erreur MSVC. [ZIP cumulatif public verifie](https://raw.githubusercontent.com/DeadneM/Darksiders-Genesis-Enhanced-PC-Mod/029b17124e24f766db66b5a171d5aed68cb6536f/downloads/DarksidersGenesis_V1.129_STATIC_TARGET_PISTOL_LIFECYCLE_TEST.zip) - [Recu](V1_129_DELIVERY_RECEIPT.md). Updater debug et Defender controles. Correctifs EXPERIMENTAUX, NON VALIDES EN JEU ; V1.128 observee installee, aucune installation V1.129. main reste V1.124.**

**CONSTRUITE / CONTROLEE ; EXPERIMENTALE, NON VALIDEE EN JEU.** Base V1.128 observee installee. Statique : retirer uniquement la cible assistee initiale du faisceau principal TPS Camera Forward ; conserver rebonds et autres chemins. Pistolets : resolution du composant live dans les setters natifs de modele/visibilite, apparence independante du focus/menu et du TTL des poses. Ancienne politique cachee/gatee remplacee ; animation de bras conservee.

218 valeurs INI / 55 ID Hotkeys inchanges ; autres modules preserves. Trois suites etendues et deux passes d'audit confrontees. [Preuves, limites et essai groupe](V1_129_STATIC_TARGET_PISTOL_LIFECYCLE_TEST.md). GitHub seulement, aucun lancement ni installation ; main reste V1.124, archive et anciens ZIP preserves. Coffre/dash restent non valides ; coop plus tard. Les sections suivantes sont historiques.

---

## V1.128 - ergonomie du menu

**CONSTRUITE / CONTROLEE : [67/67 suites Windows x64](https://github.com/DeadneM/Darksiders-Genesis-Enhanced-PC-Mod/actions/runs/40764748962), zero avertissement/erreur MSVC. [ZIP cumulatif public verifie](https://raw.githubusercontent.com/DeadneM/Darksiders-Genesis-Enhanced-PC-Mod/6c3abcc6373088e21ba10404406946ba81a46790/downloads/DarksidersGenesis_V1.128_MENU_READABILITY_TEST.zip) - [Recu](V1_128_DELIVERY_RECEIPT.md). Updater debug et Defender controles. Presentation du menu uniquement ; rendu complet a valider en jeu. V1.127 reste installee, INI personnel conserve ; main reste V1.124.**

**CONSTRUITE / CONTROLEE ; MENU COMPLET NON VALIDE EN JEU.** Base V1.127 installee et conservee. Aide courte avec details au survol (?), marges et champs adaptes a la police, listes et valeurs homogenes, groupes Appearance fermes initialement, libelle/contact sol avances clarifies. Parametres, controles et modules de jeu inchanges ;218valeurs INI/55ID Hotkeys conserves. [Perimetre, deux passes et essai](V1_128_MENU_READABILITY_TEST.md).

Compilation uniquement GitHub ; aucun jeu lance ou remplacement V1.128 local. main reste V1.124 validee ; anciens ZIP/archive preserves. Bug de selection du tir souris TPS sur destructible reste ouvert, coffre/dash non declares valides. Les sections suivantes sont historiques.

Releve ulterieur V1.127 : au seul arret de dash observe, MOVE etait deja ouvert (0demande) ;2coffres ont emis2demandes. Aucun gain de controle mesure ; pas de changement Recovery dans V1.128. [Preuve et limites](evidence/V1_127_RECOVERY_OBSERVATIONS.json).

---

## V1.127 - reception lourde acceptee, coffre/dash a mesurer

**CONSTRUITE / CONTROLEE : [66/66 suites Windows x64](https://github.com/DeadneM/Darksiders-Genesis-Enhanced-PC-Mod/actions/runs/40686258358), zero avertissement/erreur MSVC. [ZIP cumulatif public verifie](https://raw.githubusercontent.com/DeadneM/Darksiders-Genesis-Enhanced-PC-Mod/cfc71c93c41ce6c985487e1fa692afe18155bbe4/downloads/DarksidersGenesis_V1.127_RECOVERY_EXPERIMENTS_TEST.zip) - [Recu](V1_127_DELIVERY_RECEIPT.md). Updater debug et Defender controles. Timing reception lourde V1.126 accepte puis fusionne ; conditionnement V1.127 non valide en jeu. Gain coffre/dash et tir TPS souris restent ouverts. main reste en V1.124 ; installation locale ensuite demandee et verifiee, INI conserve ; jeu non lance.**

**CONSTRUITE / CONTROLEE ; NOUVEAU CONDITIONNEMENT NON VALIDE EN JEU.** Base V1.126 : timing personnalise reception lourde accepte par l'utilisateur, fusionne dans la case existante avec ses valeurs. Coffre :6demandes dans le journal ; dash :0. Aucun gain de controle prouve par ces traces. Ajout d'un bilan borne sans changer leurs gardes/mouvement. Visee souris TPS : investigation trace Projectile/objets Overlap et branche du faisceau ciblee ; aucun patch de visee, manette non testee. [Perimetre, limites et essai](V1_127_UNIFIED_LANDING_RECOVERY_TEST.md).

218valeurs INI conservees, cle doublee retraitee a la sauvegarde ;55ID Hotkeys inchanges. Leviathan/apparences/transfer capacites/cameras/controles preserves. main reste en V1.124 ; debug seulement. Installation locale demandee puis verifiee ; pas de relance ni compilation locale. Les sections suivantes sont historiques.

---

## V1.126 - essais Recovery et impact Tremor

**CONSTRUITE / CONTROLEE : [66/66 suites Windows x64](https://github.com/DeadneM/Darksiders-Genesis-Enhanced-PC-Mod/actions/runs/40672465858), zero avertissement/erreur MSVC. [ZIP cumulatif public verifie](https://raw.githubusercontent.com/DeadneM/Darksiders-Genesis-Enhanced-PC-Mod/8ea941ff3993d970fb89577b4c165ad94a739eeb/downloads/DarksidersGenesis_V1.126_RECOVERY_EXPERIMENTS_TEST.zip) - [Recu](V1_126_DELIVERY_RECEIPT.md). Updater debug et Defender controles. Recovery/Tremor EXPERIMENTAUX, NON VALIDES EN JEU, nouvelles cases OFF. Leviathan et apparences precedentes conserves. main reste en V1.124 validee ; aucune installation locale.**

**CONSTRUITE / CONTROLEE ; EXPERIMENTALE, NON VALIDEE EN JEU.** Base V1.125 controlee, V1.124 validee reste sur main. A la demande utilisateur, apparences actuelles conservees et Leviathan confirme independant/inchange.

Player movement -> Recovery experiments : temps de reception lourde optionnels et deux essais MOVE natifs apres arret complet observe du montage coffre/dash. Cases OFF par defaut, pas de Finish/Stop, touche imposee, timer/vitesse/animation ecrit ou nouveau hook. Les chemins valides sont conserves quand les essais sont OFF. Ajouter seulement Tremor surface impact (Native/or/metal/pierre/eau/Hidden), via quatre ParticleSystem natifs verifies et la fabrique existante ; pas de refonte des anciens groupes.

Sept cles nouvelles,219valeurs au total ;212anciennes et 55ID Hotkeys conserves. Compilation uniquement GitHub, aucune installation/relance locale. [Perimetre, limites et essais](V1_126_RECOVERY_EXPERIMENTS_TEST.md). Les etats suivants sont historiques.

---

## V1.125 - consolidation et carte des temps Recovery

**CONSTRUITE / CONTROLEE : [65/65 suites Windows x64](https://github.com/DeadneM/Darksiders-Genesis-Enhanced-PC-Mod/actions/runs/40665878336), zero avertissement/erreur MSVC. [ZIP cumulatif public verifie](https://raw.githubusercontent.com/DeadneM/Darksiders-Genesis-Enhanced-PC-Mod/2dd91999a23acbed02dd5c2b4b2a7aedd6f0a6ac/downloads/DarksidersGenesis_V1.125_CONSOLIDATION_RECOVERY_MAP_TEST.zip) - [Recu](V1_125_DELIVERY_RECEIPT.md). Updater debug et Defender controles. Nettoyage NON VALIDE EN JEU ; pas de correctif Recovery general ni de correction des apparences revendiques. main reste en V1.124 validee. Aucune installation locale.**

**CONSTRUITE / CONTROLEE ; NETTOYAGE NON VALIDE EN JEU.** Base V1.124 validee, maintenant promue sans recompilation sur main a la demande utilisateur. La suite reste sur debug. [Promotion](V1_124_MAIN_PROMOTION.md).

Deux passes d'audit confrontees : copie de telemetrie cheval sans lecteur retiree, adaptateur Clone reduit a son seul receveur War (tableaux a une entree et branches inaccessibles retires). Pas de changement intentionnel des capacites ; Geyser/Stoneskin/Caltrops et autres acquis conserves,212valeurs INI/55ID Hotkeys inchanges. [Audit et limites](V1_125_DOUBLE_AUDIT.md).

Recovery :27assets natifs relus, distinction entre montage/fondu/interruption/fin de capacite. Les fenetres MOVE des receptions lourdes sont0,833373s Strife/0,813425s War ;0,668465/0,402459 concernent d'autres actions. **Code HeavyLanding valide inchange ; aucun correctif Recovery general annonce.** [Carte complete](V1_125_RECOVERY_TIMING_MAP.md).

Retour utilisateur : apparences partiellement sans effet/peu interessantes (11groupes visibilite seulement), Rampage accepte, coop plus tard, FX P2 semblaient bons et HUD general plus reproduit. Aucun nouveau hook ou essai natif, installation/lancement local. Les statuts suivants restent historiques.

---

**28 octobre 2026 : V1.124 / correctif du petit saut final Caltrops War VALIDES par l'utilisateur dans son essai. Sujet clos ; Geyser/Stoneskin et acquis conserves.** [Retour et limites](V1_124_USER_VALIDATION.md) - [file restante actuelle](ACTIVE_QUEUE.md). Apparences/degats de charge a confirmer, coop/FX P2 differes, HUD en surveillance ; reception lourde deja validee. Consolidation du code recommandee, pas encore executee. Les etats ci-dessous sont historiques. Aucun nouveau build ni changement runtime.

V1.124 delivered:65/65 GitHub suites, no MSVC warning/error, ZIP/updater/Defender controlled. Explicitly authorized one-shot War Caltrops ground-state API trial EXPERIMENTAL. V1.123 validated features preserved; no local install/launch. [Receipt](V1_124_DELIVERY_RECEIPT.md).

## V1.124 authorized one-shot Caltrops ground-state trial

- Explicit new user authorization received2026-10-28 for the exact bounded SetMovementMode(1,0) call; earlier deferral is superseded for this trial only.
- Preserve validated V1.123 Stoneskin/Geyser and Caltrops stomp/spawn/audio. Candidate: one early engine walking request, after a proven ground-start foreign War cast; no held mode, new hook, pose sampler or VM edit.
- Verify GitHub65 suites, no MSVC warnings, four-root NoCompression ZIP/updater/Defender,188 prior archives/protected refs. No local compilation, installation or launch.
- Runtime hop correction EXPERIMENTAL: test idle/moving native/TPS, movement/jump/ledge/cancel; Strife native Caltrops regression; coop last.

## Decision utilisateur : conserver V1.123 pour le moment

L'utilisateur choisit explicitement « Conserver V1.123 pour l'instant ». L'essai SetMovementMode est mis de cote : aucun patch applique, aucun appel moteur, aucune nouvelle build ou installation. Ne pas relancer cet essai ni redemander son autorisation sans reprise explicite du sujet par l'utilisateur. V1.123 reste la version installee ; Stoneskin/Geyser et le geste Caltrops acceptes sont conserves. Seul le petit saut final Caltrops reste OPEN.

---

## Caltrops native-state observation - approval boundary

- Two casts captured read-only: root does not rise; in-air pose flags true during native flying, then falling~47ms and walking. Full stomp and existing validated visuals unchanged.
- Prepared scoped public SetMovementMode(1,0) one-shot candidate for initial grounded War Caltrops. Automatic approval refused source patch for missing explicit authorization of this distinct movement trial. Patch NOT applied; no build or game mutation. Await specific human approval; do not bypass.
- [Measured evidence](evidence/V1_124_CALTROPS_MOTION_OBSERVATION.json), [scope/risk](V1_124_CALTROPS_GROUND_STATE_REVIEW.md). Coop last.

## V1.123 user validation after installation

- User VALIDATED Strife Stoneskin including launch/expiry visuals, and native War Stoneskin in tested scenarios. Freeze these paths and Geyser.
- War Caltrops stomp/burst accepted; terminal small hop still OPEN and visible on attached video. Source flight5 -> falling3 candidate; no latest live motion timing yet.
- Read-only local War position/mode/pelvis capture prepared; waiting for user readiness. No movement/VM guard, new ASI or diagnostic-only ZIP. Coop last.
- [Video/log review](V1_123_USER_VALIDATION.md).

V1.123 subsequently installed on explicit user request: verified V1.122 backup, exact payload hashes, personal INI byte-identical, no game launch. Gameplay validation still pending. [Install receipt](evidence/V1_123_INSTALL_CHECK.json).

V1.123 delivered:65/65 GitHub suites, ZIP/updater/Defender controlled. Geyser frozen; Stoneskin launch/expiry and War stomp Caltrops experimental. No local install or gameplay validation. [Receipt](V1_123_DELIVERY_RECEIPT.md).

## V1.123 latest steering

- Geyser V1.122 explicitly VALIDATED: frozen unchanged. Stoneskin gesture/materials validated; only launch/complete-expiry particles requested.
- Explicit limited visual authorization received for ASI SpawnEmitterAttached; public function and 72-byte contract read from game, external reader remains read-only. Internal notify constructor/direct-invocation proposal abandoned.
- Candidate: Strife Base/Molten launch once at coating, native ash once at full status expiry; no cast-end timer, world/form/shutdown false expiry.
- War Caltrops: full Stoneskin foot stomp, one native caltrops burst on existing particle callback; three actual source notify entries filter private donor coating/actor/blast. Native physics/VM untouched; hop result OPEN.
- Remove failed launch copier and unused Caltrops getter/tests; preserve validated Clone/Rampage/WorldEnder, controls/config. Coop last. No local build or installation.

V1.122 delivered:65/65 GitHub suites, ZIP/updater/Defender controlled. Geyser1.75s, Stoneskin1.25s with same gestures/FX, Caltrops grounded one-shot candidate; gameplay unverified. V1.122 installee sur demande avec sauvegarde verifiee de V1.121, INI/PAK conserves, sans lancement du jeu. [Receipt](V1_122_DELIVERY_RECEIPT.md).

## V1.122 latest steering

- V1.121 installed on explicit request, verified backup/INI preservation, no launch/runtime validation.
- User keeps Geyser/Stoneskin gestures and effects, wants shorter activation. Candidate Geyser1.75s with all FX/damage times native; Stoneskin1.25s with independent status lifetime.
- Caltrops different candidate: complete grounded War gesture alone, no Start/End splice, source flag, physics/VM patch or new scan/hook. V1.121 fallback if asset unavailable. Visual result OPEN.
- Preserve Clone/Rampage/WorldEnder, all validated settings/control paths. Coop last.

V1.121 delivered: 65/65 GitHub suites, ZIP/updater/Defender controlled. Caltrops/Geyser original-span retry and Stoneskin launch FX EXPERIMENTAL; accepted Stoneskin duration/materials retained. [Receipt](V1_121_DELIVERY_RECEIPT.md).

## V1.121 latest verdict and clean retry

- REJECTED: Caltrops recent duration/End/source-pose attempts, Geyser added ending pose/held frame (vertical bob). Removed from current ASI, historical packages preserved.
- VALIDATED by user: current Stoneskin gesture/duration/materials/restoration. Missing launch particles only: scoped native particle candidate added; activation/status remain accepted.
- EXPERIMENTAL: one continuous gesture over original cast duration for Caltrops/Geyser, no added end pose, source flag, physics or VM patch. Visual outcome and normal movement/jump must be checked.
- Clone/Rampage/WorldEnder and other accepted features/settings preserved. Coop tests last. No local install/build/launch.

V1.120 delivered: 65/65 GitHub tests, ZIP/updater/Defender controlled; Caltrops source-pose continuity EXPERIMENTAL, not yet user validated. Both half-second Strife animation changes retained. [Receipt](V1_120_DELIVERY_RECEIPT.md).

## V1.120 Caltrops clarification and visual candidate

- User: body bobs without actual displacement. Native movement/VM guard abandoned; no physical jump fix attempted.
- Candidate: keep native War TPS source pose updating only during owned transferred Caltrops; exact reflection/identity guards and restoration, no new hook/timing change. Visual hypothesis, not runtime validated.
- Prior End0.55 timing did NOT fix bob. Geyser/Stoneskin +0.50s retained exactly, pending user verdict. Clone/Appearance/Rampage accepted paths preserved.
- INI/Hotkeys unchanged, GitHub only, P2 last.

V1.119 delivered: 65/65 GitHub suites, ZIP/updater/Defender controlled; both +0.50s animation adjustments EXPERIMENTAL. Caltrops hop OPEN, unchanged. [Receipt](V1_119_DELIVERY_RECEIPT.md).

## V1.119 user feedback and candidate

- User requests Geyser/Stoneskin animations +0.50s: stationary return1.15s / nominal activation1.50s prepared, native gameplay retained.
- Caltrops War still hops in V1.118: NOT FIXED by the0.55s return. Stop duration-only retries; ask actor lift versus rendered-pose bob before another repair. Caltrops code unchanged now.
- Earlier Clone/Appearance/Rampage validations preserved. Stoneskin artwork/library variants/P2 not newly validated.
- No hook/VM/movement-control patch, no new config key, GitHub build only; personal INI untouched.

V1.118 delivered: 65/65 GitHub tests, ZIP/updater/Defender controlled; Geyser/Stoneskin transitions EXPERIMENTAL, Caltrops OPEN. [Receipt](V1_118_DELIVERY_RECEIPT.md).

User chooses simplest animation approach: Caltrops return0.55s as validated Clone, total1.12s. VM guard excluded; no explicit method approval inferred. Hop still needs test.

## V1.118 latest user report

- VALIDATED by user: Appearance tab present, War Clone OK; preserve those and earlier Rampage.
- OPEN: Geyser/Stoneskin a little abrupt; isolated fade/return retune prepared, native gameplay intact.
- OPEN: Caltrops hop persists; Blueprint flight/fall path identified offline. Proposed VM guard rejected by automatic approval review; no guard implemented. Explicit method approval and further proof required.
- Library variants/mineral artwork not explicitly validated; P2 deferred. No new keys/hooks/local build/install.

V1.117 delivered: 65/65 GitHub suites, package/updater/Defender controlled; gameplay corrections still EXPERIMENTAL. [Receipt](V1_117_DELIVERY_RECEIPT.md).

## V1.117 grouped video follow-up

- User-validated: Strife Rampage perfect, preserve. Prior accepted camera/controls and War World Ender retained.
- OPEN: Geyser static tail (V116 refused curve-bearing output); new private native pose/curve return prepared, gameplay untouched.
- OPEN: Strife Stoneskin too short and body too fiery; 1s activation / mineral body / native cloth prepared, full expiry restoration retained.
- OPEN: War Caltrops end hop / Clone gesture too short; private native channel return prepared.
- User could see NO new appearance choices. Existing 43-group library moved into direct Appearance tab; variants still unvalidated, no renderer expansion.
- 212 INI keys/55 Hotkey IDs unchanged. Github-only build, no local install/launch. Coop remains last.

## V1.116 shared appearance library

- User requests all remaining families: 43 groups / 451 native particles / 98 roles prepared; runtime validation pending.
- One common renderer replaces Caltrops-only code. All defaults Native, 42 new keys; 170 previous values and 55 Hotkey IDs retained.
- Only emitted particles: direct/static components and model/material variants need separate evidence; no fabricated alternate for single-look families.
- V1.114/115 remain unvalidated, V1.113 rejected; gameplay modules and accepted work unchanged; P2 last.

## V1.115 current appearance experiment

- User defers V1.114 validation and asks for skins; do not mark its Geyser/Stoneskin work accepted.
- Caltrops Native/Base/Frost 1/2/3 initial glyph and explosion selector prepared, runtime test pending. Ground model/idle/loop stay native; loaded assets only.
- Other catalogue families and Caltrops loop remain future work. All previous pending tests retained; coop last.

## V1.114 current priority

- V1.113 REJECTED: persistent jump lock after Geyser, wrong Stoneskin gesture/render.
- Retain V1.112 montage/control paths; stationary render-only Geyser and short original Stoneskin activation await user validation.
- Native Stoneskin A/B full shaders preserve fire switches; final Strife UV fit remains experimental.
- Rampage Strife ending, three Strife powers on War and status expiry accepted; initial Rampage charge damage unconfirmed; P2 last.

# Remaining work after V1.111 / candidate V1.112

- V1.112 user validation: Rampage Strife ending, all three Strife powers on War, and Stoneskin expiration accepted. V1.113 tests only Geyser static return, Stoneskin grounded gesture/movement and body/cloth rendering.
- Rampage opening charge damage on real enemies and latest shield orientation require explicit confirmation.
- Appearance inventory recorded in V1_112_APPEARANCE_CATALOG.md: 1,502 candidate export tables read, 269 detailed assets, Caltrops base/frost 1/2/3 visual bindings confirmed. Next implement a visual-only selector after runtime validation; tool/core usage, unlocks and equipped saves remain separate.
- P2 runtime tests deferred by user. Audit private instancing of mutable interruption-notify caches before simultaneous foreign casts; existing single-player acceptance is not coop proof.
- Heavy landing recovery remains a separate, previously retained experiment; no dash-recovery revival or broader control changes in V1.112.
- Arena HUD disappearance: no longer reproducible in later user tests; monitor logs, no forced HUD restore.

Preserve: accepted pistol OFF arms/holsters/blade effects, execution camera, horse jump/audio, War arm, cursor, Leviathan/Stinger, skins, gauges/ammo/hotkeys, blur controls and updater. Never treat older experimental feedback as blanket validation.


## V1.169 — options d’image, diagnostic SoulBarrier et arbre des cœurs

Deux filtres natifs facultatifs préparés avec contrats EXE vérifiés, réutilisation du service float, sans nouveau hook ; 255 anciennes valeurs inchangées. SoulBarrier est un orbe destructible et appelle réellement SourceControl.IsEnabled ; aucun patch d’asset. Nouveau bug visuel de niveaux des cœurs dans l’arbre laissé ouvert avant observation. Construction beta et tests demandés. [Périmètre](V1_169_REVIEW.md).


## V1.170 — indicateurs des cœurs, preuve et correctif ciblé

Deux captures hôte du même processus V1.168 : 205 widgets, aucune erreur ; 30 nœuds mineurs gardent leurs niveaux mais récupèrent leurs indicateurs après réouverture. Contrats de classe/package et RefreshNodes sans paramètres vérifiés. Candidat : un rafraîchissement natif après deux ticks complets de la page, identités faibles, pas de nouveau hook ni visibilité forcée. Désactivable ; effets d’image V1.169 cumulés. [Détails et tests](V1_170_REVIEW.md). Les journaux lus hors du contexte hôte étaient ceux du 16 novembre ; la capture et la version réellement chargée du 18 novembre ont été vérifiées via lecture hôte autorisée. Aucun fichier du jeu ni sauvegarde modifié par le lecteur externe.


## V1.170 — livraison du 19 novembre 2026

Beta cumulative publiée sur debug : 86/86 tests Windows, zéro avertissement/erreur C++, ZIP deux binaires AMD64 vérifié et Defender sans détection. 234 anciennes archives, main V1.168 et profils préservés. Aucun essai/install supplémentaire ; validation utilisateur du premier accès à l’arbre et des deux filtres encore attendue. [Reçu et tests](V1_170_DELIVERY_RECEIPT.md). SourceControl demeure en recherche.


## Suite du 19 novembre — attente du test V1.170

Correction de journal du chargeur préparée, non construite ; à regrouper avec un futur lot utile. Aucun retrait de code récent justifié après deux passes. SourceControl : branche native d’état/effet confirmée, aucun patch retenu sans mesure de saccade. [Revue](CONTINUATION_REVIEW_2026_11_19.md).


## V1.171 — construction debug demandée

Même périmètre expérimental que V1.170, plus capture du code Windows avant le log du chargeur. Aucun autre correctif démontré à intégrer. 258 clés et 55 actions inchangées ; main V1.168 préservée. [Critères et tests](V1_171_REVIEW.md). Build GitHub uniquement, sans installation automatique.


## V1.171 — livraison debug vérifiée

86/86 tests Windows, zéro avertissement/erreur C++, ZIP deux binaires AMD64 et lien vérifiés, Defender sans détection. 235 anciennes archives conservées ; 258 clés, 55 actions et main V1.168 inchangées. Pas d’installation automatique ni validation en jeu annoncée. Seule différence fonctionnelle de source depuis V1.170 : code d’erreur du chargeur capturé avant le log. [Reçu, ZIP et tests](V1_171_DELIVERY_RECEIPT.md).


## V1.171 validée — freezes et charge GPU

Validation fonctionnelle utilisateur reçue, sans promotion main. Freezes confirmés pendant 31 secondes de compteurs Windows : 3D 51–65 %, mémoire dédiée environ 3,2 Gio ; pas de temps par image. Optimisation CPU de HookSetPS préparée sans build : éviter les verrous/table tant qu’aucun shader de visée n’est reconnu ; native transmise et filtrage existant préservés. Gain et cause des freezes non établis. [Preuves, limites et suite](GPU_FREEZE_REVIEW_2026_11_19.md).


## V1.172 — appel aérien demandé

Case indépendante OFF sous Horse Everywhere ; contrôle de sol de l’action native adapté uniquement en chute/saut ou plané local. Signatures natives, résultat et hausse de 100 unités contrôlés hors jeu. 259 clés dont les 258 anciennes inchangées, 55 actions conservées. Petite optimisation CPU précédente cumulée ; micro-saccades toujours ouvertes. Construction GitHub, aucun remplacement automatique du jeu. [Périmètre et tests](V1_172_REVIEW.md).


## V1.172 — livraison vérifiée

86/86 tests Windows, zéro avertissement/erreur C++, ZIP deux binaires contrôlé, lien vérifié et Defender sans détection. 259 clés, les 258 anciennes valeurs et 55 actions préservées ; aucune installation ou promotion main. Appel aérien OFF par défaut sous Horse Everywhere, validation utilisateur attendue. Optimisation CPU cumulée, micro-saccades non annoncées corrigées. [Reçu, ZIP et tests](V1_172_DELIVERY_RECEIPT.md).


## GPU — comparaison native du 19 novembre

Comparaison autorisée V1.172 / sans ASI, carte Arc B580 identique et premier plan suivi. Retour utilisateur : charge plus basse et jeu plus fluide sans mod ; utilisation 3D médiane Windows 50 % / 47,5 %, mémoire dédiée environ 3,35 / 2,85 Gio, intervalles API proches sur ces fenêtres courtes. Cause non isolée. Deux fichiers V1.172 restaurés, INI et sauvegardes intacts ; aucun fichier ne reste désactivé. Prochain essai proposé : seul NativeCustomDOF OFF avec le mod, sans build et après préparation utilisateur. [Résultats et limites](GPU_NATIVE_COMPARISON_2026_11_19.md).


## TPS — effet du flou confirmé par retour utilisateur

L’essai suivant a porté sur TPSCustomDOF OFF, pas sur NativeCustomDOF : préparation lue TPS=1, NativeCustomDOF=1, TPSCustomDOF=0. 15 observations toutes au premier plan ; retour utilisateur répété : OFF plus fluide, ON moins fluide. Le chiffre 100 % pourrait selon lui relever du pilote, sans confirmation technique. Aucun relevé ON contrôlé capturé car jeu fermé. Choix demandé avant changement : uniquement TPSCustomDOF OFF dans le profil actuel et les futurs défauts ; garder le profil natif, la correction de mise au point et l’option réactivable. Aucun défaut/profil changé automatiquement à ce stade. Fichiers V1.172 restaurés, aucun fichier ne reste désactivé. [Analyse et limites](GPU_NATIVE_COMPARISON_2026_11_19.md).


## Optimisation caméra sans changement de réglages — 19 novembre 2026

Décision utilisateur : REJETÉ, le passage automatique de TPSCustomDOF sur OFF. Ne modifier ni le profil personnel ni les défauts. La suite porte exclusivement sur du travail CPU évitable, à rendu conservé.

Depuis debug 3505391 / binaire V1.172 : les trois chemins TPS réutilisent leur compensation de mise au point réussie pour éviter son second calcul dans ApplyBlur. La projection des bornes est omise lorsque la région choisie atteint déjà 20000 unités, plafond du résultat qui aurait été calculé. Aucun hook, réglage, fréquence de service, qualité GPU ou ressource persistante ajouté. Le chemin natif conserve son contrat. Retour arrière : rétablir TpsCameraFocus.h et les trois appels de CameraTraceFeature.cpp depuis 3505391.

CONTRÔLE À EFFECTUER sur GitHub uniquement : tests existants et 20 480 combinaisons comparant tous les octets de la sortie caméra avec l'ancienne implémentation, pour les chemins TPS et natif. Aucun gain FPS/GPU ni suppression des saccades annoncé ; validation en jeu encore requise. Pas de nouveau ZIP ni installation pour ce contrôle.


Contrôle terminé : Windows x64 Release, 86/86 tests réussis, zéro avertissement/erreur C++. Les 20 480 combinaisons du test de parité comparent le chemin TPS combiné et le chemin natif indépendant, octet par octet, avec le calcul précédent. Source 4e3265180592a447d5de3c74c12504895b9b6fbe. [GitHub Actions](https://github.com/DeadneM/Darksiders-Genesis-Enhanced-PC-Mod/actions/runs/44600037723). Statut : CONSTRUIT et CONTRÔLÉ, gain de fluidité EXPÉRIMENTAL, non validé en jeu. Vérifier dans la même scène, avec les mêmes réglages : aspect/mise au point inchangés et éventuelle différence de saccades, à pied/cheval/ultime et pendant les roues. Aucun ZIP publié ou installé ; V1.172 reste la dernière livraison. Main/archive/v1.168 inchangés après vérification distante.


## Audit global des optimisations — 19 novembre 2026

Sources debug 0499f6f : inventaire 62 C++ / 125 headers, deux passes comparées (chemins fréquents puis garde-fous/invalidation/mesures). Dernier journal V1.172 lu, sans capture : gameplay inclusif avg858,62µs/max22,45ms ; appearance-discovery max8,23ms ; 78 589 432 draws comptés, deux shaders reconnus, 54 masqués. Pas de causalité freeze ni temps GPU déduits. Priorités : télémétrie/gestion des shaders, lectures d'identité groupées, contexte gameplay partagé, scans encore sans budget temps ; petits candidats CRC, focusP2 et fallbackDOF. Aucune suppression de production démontrée sûre. Propositions non implémentées ; aucun profil/défaut, source, binaire ou ZIP modifié. Dernier contrôle 86/86 reste celui de 4e32651. [Audit, comparaison et prochaines étapes](FULL_OPTIMIZATION_AUDIT_2026_11_19.md).


## V1.173 — lot CPU demandé, réactivité à préserver

Depuis V1.172/c11ea66 : comptage atomique par draw retiré (filtrage conservé), CRC/tailles shaders, lectures d'identité groupées avec fallback, focus P2 partagé. Aucun changement de réglage/défaut, rythme de scan/service/input ou interception. Pas de cache inter-image. PRÉPARÉ / EXPÉRIMENTAL avant CI GitHub ; aucun build local ni installation. Critère : même comportement/rendu et transitions skins/effets immédiates, puis gain à mesurer. [Périmètre, risques et tests](V1_173_REVIEW.md).


## V1.173 — livraison vérifiée, réactivité à tester

Source 28ab24f958084aa5982404888c3cebb1866685cc, archive d84168bd5184247f09088e61bbee529438eaf51f. GitHub :86/86 tests, zéro erreur C++, un avertissement C28020 de génération constexpr revu et documenté (aucun masquage). ZIP deux binaires contrôlé ; Defender aucune détection ; 259 clés/défauts/bindings préservés ; 237 anciennes archives et branches protégées inchangées. Aucune temporisation ou nouvelle réduction de cadence ; aucune installation. Gain de fluidité EXPÉRIMENTAL. Suite : essai groupé réactivité skins/effets/transitions, rendu/fluidité à réglages constants, coop en dernier. [Livraison et rollback](V1_173_DELIVERY_RECEIPT.md).


## Publication V1.173 demandée — 20 novembre

Promotion main autorisée, binaires Release V1.173 réutilisés sans recompilation. Aucun gain de fluidité ni correction du crash GPU déclarés validés. Archives/configuration conservées. [Périmètre et limites](V1_173_MAIN_RELEASE.md).


Publication V1.173 CONFIRMÉE sur main et release v1.173 : asset vérifié par empreinte GitHub identique au build existant ; pas de recompilation. 86/86 tests antérieurs, un avertissement constexpr documenté ; crash GPU non attribué. [Preuve](evidence/V1_173_RELEASE_CHECK.json).


## V1.174 — Native et réglages des deux effets d'image

Retour utilisateur : V1.173/coop/appel aérien acceptés ; TPS encore gourmand, crash GPU non attribué. Lot limité aux curseurs motion blur / limite chromatique, Native par défaut, 0 désactive, sauvegarde et migration anciennes cases. Aucune modification de DOF/cadence/skins. Table CRC générée sans indice pour l'analyseur. PRÉPARÉ avant CI GitHub ; pas de build local ni installation. [Détail et tests](V1_174_REVIEW.md).


## V1.174 — livraison contrôlée

Source a4f27706d89118ac9c40066f2b0c59058aa79716, archive 69fe6bef946cfa5306bcfbace9fee6966fa1836c : 86/86 tests Windows, zéro avertissement/erreur C++, ZIP deux binaires vérifié, Defender aucune détection. Mode Native par défaut ; slider/saisie motion blur0–1 et limite chromatique0–10. 259 anciennes valeurs conservées,2nouvelles ; aucune cadence ou DOF changé, aucune installation. Nouvelle image à valider en jeu. Main V1.173/archives préservées. Prochaine priorité TPS : mesure ciblée des passes GPU, pas de changement de qualité à l'aveugle. [Livraison et rollback](V1_174_DELIVERY_RECEIPT.md).


## V1.175 — chromatique et relevé GPU non concluant

Motion blur validé, plafond chromatique sans effet apparent : le vrai champ d'intensité/bit est prouvé hors jeu et appliqué par le callback caméra existant, avec publication atomique. Native/poids partiels inchangés ; aucun nouveau hook ni délai. Tests préparés, rendu expérimental. WPR GPU refusé par Windows ; TPS0/12 au premier plan et pas de native mesurée, aucune comparaison exploitable ni conclusion GPU. [Contrat, limites et tests](V1_175_REVIEW.md).


## V1.175 — livraison contrôlée

Source c740283326b05872c0677e7bdbc6374caa08c6ba, archive f32bdd5a94046def8a7d6a44cd8c976a5ed348ea. Après correction du Snapshot oublié dans le premier run :86/86 tests, zéro avertissement/erreur C++, ZIP deux binaires contrôlé, Defender aucune détection. Intensité chromatique réelle via caméra existante, Native et mélanges partiels conservés, aucun nouveau hook/cadence ; motion blur inchangé. Rendu expérimental à tester0/1/5/Native. 261 anciennes valeurs préservées,262 clés ;239 anciens ZIP conservés. Aucune installation, main V1.173 intacte. GPU : aucune comparaison exploitable (TPS0/12 premier plan, pas de native, WPR refusé), aucune conclusion de performance. [Livraison et rollback](V1_175_DELIVERY_RECEIPT.md).
