# Feuille de route

Jalons proposés. Chaque jalon se découpe en PR courtes, un système à la fois.

## J0 : initialisation (fait)

Documents de conception et de lore, architecture, conventions, squelette Unreal compilable, Git LFS.

## J1 : prototype de la boucle

But : valider la boucle complète avec le minimum (GDD §10, question 6). Tout est provisoire : formes simples, pas d'art final.

1. **Monde** : horloge et jour/nuit (`UWorldClockSubsystem`), une carte de test plate en sel avec une zone de sel mou.
2. **Van** : `AVanPawn` conduisible, carburant et batterie, chargement simple.
3. **Réparation** : `FCircuitModel` avec ses tests, une panne (fusible grillé derrière un contacteur), multimètre minimal.
4. **Trajets** : deux itinéraires (court par le sel mou, long par le sel dur), `FRouteEstimator` avec ses tests.
5. **Missions** : une annonce radio avec indice, un délai calculé, résultat à temps ou en retard.
6. **Boucle** : bureau → chargement → trajet → réparation → retour, jouable de bout en bout.

## J2 et après (à préciser)

Planning de plusieurs missions et cascades, économie et réputation, améliorations du van, IA de bord, météo, mécanique, art.
