# Conventions

Règles communes au code, aux assets et aux données. Elles suivent le [standard de codage d'Unreal](https://dev.epicgames.com/documentation/unreal-engine/epic-cplusplus-coding-standard-for-unreal-engine) sauf mention contraire.

## Langue

- Identifiants de code (classes, fonctions, variables) : **anglais**.
- Commentaires, docs, messages de commit et de PR : **français**.
- Textes affichés au joueur : jamais en dur dans le code, toujours via `FText` et les tables de chaînes (localisation prévue).

## C++

### Préfixes Unreal

| Préfixe | Pour | Exemple |
| --- | --- | --- |
| `A` | Acteur | `AVanPawn`, `ARepairStation` |
| `U` | UObject, composant, sous-système | `UVanCargoComponent`, `UMissionSubsystem` |
| `F` | Struct ou classe C++ pure | `FCircuitModel`, `FMissionInstance` |
| `E` | Enum (`enum class`) | `EMissionState` |
| `I` | Interface | `IRepairable` |

### Rangement

Un sous-dossier par système, le même dans `Public/` et `Private/` :

```
Source/Silicate/
  Public/Core/        Public/Van/       Public/Repair/
  Public/Missions/    Public/Travel/    Public/World/
  Public/Economy/     Public/UI/
  Private/...         (même découpage)
  Private/Tests/<Système>/
```

Les noms de systèmes correspondent aux fiches de [architecture/](architecture/README.md).

### Modèle et représentation

- Le **modèle** (règles, état, calculs) est une struct ou une classe `F...` sans dépendance au monde (`UWorld`), aux acteurs ou au rendu. Il est testable en test unitaire.
- La **représentation** (acteur, composant, widget) possède un modèle, lui transmet les actions du joueur et affiche son état.
- Les systèmes communiquent par **délégués** (`DECLARE_DYNAMIC_MULTICAST_DELEGATE...`) et par **sous-systèmes**, pas par des références directes croisées.

### Style

- Tabulations, accolades sur leur propre ligne (style Unreal). Voir `.editorconfig`.
- `UPROPERTY` exposées à l'éditeur : `EditDefaultsOnly` pour les réglages, `VisibleAnywhere` pour l'état observable, catégorie = nom du système (`Category = "Van"`).
- Pas de `Tick` sans raison : préférer timers et événements.
- Logs via `LogSilicate` (ou une catégorie par système quand le volume le justifie).

## Tests

- Tests d'automatisation Unreal dans `Private/Tests/<Système>/`, nom de test `Silicate.<Système>.<Cas>` (ex. `Silicate.Repair.FuseBlowsOnOvercurrent`).
- Chaque règle de modèle a au moins un test. Les tests de modèle n'ont pas besoin de monde (`EditorContext | EngineFilter`).

## Assets (Content/)

Tout le contenu du jeu sous `Content/Silicate/`, rangé par système puis par type :

```
Content/Silicate/
  Maps/          Van/          Repair/        Dishes/
  Missions/      Environment/  UI/            Audio/
  Data/          (DataTables importées depuis Data/)
  Core/          (GameMode, PlayerController, réglages globaux)
```

Préfixes d'assets :

| Préfixe | Type | Préfixe | Type |
| --- | --- | --- | --- |
| `BP_` | Blueprint | `L_` | Carte (level) |
| `WBP_` | Widget Blueprint | `DT_` | DataTable |
| `DA_` | Data Asset | `SM_` | Static Mesh |
| `SK_` | Skeletal Mesh | `M_` / `MI_` | Matériau / instance |
| `T_` | Texture | `PM_` | Matériau physique |
| `IA_` / `IMC_` | Input Action / Mapping Context | `S_` / `SC_` | Son / Sound Cue |

## Données (Data/)

- Fichiers JSON ou CSV, un par DataTable : `Data/<Système>/<Nom>.json` ↔ `Content/Silicate/Data/DT_<Nom>`.
- Chaque fichier correspond à une struct `F...Row : public FTableRowBase` dans le code. Changer la struct implique de mettre à jour le fichier dans la même PR.
- Identifiants de lignes en `PascalCase` anglais (`RedWire`, `Fuse10A`).

## Gameplay Tags

- Déclarés dans `Config/DefaultGameplayTags.ini` (texte, modifiable par un agent).
- Hiérarchie `Système.Catégorie.Valeur` : `Mission.Urgency.Critical`, `Terrain.Salt.Soft`, `Resource.Fuel`.
- Toujours un `DevComment` qui renvoie au doc de conception.

## Git

- Branche par tâche, PR vers `main`, fusion après relecture de Jo.
- Commits en français, à l'impératif, une idée par commit.
- Assets binaires en Git LFS (voir `.gitattributes`). Pour une carte ou un asset sur lequel on travaille longtemps, le verrouiller : `git lfs lock Content/Silicate/Maps/L_Prototype.umap`.
