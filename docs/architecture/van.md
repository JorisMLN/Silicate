# Système Van

Le van est à la fois véhicule, base mobile, atelier et personnage (son IA). Conception : [game-design.md §5](../game-design.md).

## Responsabilités

- **Conduite** physique, dépendante de la configuration du van et du terrain.
- **Ressources** : carburant, batterie, usure.
- **Chargement** : inventaire limité de pièces et consommables, préparé avant chaque départ.
- **Améliorations** : pneus, châssis, renforts, tourelle, qui modifient conduite et capacités.
- **IA de bord** : dialogue, état du van, conseils, indices sur les pannes.

## Classes prévues

| Classe | Type | Rôle |
| --- | --- | --- |
| `AVanPawn` | `AWheeledVehiclePawn` (Chaos Vehicles) | Le van conduisible. Porte les composants ci-dessous |
| `UVanResourcesComponent` | Composant | Carburant, batterie, usure. Consommation selon vitesse, terrain, météo |
| `UVanCargoComponent` | Composant | Chargement : ajout, retrait, consommation de pièces. Événement `OnCargoChanged` |
| `FCargoModel` | struct | Règles du chargement (capacité, poids, volume). Pur, testé |
| `UVanLoadoutComponent` | Composant | Améliorations installées ; calcule le profil de conduite résultant |
| `FVanLoadout` | struct | Liste des améliorations et leurs effets cumulés. Pur, testé |
| `UVanAIComponent` | Composant | IA de bord : écoute les événements des autres systèmes et choisit une réplique |

## Données

- `Data/Van/Parts.json` : pièces et consommables (fil rouge, fusible 10 A, contacteur...), poids, volume, prix, délai de commande.
- `Data/Van/Upgrades.json` : améliorations, prix, effets (adhérence par terrain, consommation, capacité de chargement).
- `Data/Van/AILines.json` : répliques de l'IA par événement et par niveau de familiarité (froide au début, plus d'humour ensuite).

## Conduite et terrain

La conduite passe par Chaos Vehicles. Le terrain est porté par des **matériaux physiques** (`PM_SaltHard`, `PM_SaltSoft`, `PM_Sand`, `PM_Rock`), chacun associé à un tag `Terrain.*`. Le profil de conduite du van (venu de `FVanLoadout`) donne, pour chaque terrain, un multiplicateur d'adhérence, de résistance et de consommation. Le même profil sert à l'estimation des trajets : voir [trajets.md](trajets.md).

## L'IA du van

- **[Décidé]** Personnage à part entière, froid et technique au début, puis avec plus d'humour. L'humour donne des indications.
- **[Piste]** Architecture par événements : chaque système émet ses événements, `UVanAIComponent` les écoute, choisit une réplique dans `AILines.json` selon le contexte et un compteur de familiarité. Pas de génération de texte à la volée.
- **[Ouvert]** Ce qu'elle peut faire seule et ses limites (GDD §5.5). Elle ne résout jamais un puzzle à la place du joueur.

## Points ouverts

- **[Ouvert]** Rôle exact de la tourelle (GDD §9).
- **[Ouvert]** Le van est-il conduit en vue intérieure, extérieure, ou les deux.
- **[Ouvert]** Inventaire à la grille (forme des pièces) ou simple capacité poids/volume.
