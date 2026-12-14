# Mise en route sur ta machine (Windows + VS Code)

À faire une fois, dans l'ordre. On code dans **VS Code**, mais Unreal a besoin du **compilateur C++ de Microsoft (MSVC)**, qui ne s'installe qu'avec l'installeur de Visual Studio. On installe donc Visual Studio uniquement pour ses outils, sans s'en servir comme éditeur.

## 1. Installer les outils

1. **Unreal Engine 5.8** : via l'Epic Games Launcher.
2. **Compilateur MSVC** : télécharger l'installeur de [Visual Studio 2022 Community](https://visualstudio.microsoft.com/fr/vs/community/) (gratuit) et cocher :
   - la charge de travail **Développement de jeux en C++**, avec l'option *Programme d'installation d'Unreal Engine* ;
   - la charge de travail **Développement Desktop en C++** ;
   - dans *Composants individuels* : **SDK .NET** et un **SDK Windows 10 ou 11** récent.

   Les versions exactes de MSVC et du SDK Windows attendues par Unreal 5.8 sont listées dans ses [notes de version](https://dev.epicgames.com/documentation/unreal-engine/unreal-engine-5-8-release-notes) (section *Platform SDK Upgrades*). Si une version manque, Unreal le dit au moment de compiler : il suffit alors de cocher le composant indiqué dans l'installeur.
3. **VS Code** et ses extensions : à l'ouverture du dépôt, VS Code propose d'installer les extensions recommandées (`.vscode/extensions.json`) :
   - **C/C++** (Microsoft) : coloration, autocomplétion et débogueur ;
   - **C#** (Microsoft) : pour lire les fichiers `*.Build.cs` et `*.Target.cs` ;
   - **EditorConfig** : applique le style du projet (tabulations).
4. **Git LFS** : installer [Git LFS](https://git-lfs.com), puis dans le dépôt : `git lfs install`.

## 2. Premier lancement

1. Cloner le dépôt.
2. Double-cliquer sur `Silicate.uproject`. Unreal propose de compiler le module `Silicate` : accepter. La première compilation prend plusieurs minutes.
3. Dans l'éditeur Unreal, vérifier que VS Code est l'éditeur de code : *Edit > Editor Preferences > General > Source Code > Source Code Editor* = **Visual Studio Code** (le projet le règle par défaut).
4. *Tools > Refresh Visual Studio Code Project* : génère `Silicate.code-workspace` et le dossier `.vscode/` (ignorés par Git, chacun les régénère chez soi).
5. Ouvrir `Silicate.code-workspace` dans VS Code (*Fichier > Ouvrir l'espace de travail depuis un fichier*). Toujours ouvrir le workspace, pas simplement le dossier : c'est lui qui donne à l'autocomplétion les chemins d'Unreal.

## 3. Le quotidien dans VS Code

- **Compiler** : *Terminal > Run Build Task* (`Ctrl+Maj+B`), tâche `SilicateEditor Win64 Development Build`. Fermer l'éditeur Unreal avant, ou utiliser *Live Coding* (`Ctrl+Alt+F11` dans l'éditeur) pour les petites modifications de `.cpp`.
- **Lancer avec le débogueur** : onglet *Exécuter et déboguer*, configuration `Launch SilicateEditor (Development)`, puis `F5`. Les points d'arrêt posés dans le C++ fonctionnent.
- **Après ajout ou suppression d'un fichier C++** : *Tools > Refresh Visual Studio Code Project* dans l'éditeur Unreal, sinon l'autocomplétion ne voit pas le nouveau fichier.

## 4. Vérifier que tout marche

Dans l'éditeur Unreal : *Tools > Session Frontend > Automation*, cocher `Silicate` et lancer. Le test de fumée `Silicate.Smoke.ModuleLoads` doit passer.

## 5. Premiers gestes dans l'éditeur

- Créer la carte `Content/Silicate/Maps/L_Prototype`, puis la déclarer comme carte de démarrage (*Project Settings > Maps & Modes*). Le mode de jeu `SilicateGameModeBase` est déjà réglé.
- Enregistrer et committer : le `.umap` part automatiquement dans Git LFS.
