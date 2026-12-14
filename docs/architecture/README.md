# Architecture : vue d'ensemble

Comment le jeu décrit dans [game-design.md](../game-design.md) est découpé en systèmes, et comment ces systèmes se parlent. Ce document est une **cible** : rien n'est encore codé. Il évolue avec le code, dans les mêmes PR.

Légende : **[Décidé]**, **[Piste]**, **[Ouvert]**, comme dans le document de conception.

## Principes

1. **[Décidé]** Un seul module de jeu C++ (`Silicate`), découpé en dossiers par système. On ne crée de module séparé que si un besoin réel apparaît (temps de compilation, plugin réutilisable).
2. **[Décidé]** Logique en C++, contenu et réglages en Blueprint et en données. Voir [ADR 0002](../decisions/0002-cpp-et-blueprint.md).
3. **[Décidé]** Séparer **modèle** (règles pures, testables sans éditeur) et **représentation** (acteurs, composants, widgets). C'est ce qui permet à un agent de développer et vérifier une règle sans ouvrir Unreal.
4. **[Décidé]** Données de réglage en texte (`Data/`), importées en DataTables.
5. **[Décidé]** Les systèmes se parlent par événements (délégués) et par sous-systèmes. Pas de dépendances croisées directes entre acteurs de systèmes différents.
6. **[Décidé]** Identifiants partagés en Gameplay Tags (urgence, terrain, ressources, types de pannes).
7. **[Piste]** Le temps de jeu est simulé par une horloge unique : tout ce qui dépend du temps (jour/nuit, météo, délais de mission, livraisons) la lit au lieu de compter de son côté.

## Les systèmes

| Système | Fiche | Rôle | Sections du GDD |
| --- | --- | --- | --- |
| Monde | [monde.md](monde.md) | Horloge, jour/nuit, météo, carte des paraboles | §6, §9 |
| Van | [van.md](van.md) | Conduite, ressources, chargement, améliorations, IA de bord | §5 |
| Réparation | [reparation.md](reparation.md) | Puzzles électriques, électroniques et mécaniques | §4 |
| Missions | [missions.md](missions.md) | Radio, planning, urgence, délais, cascades | §7 |
| Trajets | [trajets.md](trajets.md) | Terrains, itinéraires, estimation du temps de trajet | §6 |
| Économie | [economie.md](economie.md) | Argent, réputation, bureau, commandes, bureau de poste | §5.3, §7 |
| Sauvegarde | dans [economie.md](economie.md#sauvegarde) | Persistance de l'état de partie | — |

## Dépendances

Une flèche `A → B` veut dire « A utilise B ». Pas de cycle : quand B doit réagir à A, B écoute un événement de A.

```
                 ┌────────────┐
                 │   Monde    │  horloge, météo, carte
                 └────────────┘
                   ▲   ▲   ▲
        ┌──────────┘   │   └──────────┐
  ┌──────────┐   ┌──────────┐   ┌──────────┐
  │  Trajets │──▶│   Van    │◀──│Réparation│
  └──────────┘   └──────────┘   └──────────┘
        ▲              ▲              ▲
        │        ┌──────────┐         │
        └────────│ Missions │─────────┘
                 └──────────┘
                       │
                       ▼
                 ┌──────────┐
                 │ Économie │
                 └──────────┘
```

- **Missions** est le chef d'orchestre : il demande à **Trajets** une estimation pour calculer un délai, ouvre une **Réparation** à l'arrivée, et rapporte le résultat à **Économie**.
- **Réparation** consomme des pièces dans le chargement du **Van**.
- **Trajets** lit la configuration du **Van** (pneus, châssis) et l'état du **Monde** (nuit, tempête).
- L'**IA du van** n'est une dépendance de personne : elle écoute les événements de tous les systèmes et commente.

## Où vit chaque chose dans Unreal

| Besoin | Outil Unreal | Exemple |
| --- | --- | --- |
| État global de la partie, qui survit aux cartes | `UGameInstanceSubsystem` | `UEconomySubsystem` |
| État lié à la carte chargée | `UWorldSubsystem` | `UWorldClockSubsystem`, `UMissionSubsystem` |
| Comportement attaché à un acteur | `UActorComponent` | `UVanCargoComponent` |
| Règles pures | struct / classe `F...` | `FCircuitModel`, `FRouteEstimator` |
| Réglages | DataTable importée de `Data/` | `DT_Parts`, `DT_FaultTypes` |
| Identifiants | Gameplay Tags | `Terrain.Salt.Soft` |

## Prototype minimal

Le premier jalon (question 6 du GDD) valide la boucle complète avec le strict minimum : une parabole, un van conduisible, un trajet avec deux itinéraires, un puzzle électrique, une mission reçue par radio avec un délai. Voir [roadmap.md](../roadmap.md).
