# CLAUDE.md : guide pour les agents

Ce fichier est lu en premier par Claude Code (et tout autre agent) qui travaille sur Silicate. Il dit quoi lire, comment le projet est organisé et ce qu'un agent peut ou ne peut pas faire. Les humains peuvent le lire aussi : c'est la carte du projet.

## Le projet en bref

Silicate est un jeu solo sous **Unreal Engine 5.8**, développé par une seule personne (Jo). On y incarne un technicien transhumain qui répare des radiotélescopes dans un désert de sel avec son van-atelier. Piliers : puzzles de réparation pédagogiques, gestion du van, planning de pannes à urgence variable, solitude.

Avant toute tâche de gameplay, lire :

1. [docs/game-design.md](docs/game-design.md) : la conception (ce qui est décidé, en piste ou ouvert).
2. [docs/architecture/README.md](docs/architecture/README.md) : comment le jeu est découpé en systèmes.
3. La fiche du système concerné dans `docs/architecture/`.
4. [docs/conventions.md](docs/conventions.md) : nommage, dossiers, style.

Le lore est dans [docs/lore.md](docs/lore.md). Les décisions techniques sont dans [docs/decisions/](docs/decisions/).

## Règle d'or : ne jamais trancher un point [Ouvert]

Les docs marquent chaque point **[Décidé]**, **[Piste]** ou **[Ouvert]**. Un agent :

- implémente ce qui est **[Décidé]** ;
- peut implémenter une **[Piste]** en le signalant dans sa PR ;
- ne tranche **jamais** un point **[Ouvert]** : il le laisse paramétrable, ou il pose la question à Jo.

Quand une décision est prise en cours de route, la noter dans le doc concerné (et dans `docs/decisions/` si elle est technique).

## Ce qu'un agent peut et ne peut pas faire

Unreal stocke une grande partie du projet dans des fichiers binaires (`.uasset`, `.umap`). Un agent ne peut ni les lire ni les modifier. D'où la répartition :

| Un agent peut | Jo fait dans l'éditeur |
| --- | --- |
| Écrire et relire le C++ (`Source/`) | Créer les Blueprints enfants des classes C++ |
| Modifier la config (`Config/*.ini`, Gameplay Tags) | Construire les cartes, placer les acteurs |
| Écrire les données texte (`Data/*.json`, `*.csv`) | Réimporter les données dans leurs DataTables |
| Écrire les tests d'automatisation | Régler l'art, le son, l'éclairage |
| Écrire la doc | Tester le ressenti en jeu |

Conséquences pour le code :

- **Toute la logique de jeu est en C++.** Les Blueprints servent à assembler le contenu et à régler des valeurs, pas à porter des règles.
- **Les données de réglage vivent en texte** dans `Data/` (JSON ou CSV) et sont importées en DataTables. Pas de valeurs magiques cachées dans un asset binaire.
- **Les règles sont testables sans l'éditeur** : séparer le modèle (structs et classes C++ pures, sans monde ni acteur) de sa représentation (acteurs, composants, widgets). Voir [docs/architecture/README.md](docs/architecture/README.md).
- Quand une tâche demande un geste dans l'éditeur (créer un Blueprint, brancher un asset), l'agent l'écrit dans la description de sa PR, section « À faire dans l'éditeur ».

## Organisation du dépôt

```
Silicate.uproject        Projet Unreal (moteur 5.8)
Source/Silicate/         Module de jeu C++ unique
  Public/ Private/       En-têtes et implémentations, rangés par système (voir conventions)
  Private/Tests/         Tests d'automatisation
Config/                  Réglages du moteur et Gameplay Tags (texte)
Content/                 Assets Unreal (binaires, Git LFS) : jamais modifiés par un agent
Data/                    Données de jeu en texte (pannes, pièces, améliorations...)
docs/                    Conception, lore, architecture, conventions, décisions
```

## Compiler et tester

Ces commandes tournent sur la machine de Jo (Windows, Unreal 5.8 installé). Remplacer `<UE>` par le dossier du moteur (souvent `C:\Program Files\Epic Games\UE_5.8`) et `<Projet>` par le chemin du dépôt.

Compiler l'éditeur :

```
"<UE>\Engine\Build\BatchFiles\Build.bat" SilicateEditor Win64 Development -Project="<Projet>\Silicate.uproject" -WaitMutex
```

Lancer les tests (sans fenêtre) :

```
"<UE>\Engine\Binaries\Win64\UnrealEditor-Cmd.exe" "<Projet>\Silicate.uproject" -ExecCmds="Automation RunTests Silicate; Quit" -unattended -nopause -NullRHI -log
```

L'éditeur de code est **VS Code** (voir [docs/setup.md](docs/setup.md)). Après ajout ou suppression de fichiers C++, régénérer l'espace de travail : dans l'éditeur Unreal, *Tools > Refresh Visual Studio Code Project*. Dans VS Code, la tâche `SilicateEditor Win64 Development Build` (*Terminal > Run Build Task*) compile, et la configuration de lancement `Launch SilicateEditor (Development)` démarre l'éditeur sous débogueur.

**Agent dans le cloud :** le moteur n'y est pas installé, donc impossible de compiler. L'agent le dit clairement dans sa PR (« non compilé ») et Jo compile, ou l'agent passe par une session sur la machine de Jo.

## Façon de travailler

- Une tâche = une branche = une PR. Ne jamais pousser sur `main`, ne jamais fusionner sans l'accord de Jo.
- Petites PR : un système ou une fonctionnalité à la fois.
- Description de PR : ce qui change, comment le tester, ce qui reste à faire dans l'éditeur, les points [Ouvert] rencontrés.
- Messages de commit en français, à l'impératif (« Ajouter le modèle de circuit »).
- Mettre à jour la doc d'architecture dans la même PR que le code qui la contredit.
- Langue : docs, commentaires et messages en français ; identifiants de code en anglais (convention Unreal).
