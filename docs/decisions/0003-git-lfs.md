# 0003 : assets binaires dans Git LFS

**Statut :** accepté, décembre 2026.

## Contexte

Les assets Unreal (`.uasset`, `.umap`) et les sources d'art (FBX, sons, textures) sont lourds et binaires. Dans Git classique, chaque version s'accumule dans l'historique pour toujours.

## Décision

- Les types binaires sont suivis par **Git LFS** (liste dans `.gitattributes`).
- `.uasset` et `.umap` sont marqués `lockable` : verrouiller une carte avant un long travail dessus (`git lfs lock`).
- Les images de `docs/` restent hors LFS pour rester visibles directement sur GitHub.

## Conséquences

- Installer Git LFS sur chaque machine : `git lfs install` (une fois).
- Le stockage LFS gratuit de GitHub est limité (de l'ordre de 1 Go de stockage et de bande passante par mois au moment de la décision). Surveiller l'usage dans les réglages GitHub ; prévoir un pack de données ou un autre hébergement quand le contenu grossira.
