# 0002 : logique en C++, contenu en Blueprint, données en texte

**Statut :** accepté, décembre 2026.

## Contexte

Le projet est développé par une seule personne avec l'aide d'agents (Claude Code). Les Blueprints et les assets Unreal sont des fichiers binaires : un agent ne peut ni les lire, ni les comparer, ni les modifier. Le C++, la config et les fichiers JSON/CSV sont du texte.

## Décision

- Toute la **logique de jeu** est en C++, dans le module `Silicate`.
- Les **Blueprints** héritent des classes C++ et servent à assembler le contenu (meshes, sons, effets) et à régler des valeurs.
- Les **données de réglage** (pannes, pièces, améliorations, barèmes) vivent en texte dans `Data/` et sont importées en DataTables.
- Les **règles** sont écrites comme des modèles purs, testables par tests d'automatisation sans ouvrir de carte.

## Conséquences

- Un agent peut développer, relire et tester un système presque entier.
- Chaque PR liste les gestes à faire dans l'éditeur (créer un Blueprint enfant, réimporter une DataTable).
- Prototyper une idée vite reste possible en Blueprint, mais une règle validée est reportée en C++.
- Il faut le compilateur C++ de Microsoft (MSVC, installé via Visual Studio) et les compilations prennent du temps. L'éditeur de code est VS Code, voir [docs/setup.md](../setup.md).
