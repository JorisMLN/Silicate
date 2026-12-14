# Mise en route sur ta machine

À faire une fois, dans l'ordre.

1. **Unreal Engine 5.8** : installer via l'Epic Games Launcher.
2. **IDE** : [Rider](https://www.jetbrains.com/rider/) (gratuit en usage non commercial) ou Visual Studio 2022 avec les charges de travail « Développement de jeux en C++ » et « Développement Desktop en C++ ». L'installeur d'Unreal indique les composants exacts.
3. **Git LFS** : installer [Git LFS](https://git-lfs.com), puis dans le dépôt : `git lfs install`.
4. **Cloner** le dépôt, puis clic droit sur `Silicate.uproject` > *Generate Visual Studio project files* (inutile avec Rider).
5. **Compiler et ouvrir** : ouvrir `Silicate.uproject` (Unreal propose de compiler le module), ou lancer la cible `SilicateEditor` depuis l'IDE.
6. **Vérifier** : dans l'éditeur, *Tools > Session Frontend > Automation*, lancer les tests `Silicate` (le test de fumée doit passer).

## Premiers gestes dans l'éditeur

- Créer la carte `Content/Silicate/Maps/L_Prototype`, puis la déclarer comme carte de démarrage (*Project Settings > Maps & Modes*). Le mode de jeu `SilicateGameModeBase` est déjà réglé.
- Enregistrer et committer : le `.umap` part automatiquement dans Git LFS.
