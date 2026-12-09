Projet Pokémon en C

Jeu de créatures au tour par tour, inspiré de Pokémon, en mode console, écrit en langage C.

Groupe : Elia Bouaziz-Ermann, Ilhan, Duncan

---

1. Lancer le projet

Dépendances

- Linux (testé sous Ubuntu 64 bits, également possible sous Windows avec WSL)
- gcc et make
- Aucune bibliothèque externe : seulement la bibliothèque standard du C

Compilation et lancement

git clone https://github.com/ebouazizermann/ProjetPokemonC.git
cd ProjetPokemonC
make
./executable


Le projet compile avec -Wall -Wextra -Werror -ansi, sans aucun warning.
make clean supprime les fichiers objets et l'exécutable.

Commandes en jeu

Touche : Action 

- z q s d : Se déplacer (haut, gauche, bas, droite) 
- e : Voir son Pokémon principal 
- c : Ouvrir le PC de stockage 
- p : Quitter la partie 

Légende de la carte

Case : Signification

- @ : Le joueur 
- . : Sol 
- '#' : Mur (infranchissable) 
- H : Hautes herbes : 30 % de chances de rencontrer un Pokémon sauvage |
- S : Centre de soin : soigne toute l'équipe (PV et PP) |
- P : PC : ouvre le stockage 
- B : Barrière gardée : il faut un Pokémon de niveau 3 pour passer |
- F : Forêt : 40 % de chances de rencontrer un Pokémon plus fort (niveau 4) |

---

2. Fonctionnalités

- Choix d'un starter : Salamèche (Feu), Carapuce (Eau) ou Bulbizarre (Plante).
- Déplacement sur une carte : en console, avec murs, herbes, soin, PC, barrière et forêt.
- Combats au tour par tour : contre des Pokémon sauvages : attaquer, changer de Pokémon, lancer une Pokéball, fuir. Le plus rapide attaque en premier.
- Types et efficacité : Normal, Feu, Eau, Plante, Électrik, avec multiplicateurs ×2 / ×0,5.
- Capacités physiques, spéciales et de statut : avec PP, précision, et des effets (soin, boost d'attaque, baisse de défense ou de précision).
- Système de crans : de statistiques (de −6 à +6), comme dans les jeux Pokémon.
- Capture : la probabilité augmente quand le Pokémon sauvage a peu de PV.
- Équipe de 8 Pokémon et PC de stockage dynamique : si l'équipe est pleine, le Pokémon capturé va dans le PC. On peut déposer et reprendre des Pokémon.
- Expérience et niveaux : gain d'XP après une victoire, montée de niveau avec hausse des statistiques, apprentissage d'une nouvelle capacité au niveau 3.
- Zones à accès conditionnel : la forêt n'est accessible qu'avec un Pokémon de niveau 3 ou plus.
- Éditeur de terrain : placer des éléments, remplir des zones, sauvegarder et charger une carte dans un fichier.

---

3. Organisation du code


ProjetPokemonC/
├── Makefile
├── include/        (fichiers .h : types et prototypes)
└── src/            (fichiers .c : implémentation)


| Module | Fichiers | Rôle |
| Pokémon | pokemon.h/.c | Structure Pokemon, création, dégâts, KO, crans de statistiques |
| Capacités | capacite.h/.c | Structure Capacite, types, efficacité, calcul des dégâts, effets de statut |
| Combat | combat.h/.c | Boucle de combat, ordre des tours, capture, fuite, changement de Pokémon |
| Carte | carte.h/.c | Structure Carte, affichage, éditeur, sauvegarde et chargement (fopen, fprintf, fscanf) |
| Interface | interface.h/.c | Structure Dresseur, menu principal, boucle de jeu, affichage |
| Progression | progression.h/.c | XP, courbes de niveau, montée de niveau, apprentissage de capacités |
| Stockage | stockage.h/.c | PC de stockage dynamique (malloc / realloc / free), transferts équipe <-> PC |
| Événements | evenement.h/.c | Conditions d'accès aux cases, événements déclenchés sur la carte, zone de la forêt |
| Main | main.c | Point d'entrée : initialise l'aléatoire et lance le menu |

Éléments du langage C utilisés

- Découpage en modules : un couple .h / .c par fonctionnalité, avec des gardes d'inclusion (#ifndef), et un Makefile qui gère les dépendances entre fichiers.
- Types structurés : Pokemon, Capacite, Carte, Dresseur, Stockage.
- Énumérations : TypeElement, CategorieCapacite, EffetStatut.
- Pointeurs de fonctions : typedef int (*CourbeXP)(int niveau);. La fonction de gain d'XP reçoit la courbe de progression en paramètre (courbe_rapide ou courbe_moyenne), ce qui permet d'ajouter une nouvelle courbe sans modifier le reste du code.
- Allocation dynamique : le PC est un tableau dynamique qui double de taille avec realloc quand il est plein (4, 8, 16…). Les ajouts restent rapides même avec beaucoup de Pokémon, et la mémoire est libérée avec free en fin de partie. 
- Fichiers : sauvegarde et chargement des cartes.
- Robustesse des saisies : chaque scanf est vérifié, et une saisie invalide est ignorée au lieu de faire planter le programme.

---

4. Organisation du groupe

Nous avons établi une roadmap au début du projet, avec des modules répartis entre les membres et des échéances par étape.

Module | Responsable

1  Système de créatures (structures, statistiques, types) | Elia 
2  Système de capacités (attaques, effets, types) | Ilhan 
3  Gestion de l'équipe et stockage dynamique | Duncan 
4  Apprentissage et progression (XP, niveaux) | Duncan 
5  Éditeur de terrain (Modding) | Ilhan 
6  Événements et zones de la carte | Duncan 
7  Moteur de combat | Elia 
8  Interface et boucle de jeu (CLI) | Ilhan 
9  Tests, robustesse et relecture | Tous 

---

5. Contributions individuelles

Elia

Modules réalisés : 1 (système de créatures et statistiques) et 7 (moteur de combat), ainsi que la mise en place initiale du Makefile et de la structure modulaire du projet.

- Système de créatures et crans de statistiques (module 1) : j'ai conçu la structure Pokemon (statistiques permanentes, PV, liste de 4 capacités, niveau, XP) et implémenté les fonctions de base (pokemon_creer, pokemon_subir_degats, pokemon_est_ko). Pour gérer les bonus et malus temporaires en combat (attaque, défense, précision) sans utiliser de nombres flottants, j'ai implémenté un système de crans de -6 à +6 calculé en arithmétique entière (pokemon_stat_effective), réinitialisé automatiquement au début et à la fin de chaque combat (pokemon_reinitialiser_crans).
- Moteur de combat (module 7) : j'ai développé la boucle complète de combat au tour par tour (combat_lancer_sauvage). À chaque tour, l'ordre d'action est déterminé dynamiquement selon la statistique de vitesse des deux combattants. Le joueur peut attaquer, changer de Pokémon (y compris un changement forcé en cas de KO s'il reste un allié valide), tenter une capture (avec une probabilité proportionnelle aux PV restants de l'adversaire, redirigeant vers le PC si l'équipe de 8 est pleine) ou fuir.

