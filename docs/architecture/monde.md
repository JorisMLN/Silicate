# Système Monde : horloge, jour/nuit, météo, carte

Socle commun : tout ce qui dépend du temps ou du lieu le lit ici. Conception : [game-design.md §6 et §9](../game-design.md).

## Responsabilités

- Faire avancer le **temps de jeu** et le convertir en heure du jour.
- Piloter le **cycle jour/nuit** (soleil, température, énergie solaire disponible si elle existe).
- Simuler la **météo** : tempêtes de sel, de sable, vent.
- Décrire la **carte** : paraboles, secteurs, zones (désert sûr, contreforts dangereux), bureau de la compagnie.

## Classes prévues

| Classe | Type | Rôle |
| --- | --- | --- |
| `UWorldClockSubsystem` | `UWorldSubsystem` | Temps de jeu, échelle de temps, heure du jour, événements `OnHourChanged`, `OnDayStarted`, `OnNightStarted` |
| `FWorldTime` | struct | Temps de jeu en secondes simulées, conversions jour/heure. Pur, testé |
| `UWeatherSubsystem` | `UWorldSubsystem` | État météo courant et prévu, événements de début et fin de tempête |
| `FWeatherModel` | struct | Génération et évolution des tempêtes à partir d'une graine. Pur, testé |
| `ADish` | Acteur | Une parabole sur la carte : identifiant, secteur, dépendances, état (en service, en panne) |
| `USectorRegistry` | `UWorldSubsystem` | Liste des paraboles et secteurs, graphe des dépendances entre paraboles (pour les cascades) |
| `ASafetyZoneVolume` | Volume | Zone et niveau de danger (désert ~99 % sûr, hors désert ~90 % d'ennuis) |

## Données

- `Data/World/Dishes.json` : paraboles (identifiant comme `Relay424`, secteur, paraboles dont elle dépend).
- `Data/World/WeatherProfiles.json` : fréquence et intensité des tempêtes, modificateurs (visibilité, adhérence, vitesse max).

## Événements émis

`OnHourChanged`, `OnDayStarted`, `OnNightStarted`, `OnStormStarted`, `OnStormEnded`, `OnDishStateChanged`.

## Points ouverts

- **[Ouvert]** Échelle de temps : combien de minutes réelles pour une journée de jeu. Dépend du rythme des trajets (GDD §6, « ni une heure, ni une minute »). Doit rester un réglage.
- **[Ouvert]** Météo scriptée par les missions, aléatoire, ou les deux.
- **[Ouvert]** Taille de la carte et progression par secteurs (GDD §10, question 5).
