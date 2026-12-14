# Système Réparation (puzzles)

Le cœur pédagogique : chaque panne est un petit puzzle qui vulgarise l'électricité, l'électronique et la mécanique. Conception : [game-design.md §4](../game-design.md).

## Principe

- **[Décidé]** Deux approches à la fois : manipulation concrète (fils, fusibles, contacteurs, engrenages) et déduction logique (multimètre, remonter à la source de la panne).
- **[Piste]** Une panne est un **modèle simulé**, pas un script : un circuit (ou un mécanisme) avec ses composants et leurs états. Le joueur mesure, déduit, remplace. La réparation réussit quand la simulation redonne le bon résultat (l'antenne est alimentée, le moteur tourne). Avantages : les puzzles s'enseignent d'eux-mêmes (la physique est cohérente), et un agent peut écrire et tester de nouvelles pannes sans éditeur.

## Le modèle de circuit

`FCircuitModel`, struct pure, testée :

- **Nœuds** : points de connexion (bornes).
- **Composants** entre deux nœuds : source (tension), fil, fusible (calibre), interrupteur ou contacteur (ouvert/fermé), résistance, charge (moteur, lampe, récepteur), diode plus tard.
- **États de panne** : fil coupé, fusible grillé, contacteur collé ou bloqué ouvert, faux contact, composant mort.
- **Résolution** : calcul des tensions et courants (analyse nodale simple, circuits continus pour commencer). Le résultat dit quelles charges sont alimentées et quels fusibles sautent.
- **Mesures** : `MeasureVoltage(A, B)`, `MeasureContinuity(A, B)`, `MeasureResistance(A, B)`. C'est ce que lit le multimètre du joueur.
- **Actions** : remplacer un composant (consomme une pièce du van), reconnecter un fil, actionner un interrupteur.

La mécanique (engrenages, courroies, roulements) suivra le même schéma avec un `FMechanismModel` quand on y viendra.

## Classes prévues

| Classe | Type | Rôle |
| --- | --- | --- |
| `FCircuitModel` | struct | Simulation électrique. Pur, testé |
| `FFaultDefinition` | struct (ligne de DataTable) | Une panne type : circuit de départ, pannes injectées, pièces probables, indice radio |
| `URepairSession` | UObject | Une réparation en cours : modèle, actions du joueur, temps passé, pièces consommées. Événement `OnRepaired` |
| `ARepairStation` | Acteur | Le pied de la parabole : point d'entrée de la réparation, caméra, interactions 3D |
| `UMultimeterComponent` | Composant | L'outil du joueur, relaie les mesures vers le modèle |
| `WBP_` / widgets | Représentation | Vue schématique du circuit si besoin, lecture du multimètre |

## Données

- `Data/Repair/Faults.json` : catalogue des pannes. Chaque panne décrit son circuit en texte (nœuds, composants, pannes injectées), ce qui permet d'en écrire de nouvelles sans éditeur.
- Les pièces de rechange viennent de `Data/Van/Parts.json`.

## Liens avec les autres systèmes

- **Missions** crée la `URepairSession` à partir de la panne de la mission, et écoute `OnRepaired`.
- **Van** fournit les pièces : si la bonne pièce n'est pas dans le chargement, le joueur improvise (contournement) ou repart.
- **IA du van** écoute les mesures et peut commenter (indice), sans donner la solution.

## Points ouverts

- **[Ouvert]** Format exact des puzzles et progression de la difficulté (GDD §4).
- **[Ouvert]** Interaction : en 3D directement sur les pièces, sur un schéma 2D, ou les deux.
- **[Ouvert]** Peut-on improviser une réparation avec une mauvaise pièce, et à quel prix (réparation provisoire qui lâchera plus tard ?).
