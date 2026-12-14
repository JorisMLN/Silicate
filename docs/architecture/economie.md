# Système Économie, et sauvegarde

Argent, réputation, approvisionnement. Conception : [game-design.md §5.3 et §7](../game-design.md).

## Responsabilités

- **Argent** du joueur (sous-traitant : il paie son van et ses pièces).
- **Réputation** auprès de la compagnie : elle fait la rentabilité (rémunération des missions), jamais la survie.
- **Bureau de la compagnie** : commande de pièces avec un délai de livraison.
- **Bureau de poste** : livraison des achats personnels, quêtes annexes, robot tenancier.

## Classes prévues

| Classe | Type | Rôle |
| --- | --- | --- |
| `UEconomySubsystem` | `UGameInstanceSubsystem` | Argent, réputation, historique. Écoute les résultats de missions |
| `FReputationModel` | struct | Règles de réputation et de rémunération. Pur, testé |
| `UOrderSubsystem` | `UWorldSubsystem` | Commandes en cours, livraison à l'échéance (lit l'horloge du Monde) |
| `AStorefront` | Acteur | Bureau de la compagnie et bureau de poste : points d'interaction |

## Données

- `Data/Economy/Reputation.json` : barèmes (gain par mission à temps, perte par retard, effet sur la rémunération).
- Les prix et délais des pièces sont dans `Data/Van/Parts.json`.

## Sauvegarde

- `USilicateSaveGame` (`USaveGame`) contient l'état de chaque système, sous forme de structs.
- **[Décidé]** Chaque système sait sérialiser son modèle (`FMissionInstance`, `FCargoModel`, `FVanLoadout`...) : c'est un bénéfice direct de la séparation modèle / représentation.
- **[Ouvert]** Sauvegarde libre, automatique, ou seulement au bureau.

## Points ouverts

- **[Ouvert]** Barèmes et durées exactes (GDD §7 : « à décider plus tard »).
- **[Ouvert]** Personnalité du robot du bureau de poste (GDD §8).
