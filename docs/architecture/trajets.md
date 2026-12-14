# Système Trajets

Le trajet est une décision de gestion, pas un simple transport. Conception : [game-design.md §6](../game-design.md).

## Responsabilités

- Décrire les **terrains** et leur effet sur le van.
- Décrire le **réseau d'itinéraires** entre lieux (bureau, paraboles), avec leurs compromis.
- **Estimer** le temps et la consommation d'un trajet selon le van, l'heure et la météo. C'est ce qui sert à calculer le délai des missions et à conseiller le joueur.

La conduite elle-même est dans le système [Van](van.md).

## Terrains

- **[Décidé]** Chaque terrain est un matériau physique Unreal lié à un tag `Terrain.*` (`Salt.Hard`, `Salt.Soft`, `Sand`, `Rock`).
- `Data/Travel/Terrains.json` donne, par terrain, la vitesse de référence, la consommation, le risque d'enlisement.
- Les améliorations du van modifient ces valeurs (voir `Upgrades.json`). Exemple du GDD : un van équipé pour le sable et le sel mous les traverse vite, au prix d'autres compromis.

## Réseau d'itinéraires

- **[Piste]** Un graphe léger, posé à la main sur la carte : des points de passage (`ARouteWaypoint`) reliés par des segments. Chaque segment connaît sa longueur et la répartition de ses terrains (calculée une fois dans l'éditeur en échantillonnant le sol).
- Le joueur reste libre de conduire où il veut : le graphe sert à l'estimation et aux conseils, pas à contraindre la route.

## L'estimateur

`FRouteEstimator`, classe pure, testée :

- Entrées : graphe d'itinéraires, départ, arrivée, profil du van (`FVanLoadout`), conditions (nuit, tempête).
- Sortie : les meilleurs itinéraires avec, pour chacun, temps estimé, carburant, batterie, risque.
- Utilisé par **Missions** (délai), par l'**IA du van** (« par le sable mou on gagne 4 km, mais on va s'enliser ») et par l'interface de carte.

## Classes prévues

| Classe | Type | Rôle |
| --- | --- | --- |
| `ARouteWaypoint` | Acteur (éditeur) | Point du réseau, relié à ses voisins |
| `URouteNetworkSubsystem` | `UWorldSubsystem` | Construit le graphe à partir des points posés dans la carte |
| `FRouteGraph` | struct | Le graphe lui-même. Pur |
| `FRouteEstimator` | classe pure | Recherche d'itinéraires et estimation. Pur, testé |
| `FTerrainProfile` | struct (ligne de DataTable) | Effets d'un terrain |

## Points ouverts

- **[Ouvert]** Le joueur sent-il qu'un trajet est serré par la conduite elle-même (sable mou, nuit, batterie) ou par un simple chrono (GDD §6) ? L'architecture permet les deux : l'estimateur donne une prévision, la conduite réelle peut s'en écarter.
- **[Ouvert]** Dangers hors du désert pendant le trajet (GDD §9).
