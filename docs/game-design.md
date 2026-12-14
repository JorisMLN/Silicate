# Silicate : document de conception

Nom de code du projet (provisoire). Jeu solo sous Unreal Engine, développé par une seule personne (pas de designer ni de modeleur 3D : les choix de conception tiennent compte de cette contrainte).

Légende : **[Décidé]** = acquis, **[Piste]** = direction privilégiée mais pas tranchée, **[Ouvert]** = à décider.

## 1. Vision

Sur Leris IV, planète relais de communication, on incarne un technicien transhumain, une conscience humaine dans un corps mécanique, sous contrat éternel avec Interstellar Com Corp. Avec son van-atelier, il répare d'immenses radiotélescopes dans un désert de sel. Chaque réparation est un petit puzzle (pas un mini-jeu) qui vulgarise naturellement l'électricité, l'électronique et la mécanique.

### Piliers

1. Puzzles de réparation qui enseignent sans en avoir l'air.
2. Le van comme gameplay à part entière : améliorations, ressources, conduite adaptée au véhicule.
3. Un planning de pannes à urgence variable, qui remplace la logique de quêtes « FedEx ».
4. Une ambiance de solitude : un être éternel, minuscule face à des géants d'acier.

### Boucle de jeu type

Appel radio → préparation (quelles pièces charger ?) → trajet (décisions d'itinéraire, météo, jour/nuit) → diagnostic et réparation (puzzle) → retour, réputation et rentabilité, gestion du stock et des améliorations.

## 2. Univers et lore

Version détaillée : [lore.md](lore.md).

- **[Décidé]** Une autre planète, des centaines d'années après le début des voyages interstellaires.
- **[Décidé]** Leris IV : planète relais de fret et de communication, assez centrale dans la galaxie. Les paraboles servent aux communications spatiales et au trafic de fret.
- **[Décidé]** Transhumanisme : certains humains choisissent l'immortalité en transférant leur conscience dans une puce, installée dans un corps mécanique. En contrepartie, ils travaillent pour l'éternité (ou presque) au bon fonctionnement des voyages et des communications spatiales.
- **[Décidé]** Le joueur incarne l'un d'eux : une conscience humaine qui a vécu comme humain, désormais dans un corps de titane, cuivre, laiton, acier et silicium.
- **[Décidé]** Contrat à durée indéterminée avec Interstellar Com Corp (« la compagnie »). Le joueur est sous-traitant, pas salarié direct : le van lui appartient.
- Cohérence avec la production : les autres techniciens sont aussi des robots, donc aucun visage humain à modéliser.

### Questions ouvertes sur le lore

- **[Ouvert]** Que garde ou que perd le joueur de sa vie humaine (souvenirs, émotions) ? Ton global : mélancolique, humoristique, ou les deux ?
- **[Ouvert]** Le corps du joueur doit-il être entretenu et réparé (puzzle ou ressource) ?
- **[Ouvert]** Que sont les ennemis dans cet univers (pillards, machines détraquées, faune locale) ?

## 3. Direction artistique

Référence : une image montrant un petit camion blanc au pied d'une immense parabole orange, sur un sol blanc, avec une file de paraboles jusqu'à l'horizon.

![Image d'inspiration](references/inspiration-paraboles.png)

- **[Décidé]** Palette réduite : orange rouille, bleu profond, blanc éclatant (sol de sel).
- **[Décidé]** Plans larges : le joueur est toujours minuscule face à l'architecture.
- **[Décidé]** Paraboles alignées jusqu'à l'horizon. Détails : gyrophare sur un mât, escaliers et échelles métalliques.
- **[Décidé]** Le gros bloc orange au pied de la parabole est le pied de la parabole (lieu de réparation), pas une cabane.
- **[Décidé]** Style photoréaliste stylisé. Mise en garde du créateur : la DA seule ne fait pas un bon jeu, le gameplay doit tenir debout par lui-même.

## 4. Puzzles de réparation

- **[Décidé]** Les deux approches à la fois : manipulation concrète (fils, fusibles, contacteurs, engrenages) ET déduction logique (multimètre, remonter à la source de la panne).
- **[Ouvert]** Format précis des puzzles, progression de difficulté, catalogue de pannes. Idée encore très récente.

## 5. Le van

### 5.1 Rôle

- **[Décidé]** Base mobile ET atelier : tout le matériel est dedans.
- **[Décidé]** Inventaire limité : il faut préparer le chargement selon la panne annoncée.

### 5.2 Ressources

- **[Décidé]** Carburant et batterie.
- **[Décidé]** Consommables (contacteurs, fils, fusibles...) : quand il n'y en a plus, il faut en racheter.

### 5.3 Approvisionnement

- **[Décidé]** Un bureau de la compagnie où commander les pièces, avec un délai (vraie gestion de stock : anticiper avant de manquer de fil rouge).
- **[Décidé]** Le joueur étant sous-traitant, il se fait aussi livrer au bureau de poste de la compagnie ce qu'il achète lui-même (pièces pour le van ou autre).

### 5.4 Améliorations et conduite

- **[Décidé]** La conduite et la gestion du van forment un gameplay en soi, pas un simple temps de transport.
- **[Décidé]** Choix d'amélioration : pneus, châssis, renforts, et d'autres pièces. Le joueur conduit ensuite en fonction du van qu'il a construit.
- Exemple : un van équipé pour le sable et le sel mous passe ces zones très vite et gagne du temps, mais c'est un choix assumé (donc aussi un renoncement ailleurs).
- Conséquence : deux vans différents mènent à des itinéraires différents pour la même panne.
- **[Décidé]** Une tourelle est possible et conseillée, mais pas obligatoire.

### 5.5 L'IA du van

- **[Décidé]** Le van embarque une IA avec laquelle on converse : un personnage à part entière, compagnie dans la solitude.
- Elle sert d'interface naturelle : état du van, améliorations conseillées, aide à l'interprétation des indices d'une panne.
- **[Décidé]** Personnalité : froide et technique au début, puis de plus en plus d'humour. Son humour reste un moyen de donner des indications au joueur.
- **[Ouvert]** Ce qu'elle peut faire seule, et ses limites (ne pas résoudre les puzzles à la place du joueur). Lien avec le robot du bureau de poste.

## 6. Trajets

Le trajet est une décision de gestion, pas un simple transport.

### Facteurs

1. Cycle jour/nuit : visibilité, risque, température, énergie disponible.
2. État du van : carburant, batterie, usure, améliorations.
3. Météo : tempêtes (sel, sable, vent) qui ralentissent, bloquent ou imposent un abri.
4. Itinéraire : plusieurs chemins avec compromis. Exemple : le sable mou est plus court en distance mais bien plus long et contraignant en pratique (enlisement, surconsommation, lenteur).

### Contraintes de rythme

- Un trajet ne doit pas durer une heure, mais pas non plus une minute (l'immersion et le charme disparaîtraient).
- **[Ouvert]** Comment le joueur sent-il qu'un trajet est serré : la conduite change-t-elle vraiment le temps (sable mou, nuit, batterie), ou est-ce un simple chrono ?

## 7. Missions, radio et urgence (cœur anti-FedEx)

Risque principal : les quêtes FedEx (aller en A, prendre un colis, l'amener en B, retourner en A...) sont répétitives. Il faut éviter « je passe ma vie à conduire pour lancer un mini-jeu et revenir ».

### Solutions retenues

- **[Décidé]** Les missions principales arrivent TOUJOURS par la radio, à tout moment (pendant la gestion du van, une autre réparation, ou en route).
- **[Décidé]** Le bureau de poste donne des quêtes annexes plus légères.
- **[Décidé]** Le jeu devient de la gestion de planning : plusieurs réparations en cours, et c'est au joueur de décider de l'ordre.
- **[Décidé]** Échelle d'urgence : de la maintenance tranquille et non urgente, jusqu'à la panne critique (plus rien ne répond dans un secteur, il faut y aller absolument).
- **[Décidé]** Préparation avant départ : l'ordre de mission est incomplet, un indice radio est à interpréter pour deviner les pièces à charger. Si on se trompe, on perd du temps ou on improvise sur place.

### Délais et conséquences

- **[Décidé]** Compte à rebours calculé par le jeu à partir de la position du joueur. Exemple : 20 minutes de trajet pour 23 minutes accordées, il faut tout lâcher et foncer.
- **[Décidé]** Arriver en retard n'est jamais un game over : les choses ne sont simplement pas faites à temps.
- **[Décidé]** Réputation auprès de la compagnie : un échec ou un retard pénalise la rentabilité (salaire, revenus), pas la survie.
- **[Décidé]** Réactions en cascade : une panne critique peut en entraîner d'autres (parabole voisine qui en dépend), avec un timer.
- Détails d'implémentation (barèmes, durées exactes) : à décider plus tard.

### Refuser une mission ([Ouvert], deux pistes)

- « Je ne suis pas disponible » : un autre technicien prend la panne.
- Bounty hunting : les pannes tombent et c'est le premier technicien qui la prend. Dans les deux cas, pas de pénalité pour une panne laissée parce qu'on en a pris une autre.
- Question de fond : de vrais dilemmes, ou une liberté sans pénalité ?

## 8. Solitude et personnages

- **[Décidé]** Pas de personnages humains (contrainte de production).
- **[Piste]** Sentiment de solitude : le bureau de poste est tenu par un robot ; seulement deux ou trois bots comme interlocuteurs.
- **[Piste]** Les autres techniciens existent mais ne sont jamais vus (distances cataclysmiques). On les perçoit en creux : voix radio, panne déjà réparée, traces de pneus dans le sel, outil oublié.
- Alternative mise de côté : croiser deux ou trois techniciens au bureau (coûteux : visages, personnages).
- **[Ouvert]** La voix radio : froide et procédurale, ou plus humaine (silences, grésillements) ?
- **[Ouvert]** Personnalité des deux ou trois bots (bureau de poste, radio, IA du van) pour porter l'ambiance.

## 9. Zones et dangers

- **[Décidé]** Zone principale : le désert de sel, entouré de contreforts, voire de montagnes. C'est là que se trouvent les paraboles.
- **[Décidé]** Les contreforts et montagnes abritent des dangers, dont des ennemis.
- **[Décidé]** Zone de base : environ 99 % sûre. Hors du désert : environ 90 % de chances d'avoir des ennuis. Cela donne du poids aux appels « hors désert » (ex. le relais 424) et à la préparation du van.
- **[Ouvert]** Types d'ennemis (créatures, drones, machines, pillards) et rôle exact de la tourelle.
- **[Ouvert]** Nature des dangers hors du désert : combats, pièges naturels, pannes du van ?
- Point d'attention : les ennemis changent le ton du jeu (solitude contemplative contre menace). À doser : dangers rares et marquants plutôt que combats constants.

## 10. Questions ouvertes transverses

1. Quel équilibre entre préparation/déduction avant le départ et gestion/survie pendant la route ?
2. Comment varier les missions pour que chaque panne ait une raison d'être unique ?
3. Qu'est-ce qui déclenche concrètement une cascade, et comment la rendre lisible pour le joueur ?
4. Que se passe-t-il quand plusieurs urgences tombent en même temps ?
5. Y a-t-il une progression (secteur limité au début, puis extension de la carte) ?
6. Quel périmètre de prototype minimal pour valider la boucle (une parabole, un van, un trajet, un puzzle) ?
