# Système Missions : radio, planning, urgence

Le cœur anti-FedEx : les pannes arrivent par la radio, à tout moment, et le joueur gère un planning. Conception : [game-design.md §7](../game-design.md).

## Responsabilités

- Générer les pannes et les **annoncer par la radio**, à tout moment.
- Tenir le **planning** : plusieurs missions en cours, l'ordre est choisi par le joueur.
- Gérer l'**urgence** et le **compte à rebours** de chaque mission.
- Déclencher les **cascades** : une panne critique peut en provoquer d'autres.
- Rapporter les résultats (à temps, en retard, prise par un autre) à l'**Économie**.

## Cycle de vie d'une mission

```
Announced ──accepter──▶ Accepted ──arrivée sur place──▶ InRepair ──réparée──▶ Completed
    │                      │                               │
    │ refuser / ignorer    │ délai dépassé                 │ délai dépassé
    ▼                      ▼                               ▼
 Declined             (reste Accepted, marquée Late)   (idem, marquée Late)
```

- **[Décidé]** Arriver en retard n'est jamais un game over : la mission reste faisable, mais elle est marquée en retard et rapporte moins.
- **[Ouvert]** Ce que devient une mission refusée (prise par un autre technicien, ou premier arrivé premier servi). Les deux pistes du GDD restent possibles : l'état `Declined` est neutre et l'issue est un réglage.

## Classes prévues

| Classe | Type | Rôle |
| --- | --- | --- |
| `UMissionSubsystem` | `UWorldSubsystem` | Liste des missions, génération, planning, cascades. Événements `OnMissionAnnounced`, `OnMissionStateChanged`, `OnMissionLate` |
| `FMissionInstance` | struct | Une mission en cours : panne, parabole, urgence, échéance, état. Pur |
| `FMissionScheduler` | classe pure | Règles : quand générer une panne, calcul du délai, propagation des cascades. Pur, testé |
| `URadioSubsystem` | `UWorldSubsystem` | File de messages radio, priorité, interruption ; joue la voix et l'affichage |
| `FRadioMessage` | struct | Émetteur, texte (`FText`), indice éventuel, mission liée |

## Le délai

- **[Décidé]** Le délai est calculé à partir de la position du joueur au moment de l'annonce : `échéance = maintenant + temps de trajet estimé + marge`. Exemple du GDD : 20 minutes de trajet pour 23 accordées.
- Le temps de trajet vient de `FRouteEstimator` (voir [trajets.md](trajets.md)), avec la configuration actuelle du van et la météo.
- La marge dépend de l'urgence (`Mission.Urgency.*`) et se règle dans `Data/Missions/Urgency.json`.

## Les cascades

- Le graphe de dépendances entre paraboles vient de `USectorRegistry` (voir [monde.md](monde.md)).
- Quand une mission critique dépasse un seuil de temps, `FMissionScheduler` crée les missions dépendantes avec leur propre timer.
- **[Ouvert]** Ce qui déclenche concrètement une cascade et comment la rendre lisible (GDD §10, question 3).

## L'indice radio et la préparation

- **[Décidé]** L'ordre de mission est incomplet : un indice est à interpréter pour deviner les pièces à charger.
- Chaque `FFaultDefinition` (voir [reparation.md](reparation.md)) porte ses indices radio et ses pièces probables. La mission n'expose que l'indice, jamais la liste.

## Données

- `Data/Missions/Urgency.json` : niveaux d'urgence, marge de délai, récompense, pénalité de retard.
- `Data/Missions/RadioLines.json` : textes radio par type de message.
- Les pannes elles-mêmes sont dans `Data/Repair/Faults.json`.

## Points ouverts

- **[Ouvert]** Plusieurs urgences simultanées : limite, file d'attente, ou chaos assumé (GDD §10, question 4).
- **[Ouvert]** Ton de la voix radio : froide et procédurale, ou plus humaine (GDD §8).
- **[Ouvert]** Quêtes annexes du bureau de poste : même système que les missions avec une urgence `Maintenance`, ou système à part.
