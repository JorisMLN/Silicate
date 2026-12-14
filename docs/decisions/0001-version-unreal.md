# 0001 : Unreal Engine 5.8

**Statut :** accepté, décembre 2026.

## Contexte

En décembre 2026, la 5.8 est à son quatrième correctif (5.8.4) et la 5.9 vient de sortir sans correctif. Le projet n'a pas encore de contenu.

## Décision

Démarrer sur **Unreal Engine 5.8** (dernier correctif disponible).

## Conséquences

- `EngineAssociation` vaut `"5.8"` dans `Silicate.uproject`.
- Passer à 5.9 quand elle aura reçu un ou deux correctifs : tant que le projet est petit, une montée de version mineure coûte peu. La faire dans une PR dédiée.
