# Reverb Calc

Plugin VST3 à placer en insert (avant la réverb) sur un bus réverb.
Le son passe **sans aucune modification** : le plugin sert seulement à calculer
les temps de réverb calés sur le tempo.

## Fonctions

- **TAP** : il clignote au tempo affiché. Clique dessus pour l'activer (il s'allume en dégradé), puis tape le tempo sur la touche **Entrée**.
  Le BPM est la moyenne des 8 derniers intervalles. Après plus de 2 s sans appui, une nouvelle série commence.
  **Échap** ou un nouveau clic sur TAP désactive le mode.
- **Champ BPM** : clique dedans, tape la valeur (ex. `92` ou `92,5`), puis valide avec Entrée.
- **Tempo DAW** : reprend le tempo du projet (le transport doit avoir tourné au moins une fois).
- **Réglages réverb** : pré-delay et decay pour 4 types de réverb (decay = durée totale − pré-delay,
  pour que la queue finisse pile sur le temps) :

  | Type     | Pré-delay | Durée totale |
  |----------|-----------|--------------|
  | Hall     | 1/64      | 1 mesure     |
  | Plate    | 1/128     | 1/2          |
  | Room     | 1/256     | 1/4          |
  | Ambiance | 1/512     | 1/8          |

- **Valeurs de notes** : 1/1 à 1/32, en durée normale, pointée et triolet (pratique aussi pour un delay).
- **Clic sur une valeur** : elle est copiée dans le presse-papier (le nombre seul).
- **Vumètre IN** (stéréo) : niveau du signal qui entre dans le plugin, avec maintien de crête. Il affiche CLIP en rouge si le signal atteint 0 dB.
- Le BPM est un paramètre automatisable, sauvegardé avec le projet.

## Touche Entrée dans le DAW

Certains DAW gardent le clavier pour eux. Si Entrée lance la lecture au lieu de taper le tempo :
- **Reaper** : dans la fenêtre du plugin, menu `+` → coche *Send all keyboard input to plug-in*.
- **Ableton Live / Cubase / autres** : clique d'abord dans la fenêtre du plugin pour qu'elle ait le focus.
  Si le DAW intercepte quand même Entrée, utilise la version **Standalone** (Reverb Calc.exe) ou le champ BPM.

## Compiler pour Windows

### Option A : sans rien installer (GitHub)
1. Crée un dépôt GitHub et envoie-y ce dossier (avec le dossier caché `.github`).
2. Onglet **Actions** → *Build Windows VST3* tourne tout seul (environ 10 min).
3. Télécharge l'artefact **ReverbCalc-Windows** en bas de la page du build.

### Option B : sur ton PC
1. Installe **Visual Studio 2022 Community** (charge de travail « Développement Desktop en C++ »),
   **CMake** et **Git**.
2. Dans le dossier du projet :
   ```
   cmake -B build -G "Visual Studio 17 2022" -A x64
   cmake --build build --config Release --target ReverbCalc_VST3
   ```
   JUCE est téléchargé automatiquement au premier lancement.
3. Le plugin se trouve dans `build\ReverbCalc_artefacts\Release\VST3\Reverb Calc.vst3`.

## Installer
Copie `Reverb Calc.vst3` dans `C:\Program Files\Common Files\VST3\`, puis relance un scan des plugins dans ton DAW.