Difficultés :
- Compilation stricte et dépendances : apprivoiser la syntaxe des Makefile avec des sous-dossiers (src/, include/) et résoudre les inclusions croisées entre pokemon.h et capacite.h (résolues grâce à une déclaration anticipée typedef struct Pokemon Pokemon;). Respecter la norme -ansi -Werror a également demandé de la rigueur (déclaration des variables en début de bloc).
- Synchronisation Git : prendre en main Git et GitHub en cours de projet (clonage, gestion des dépôts locaux, synchronisation avec les avancées du groupe).

Lien avec la formation : ce projet m'a permis de mettre directement en pratique les notions vues EN COURS : la programmation modulaire (séparation .h/.c, compilation séparée via Makefile), la manipulation de pointeurs sur structures pour modifier l'état des combattants en temps réel, et le travail collaboratif avec Git.

Ilhan

Modules réalisés : 2 (capacités), 5 (éditeur de terrain), 8 (interface et boucle de jeu CLI), ainsi que le point d'entrée main.c.

Capacités et types (module 2) : mise en place des enum (TypeElement, CategorieCapacite, EffetStatut), de la table des efficacités élémentaires (×2, ×0,5, ×1), de la gestion des PP et du calcul des dégâts physiques, spéciaux et de statut via des pointeurs (Capacite, Pokemon) pour modifier directement les créatures en mémoire.

Éditeur de terrain (module 5) : modélisation de la structure Carte autour d'un tableau 2D (char grille[20][40]), création d'un éditeur console interactif (placement case par case ou par zone rectangulaire), gestion de l'unicité du point de départ D, et persistance sur disque en fichiers texte (fopen, fprintf, fscanf, fputc, fgetc).

Interface et boucle de jeu (module 8) : création de la structure Dresseur, du menu principal, du choix du starter et de la navigation clavier (z/q/s/d) avec collisions prédictives. Le symbole du joueur (@) est affiché dynamiquement lors du rendu console sans écraser la case sous-jacente dans carte.grille.

Difficultés : gérer l'inversion entre les coordonnées (x, y) et l'indexation matricielle grille[y][x] en C, éviter les boucles infinies et décalages de tampon clavier avec scanf, respecter strictement les règles de la norme -ansi -Werror, et prendre en main les branches et Pull Requests sur Git/GitHub.

Lien avec la formation : ce projet m'a permis d'appliquer concrètement les pointeurs, les structures imbriquées, les tableaux 2D, les entrées/sorties sur fichiers et l'architecture modulaire avec Makefile, tout en découvrant le travail collaboratif sur un dépôt commun.

Duncan

Modules réalisés : 3 (stockage), 4 (progression), 6 (événements et zones), ainsi que la correction des saisies pour compiler sans warning sous Ubuntu.

- Progression (module 4) : après chaque victoire, le Pokémon gagne de l'XP selon le niveau de l'adversaire. Une boucle while le fait monter d'un ou plusieurs niveaux tant que son XP dépasse le seuil donné par la courbe (par exemple niveau³). J'ai choisi un pointeur de fonction pour la courbe, afin de pouvoir en changer facilement.
- Stockage (module 3) : le PC est un tableau dynamique (Stockage : pointeur, nombre d'éléments, capacité). Quand il est plein, sa capacité double avec realloc, ce qui évite de réallouer à chaque ajout. Les transferts vérifient qu'on garde au moins un Pokémon dans l'équipe et qu'on ne dépasse pas 8.
- Événements et zones (module 6) : j'ai séparé la question « peut-on aller sur cette case ? » (evenement_peut_entrer) de « que se passe-t-il sur cette case ? » (evenement_declencher). La barrière n'est franchissable qu'avec un Pokémon de niveau 3, ce qui relie la progression à l'exploration de la carte.

Difficultés : découvrir git et GitHub en cours de projet, comprendre l'allocation dynamique, et faire compiler le projet sans warning avec -Werror sous Ubuntu (les valeurs de retour de scanf devaient être vérifiées).

Lien avec la formation : ce projet m'a fait utiliser concrètement les structures, les pointeurs, les pointeurs de fonctions et malloc vus en cours, ainsi que la compilation séparée avec un Makefile.

---