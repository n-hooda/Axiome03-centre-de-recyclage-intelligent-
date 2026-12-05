# Axiome03-centre-de-recyclage-intelligent-
# Gestion d'un centre de recyclage intelligent

Projet de programmation C — École Nationale des Sciences de l'Informatique (ENSI) — Dr. Rihab Said

## Membres du groupe Axiome 03

| Nom | Modules réalisés |
| [Nour Elhoucda Manai] | [tri, file des lots, expédition, orientation des déchets(arbre de décision)] |
| [Maram Jaballi] | [ types de déchets, gestion des apports] |
| [Mariem Kharrat] | [traçabilité, statistiques] |

## Description

Application console en langage C qui suit le **parcours des déchets** d'un centre de recyclage, de leur réception jusqu'à leur traitement ou leur valorisation :

```
Type de déchet ──► Apport (réception) ──► Tri ──┬─► Lot (file de priorité) ──► Traitement ──► Expédition (camion)
                                                 └─► Partie rejetée ──► Orientation (arbre de décision)

Traçabilité (journal) et statistiques suivent l'ensemble du parcours.
```

## Fonctionnalités

### Modules obligatoires

| Module | Rôle | Structure de données | Fichiers |
| 1**Types de déchets** | Ajouter, modifier, afficher, archiver ou supprimer un type (code, nom, danger, capacité, prix de valorisation, durée de recyclage). Alertes de capacité à 80 %. | Liste chaînée | `types_dechets.c/.h`, `types.txt` |

| 2**Apports** | Enregistrer une livraison de déchets (par identifiant ou par code), contrôler la capacité du type, mettre à jour le stock. | Liste chaînée | `gestion_apports.c/.h`, `apports.txt` |

| 3**Tri** | Séparer la partie valable de la partie rejetée d'un apport. La partie valable devient un lot dont la priorité dépend du type (déchet dangereux = urgent). Historique des tris. | Liste chaînée (fiches de tri) | `tri.c/.h`, `historique_tri.txt` |

| 4**File des lots** | Lots en attente de traitement, **deux niveaux de priorité** : le lot urgent passe toujours avant le lot normal ; à priorité égale, premier arrivé, premier traité. | Tableau de 2 files (tête et queue) + liste chaînée des lots traités | `file_lots.c/.h` |

| 5**Statistiques** | Pourcentages de déchets recyclés, rejetés, triés, dangereux, par matière. Rapport écrit dans `stat.txt`. | Tableau de structures | `statistiques.c/.h`, `stat.txt` |

### Modules complémentaires

**1. Expédition des matières (pile)**

- *Besoin* : aucun module obligatoire ne gère la sortie des matières traitées du centre, ni leur valeur financière.
- *Fonctionnalités* : charger un camion colis par colis (contrôle du stock traité disponible et de la capacité maximale de 1000 kg), annuler le dernier chargement, afficher le chargement, faire partir le camion, calculer les recettes (quantité × prix de valorisation du type), consulter l'historique des expéditions.
- *Structure choisie* : une **pile** (`colis_dechet`). Le dernier colis chargé est le premier déchargé, comme dans un camion, et l'annulation du dernier chargement est naturelle. Les expéditions sont gardées dans une liste chaînée.
- *Sous-programmes principaux* : `empiler_colis`, `depiler_colis`, `colis_sommet`, `charger_colis_dans_camion`, `retirer_colis`, `depart_colis`, `quantite_disponible`, `total_prix`.

**2. Orientation des déchets (arbre binaire de décision)**

- *Besoin* : savoir où va chaque déchet (recyclage, compostage, valorisation énergétique, filière dangereuse, élimination), en particulier la partie rejetée par le tri.
- *Fonctionnalités* : poser une suite de questions oui/non jusqu'à une filière, enregistrer la quantité orientée, afficher le bilan par filière, dessiner l'arbre, donner sa hauteur et son nombre de filières.
- *Structure choisie* : un **arbre binaire** (`Noeud_decision`) : chaque nœud interne est une question, chaque feuille une filière. Les questions sont des données, pas du code : on peut modifier le processus sans réécrire la logique.
- *Sous-programmes principaux* : `creer_Arbre_Decision`, `orienter_Dechet` (descente par boucle), `afficherBilanFilieres` et `afficherArbreDecision` (parcours préfixe), `hauteurArbreDecision`, `nombreFilieres` (récursifs), `libererArbreDecision` (parcours postfixe : on libère les fils avant le parent).

**3. Traçabilité (journal dans un fichier)**

- *Besoin* : garder une trace durable de ce qui arrive aux déchets.
- *Fonctionnalités* : à chaque tri, une ligne `TRIE` pour la partie valable et une ligne `REJETE` pour la partie rejetée sont ajoutées à `tracabilite.txt` ; affichage du journal complet ; affichage et comptage des déchets rejetés.
- *Structure choisie* : un **fichier texte** au format `champs séparés par des points-virgules`, en ajout, relu ligne par ligne.


Chaque module est formé d'un `.h` (le contrat : structures et fonctions que les autres peuvent appeler) et d'un `.c` (l'implémentation).


## Compilation et exécution

### Exécution rapide sous Windows (console CMD directe)
1. Placer `lancer.bat` et `programme.exe` dans le même dossier que les fichiers sources du projet.
2. Double-cliquer sur **`lancer.bat`** depuis l'Explorateur de fichiers Windows (ne pas l'ouvrir dans VS Code).
3. La fenêtre console (CMD) s'ouvre directement sur le dossier du projet (`%~dp0`) et lance `programme.exe`. À la fin de l'exécution, `pause` garde la fenêtre ouverte jusqu'à l'appui sur une touche.

### Compilation avec GCC (si besoin de recompiler)
Depuis un terminal ouvert dans le dossier du projet :
```bash
gcc *.c -o programme.exe


## Exemple d'utilisation

1. **Types de déchets** : créer par exemple `PLAST` (non dangereux) et `PILE` (dangereux).
2. **Apports** : enregistrer 40 kg de plastique et 10 kg de piles.
3. **Tri** : trier chaque apport en indiquant la quantité rejetée. Les piles deviennent un lot de priorité 2, le plastique un lot de priorité 1.
4. **File des lots** : afficher la file, puis traiter les lots (les piles d'abord).
5. **Expédition** : charger les quantités traitées dans le camion, puis le faire partir pour obtenir les recettes.
6. **Orientation** : orienter la partie rejetée vers sa filière.
7. **Traçabilité et statistiques** : consulter le journal, puis générer le rapport complet dans `stat.txt`.



## Choix de conception et limites

- **Priorité des lots** : le champ `danger` du type donne la priorité du lot (dangereux = 2, sinon 1). Si des lots urgents arrivent sans cesse, les lots de priorité 1 peuvent attendre longtemps.
- **Stock d'un type** : il augmente à chaque apport et diminue quand le camion part. La partie rejetée n'est pas déduite du stock.
- **Sauvegarde** : les types et les apports sont sauvegardés à la sortie du programme et rechargés au lancement. La file des lots, les lots traités, l'historique des expéditions et celui des tris ne sont pas rechargés : le tri, le traitement et l'expédition doivent se faire dans la même session.
- **Traçabilité** : le journal contient les étapes de tri (`TRIE` et `REJETE`) ; le traitement et l'expédition n'y sont pas encore enregistrés.
- **Arbre de décision** : défini dans le code (`creer_Arbre_Decision`), il n'est pas modifiable pendant l'exécution.
- **Saisies** : une lettre tapée à la place d'un nombre peut bloquer un menu.
- **Monnaie** : les prix et les recettes sont en dinars tunisiens (DT).
