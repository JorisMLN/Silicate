# Données de jeu (texte)

Sources texte des DataTables du jeu : pannes, pièces, améliorations, barèmes. Un fichier par table, rangé par système :

```
Data/<Système>/<Nom>.json   ↔   Content/Silicate/Data/DT_<Nom>
```

Chaque fichier correspond à une struct `F...Row` dans `Source/Silicate/`. Les agents modifient ces fichiers ; l'éditeur les réimporte (réimport automatique activé dans `Config/DefaultEditor.ini`). Voir [docs/conventions.md](../docs/conventions.md#données-data).

Vide pour l'instant : les premières tables arrivent avec le prototype (J1).
