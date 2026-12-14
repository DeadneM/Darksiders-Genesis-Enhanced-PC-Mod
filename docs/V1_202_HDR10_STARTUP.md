# V1.202 — démarrage HDR10

**EXPÉRIMENTAL sur debug.** Retrouver dès le lancement le rendu HDR validé de V1.200. Conserver les réglages, le panneau compact et le test de sortie de pause de [V1.201](V1_201_HDR_MENU_EXIT.md).

## Constat

Le joueur rapporte le même défaut après relance. Dans le journal V1.201 disponible, le chargement de l’ASI commence environ 1,9 seconde avant la fin de la préparation HDR10. Le jeu sélectionne ensuite RGB10A2, sans trace du constructeur de la fenêtre DX11 ni de l’acceptation du mode flip. Les deux présentations observées indiquent `swapEffect=0`, `signaling=0`, `render=0->0`. La composition HDR de l’interface reste inactive.

Le mod renvoie lui-même `887A0004` avant la vérification de l’écran si le format ou la présentation ne convient pas. La création de la fenêtre avant la préparation du mod est une hypothèse à vérifier.

## Changement isolé

Pour les deux profils HDR10, le premier appel de création de fabrique DXGI qui charge l’ASI attend la fin de la préparation de la fenêtre, au maximum trois secondes. L’attente commence après le retour du chargement des bibliothèques. Elle se termine sur succès, indisponibilité ou expiration. Les appels suivants et ceux du travailleur ne prennent pas cette attente. Les autres profils et les chargeurs tiers conservent leur chemin habituel.

Le signal de préparation ne dépend ni de la première image ni du succès de la présentation. Le contrôle de l’exécutable, la sélection du format, la calibration, le traitement de l’interface et la protection Alt+Tab restent inchangés. Le test HdrStartup couvre les profils exclus, les signaux précoces ou différés, le refus et l’expiration.

## Vérification en jeu

1. Jeu fermé, sauvegarder puis remplacer ensemble `dxgi.dll` et `DarksidersGenesisMod.asi`. Conserver l’INI personnel. Démarrer avec le même profil HDR10.
2. Dans **Graphics → HDR → Exposure & display info**, vérifier **RGB10A2 | DXGI flip**, **HDR signaling: accepted** et **HDR rendering: enabled**. Confirmer visuellement le retour du rendu en jeu.
3. Ensuite seulement, ouvrir et refermer la pause et les cœurs. Vérifier la disparition du fond noir et la continuité du HUD.

Si l’activation échoue, vérifier dans le journal le résultat `HDR10_VIEWPORT_READY_BEFORE_FACTORY`, `HDR10_VIEWPORT_UNAVAILABLE` ou `HDR10_VIEWPORT_WAIT_TIMEOUT`. Le détail indique les millisecondes d’attente. Comparer ensuite la sélection à la création ou à la mise à jour, la confirmation du mode flip et le résultat de présentation. `displayHdr=-1` indique que la vérification de l’écran n’a pas été atteinte.

## Retour arrière

Jeu fermé, remettre les deux binaires V1.200 sauvegardés ensemble. Garder l’INI actuel, les raccourcis et les sauvegardes.
