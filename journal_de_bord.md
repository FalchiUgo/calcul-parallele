# Journal de bord — Calcul parallèle

**Dernière mise à jour : 7 décembre 2026**  
**Objectif :** développer une référence séquentielle en C, mesurer ses performances et préparer les comparaisons avec les futures versions parallèles.

Ce journal est un document évolutif destiné au dépôt Git et à la préparation du rapport. Les étapes sont numérotées dans leur ordre de réalisation, sans inventer de dates pour les séances antérieures.

**Légende :** ✅ confirmé par les essais communiqués ; 🟠 code proposé, confirmation encore attendue ; ⏳ prévu.

## 1. Sujet et objectifs

Source : `sortie.pdf`, chapitre 4, sections 4.1 et 4.2, pages imprimées 33–36.

Le travail préparatoire demande des implantations séquentielles en C des produits matrice-vecteur, vecteur-matrice et matrice-matrice, avec dimensions paramétrées par macro. Les performances doivent être étudiées selon les options de compilation et les variantes de parcours ou de stockage des matrices.

Le protocole demandé comprend un chauffage des caches, environ mille mesures par jeu de données, la conservation du minimum, environ trente jeux de données et la moyenne des minima. Les exemples du sujet utilisent respectivement `float`, `double` et `uint64_t` pour les trois produits. Nous commençons volontairement avec `int64_t` pour les trois opérations ; les autres types restent à intégrer.

## 2. Programme initial et analyse

Source : `benchmark_matrice_vecteur.c`.

Le programme initial regroupait la génération aléatoire, les algorithmes, les mesures et l'affichage dans un seul fichier. Il utilisait `N=50`, un million de répétitions, des entiers compris entre -100 et 100, les produits matrice-vecteur et matrice-matrice, ainsi que plusieurs instruments de mesure (`clock`, `gettimeofday`, `RDTSC`). Les résultats étaient initialisés à l'extérieur des algorithmes et les mesures étaient moyennées.

Limites identifiées : duplication future du code, absence du produit vecteur-matrice, dépendance à l'initialisation externe, protocole statistique différent de celui demandé, génération d'un seul jeu de données et difficulté à isoler le coût des instruments de mesure.

Décision : séparer les responsabilités plutôt que multiplier les programmes monolithiques.

## 3. Modularisation et algorithmes naïfs — ✅

Création de `config.h`, `algorithmes.h`, `algorithmes.c` et d'un `main.c` de test.

- Les `.h` décrivent les interfaces ; les `.c` contiennent les implantations.
- Les gardes d'inclusion empêchent les inclusions multiples.
- Les fichiers `.o` sont produits par compilation séparée puis assemblés lors de l'édition de liens.
- La dimension est fixée à la compilation, initialement par `N`, puis par `MAT_DIM`.

### Algorithmes et complexités

| Opération | Formule | Complexité | Parcours naïf |
|---|---|---|---|
| MV | r[i] = somme_j A[i][j] v[j] | O(N²) | lignes contiguës |
| VM | r[i] = somme_j v[j] A[j][i] | O(N²) | colonnes, accès espacés |
| MM | C[i][j] = somme_k A[i][k] B[k][j] | O(N³) | ligne de A, colonne de B |

En C, les tableaux bidimensionnels sont stockés ligne par ligne. Les différences de localité mémoire constituent une hypothèse à vérifier expérimentalement, pas encore un résultat.

### Initialisation des résultats

Trois possibilités ont été discutées : remise à zéro externe, remise à zéro interne, accumulateur local suivi d'une affectation. Nous retenons la remise à zéro interne pour les versions naïves. Chaque fonction doit calculer un résultat complet sans dépendre de l'ancien contenu du tableau. Le coût de cette initialisation est inclus dans la mesure : O(N) pour un vecteur, O(N²) pour une matrice. Une variante à accumulateur local pourra être comparée ultérieurement avec le même contrat.

### Tests déterministes

Pour A = [[1,2],[3,4]], B = [[5,6],[7,8]] et v = [5,6] :

| Produit | Résultat attendu |
|---|---|
| A v | [17,39] |
| v A | [23,34] |
| A B | [[19,22],[43,50]] |

Les tableaux de sortie étaient préremplis à 99 et les calculs exécutés deux fois pour vérifier l'indépendance vis-à-vis du contenu précédent. Le fonctionnement a été confirmé sur la machine de travail.

## 4. Module utilitaires — ✅

Création de `utilitaires.c/.h` : génération de vecteurs et matrices, identité, affichage, comparaison exacte des tableaux entiers.

La génération utilise `(rand() % 201) - 100`. Elle est simple mais peut introduire un léger biais de modulo. Une graine fixe via `srand` rend la suite reproductible pour une même implémentation du générateur. Chaque terme a une valeur absolue au plus égale à 10 000 ; les sommes partielles sont bornées par 10 000 N, ce qui permet de maîtriser le risque de débordement signé pour les dimensions envisagées.

Tests avec la matrice identité : I v = v, v I = v, A I = A. Ces propriétés sont utiles mais ne suffisent pas à détecter toutes les erreurs de transposition ou d'indexation. Conserver les tests déterministes en complément des tests aléatoires.

## 5. Compilation paramétrable — ✅

Le Makefile permet de compiler séparément les modules avec GCC, `-std=c99 -Wall -Wextra -pedantic`, de choisir le niveau d'optimisation et la dimension, et de générer les dépendances d'en-têtes avec `-MMD -MP`.

Les fichiers objets sont isolés dans des répertoires `build/` identifiés par la configuration ; l'exécutable est placé dans `bin/`. Le lien est refait pour sélectionner les bons objets. Le paramètre `EXTRA` est prévu pour une option supplémentaire ; plusieurs options contenant des espaces nécessiteront une adaptation du nom de répertoire. Les changements manuels de compilateur ou de flags non inclus dans la clé peuvent nécessiter `make clean`.

```sh
make clean
make N=50 OPT=-O3 run
make N=50 OPT=-O3 EXTRA=-funroll-all-loops run
```

## 6. Référence indépendante : FLINT — ✅

Choix discutés : GMP (arithmétique exacte, mais pas d'interface de produit matriciel directement adaptée), FLINT (matrices d'entiers exacts), OpenBLAS (produits numériques flottants).

**Décision : FLINT pour les entiers ; OpenBLAS prévu pour float et double.** Aucun autre langage de programmation n'est introduit à ce stade.

Installation Linux utilisée : paquet `libflint-dev`, édition de liens avec `-lflint`. Les en-têtes `flint/fmpz.h` et `flint/fmpz_mat.h` sont nécessaires dans notre implantation. Un avertissement de déclaration implicite de `fmpz_set_si` a été signalé lors du premier test ; l'ajout de l'en-tête explicite a permis de poursuivre.

Le module `reference.c/.h` convertit les données C en matrices FLINT, utilise `fmpz_mat_mul` pour les trois produits (vecteurs représentés par N×1 ou 1×N), puis reconvertit les résultats. Les fonctions internes de conversion sont `static`. `fmpz_fits_si` vérifie la représentabilité avant `fmpz_get_si` ; notre version impose `FLINT_BITS == 64`. Les objets FLINT sont libérés après utilisation. Les fonctions renvoient 1 en cas de succès, 0 sinon ; en cas d'échec, la sortie peut être partiellement remplie et ne doit pas être utilisée.

FLINT calcule des entiers exacts. Cela ne garantit pas l'absence de débordement intermédiaire dans nos algorithmes C pour des entrées arbitraires ; la borne de génération reste importante. Pour `uint64_t`, il faudra définir explicitement la sémantique du résultat, notamment en cas de débordement modulo 2^64. Pour les flottants, une comparaison avec tolérance sera nécessaire.

### Incident : collision de macro

La compilation de `reference.c` avec `-DN=2` échouait : `expected ';', ',' or ')' before numeric constant`. La macro générique `N` pouvait remplacer des identifiants dans les en-têtes FLINT, même inclus avant `config.h`, puisqu'elle était définie sur la ligne de commande.

Solution : renommer la macro C en `MAT_DIM` et conserver `N` comme variable Makefile (`-DMAT_DIM=$(N)`). Le renommage a effectivement résolu le problème. L'identifiant exact en conflit dans FLINT n'a pas été localisé.

Résultat confirmé : compilation sans avertissement affiché et trois comparaisons FLINT réussies pour N=2.

## 7. Validation mixte A+C — A ✅ / C 🟠

A : campagne initiale indépendante, avant toute mesure. C : vérification après chaque échantillon de benchmark, avec référence FLINT calculée avant le chauffage. Les comparaisons sont exclues de l'intervalle chronométré. La méthode C ne contrôle que le résultat final de chaque série, pas chaque répétition.

`validation.c/.h` expose `valider_algorithmes()`. La campagne utilise par défaut dix jeux de données et la graine 42. Elle compte les erreurs séparément par opération, retourne un statut et bloque le benchmark en cas d'échec. `stderr` sert aux diagnostics d'erreur.

Résultat observé pour N=2 : MV 10/10, VM 10/10, MM 10/10, soit 30 comparaisons réussies. Les essais supplémentaires suivants ont également été déclarés fonctionnels :

```sh
make N=50 run
make N=100 OPT=-O3 run
make N=50 VALIDATION_SAMPLES=100 run
make N=50 VALIDATION_SEED=123 run
```

Ces tests augmentent la confiance dans le code sans constituer une preuve générale de correction. Les tests déterministes doivent être conservés ; leur intégration dans une suite permanente reste à faire.

## 8. Instrument de mesure : STAMP et RDTSC — ✅

Source : `Ressources/ccount.h` (fichier fourni `ccount.h`). Architecture confirmée par `uname -m` : `x86_64`.

`STAMP` lit le compteur TSC via `rdtsc()`. L'instruction x86 `RDTSC` renvoie les deux moitiés de 32 bits dans EAX et EDX ; le code reconstitue la valeur de 64 bits par décalage et OU bit à bit. `static` limite la liaison de la fonction à son unité de compilation ; `inline` permet mais ne garantit pas son intégration. L'assembleur `volatile` empêche notamment la suppression de la lecture, mais ne constitue pas une barrière mémoire complète.

La mesure est la différence entre deux lectures TSC. Sur un processeur à TSC invariant, les incréments ne correspondent pas nécessairement aux cycles effectifs du cœur. Le Turbo Boost et les variations de fréquence doivent être documentés. Le sujet recommande de désactiver le Turbo Boost lorsque possible ; son état sur la machine n'a pas été vérifié.

### Expérience à vide : deux STAMP consécutifs

20 mesures par niveau d'optimisation, sans calcul entre les lectures.

| Indicateur | -O0 | -O3 |
|---|---:|---:|
| Nombre de mesures | 20 | 20 |
| Occurrences de 18 | 1 | 2 |
| Occurrences de 20 | 9 | 14 |
| Occurrences de 22 | 10 | 4 |
| Minimum | 18 | 18 |
| Maximum | 22 | 22 |
| Moyenne | 20,9 | 20,2 |
| Médiane | 21 | 20 |

Unité : incréments TSC. La moyenne diminue d'environ 3,35 %, mais l'échantillon est trop petit pour conclure à une différence systématique.

### Désassemblage observé avec -O3

```asm
1078: rdtsc
107a: mov %edx,%ecx
107c: mov %eax,%esi
107e: rdtsc
1080: shl $0x20,%rcx
1084: shl $0x20,%rdx
```

La fonction est intégrée dans `main`. Les deux moitiés du premier compteur sont sauvegardées avant la seconde lecture ; la reconstruction est déplacée après cette lecture. La soustraction et l'affichage interviennent également après. Le désassemblage -O0 n'a pas été fourni : la différence d'intégration entre les deux configurations reste à confirmer.

**Décision méthodologique : conserver les mesures brutes**, sans soustraire systématiquement 18 ou 20. Le coût apparent du chronométrage est caractérisé séparément. Il peut biaiser les rapports de vitesse pour les petits calculs et n'est pas nécessairement constant ou additif. La comparaison doit donc rester prudente. L'expérience intermédiaire `test_mesure.c` a été proposée mais non réalisée, afin d'accélérer le développement.

## 9. Benchmark complet — 🟠

`benchmark.c/.h` proposé, avec `lancer_benchmarks()`, une énumération `Operation` (MV, VM, MM), une structure `Donnees` et des fonctions internes de génération, référence, exécution, mesure et comparaison. Le `switch` sélectionne l'opération avant les deux STAMP dans le code source. Le programme principal appelle d'abord la validation A puis le benchmark.

| Paramètre | Défaut | Variable Makefile |
|---|---:|---|
| Dimension | 2 | N |
| Tests initiaux | 10 | VALIDATION_SAMPLES |
| Graine initiale | 42 | VALIDATION_SEED |
| Chauffage par échantillon | 300 | WARMUP |
| Répétitions mesurées | 1000 | REPETITIONS |
| Échantillons | 30 | SAMPLES |
| Graine benchmark | 123 | SEED |

Pour chaque opération, réinitialiser la graine, puis pour chaque échantillon : générer les entrées, calculer la référence FLINT, chauffer les caches, mesurer chaque appel, conserver le minimum, vérifier le résultat final, enregistrer le minimum. Calculer ensuite la moyenne des minima, ainsi que le plus petit et le plus grand minimum.

Formule : `t_e = min_r(fin[e,r] - debut[e,r])`, puis `T = somme_e(t_e) / SAMPLES`.

Par opération : 9 000 appels de chauffage et 30 000 appels mesurés avec les paramètres par défaut. Le chauffage est répété pour chaque nouveau jeu de données (choix de notre implantation). Il favorise un régime stabilisé sans garantir que toutes les données tiennent dans les caches. Le minimum vise à limiter l'effet des perturbations ponctuelles ; il ne garantit pas une mesure parfaite.

**Inclus dans la mesure :** appel de l'algorithme, initialisation interne, calcul et écritures du résultat, coût résiduel du chronométrage. **Exclus :** allocation, génération, référence FLINT, chauffage, comparaison, calcul des statistiques et affichage.

Limites actuelles : RDTSC non entièrement sérialisant, absence de barrière mémoire complète, migrations possibles, fréquence et charge système, appels répétés potentiellement affectés par les optimisations. La compilation séparée sans LTO limite le risque de suppression des appels ; vérifier le désassemblage avant de retenir les résultats définitifs. La validation finale seule ne garantit pas la conservation de chaque appel.

Aucun résultat de performance des produits matriciels n'a encore été communiqué.

## 10. Factorisation de la mémoire — 🟠

La validation initiale utilisait quatre matrices et cinq vecteurs locaux, soit environ `32 N² + 40 N` octets hors FLINT. La pile peut devenir insuffisante. Le benchmark proposait déjà une allocation dynamique.

Dernière évolution proposée : `donnees.c/.h` centralise `Donnees`, `allouer_donnees`, `liberer_donnees` et `generer_donnees`. La structure commune contient quatre matrices et trois vecteurs (environ `32 N² + 24 N` octets). Les résultats MV et VM sont réutilisés après comparaison. Allocation par `malloc`, contrôle de NULL, libération par `free`, y compris sur les chemins d'erreur. La validation et le benchmark utilisent la même interface mais leurs allocations sont successives.

L'allocation dynamique réduit la contrainte de pile, sans supprimer les limites de RAM ni les allocations internes de FLINT. Le produit MM reste cubique : N=1000 représente un milliard de multiplications par appel. Réduire les répétitions pour les essais techniques de grandes dimensions, sans confondre ces essais avec la campagne de référence.

Tests proposés, non encore confirmés :

```sh
make clean
make N=2 WARMUP=10 REPETITIONS=100 SAMPLES=3 run
make N=50 OPT=-O3 run
make N=1000 OPT=-O3 VALIDATION_SAMPLES=1 WARMUP=1 REPETITIONS=2 SAMPLES=1 run
```

## 11. Architecture cible à ce stade

```text
calcul-parallele/
├── config.h
├── algorithmes.c / algorithmes.h
├── utilitaires.c / utilitaires.h
├── reference.c / reference.h
├── validation.c / validation.h
├── benchmark.c / benchmark.h
├── donnees.c / donnees.h
├── main.c
├── Makefile
├── Ressources/ccount.h
├── journal_de_bord.md
├── .gitignore
├── build/                 # généré
└── bin/                   # généré
```

Les modules benchmark et donnees correspondent aux dernières versions proposées, pas à une inspection du dépôt local actuel.

## 12. Gestion des versions — 🟠

Création d'un dépôt Git conseillée, avec dépôt distant privé pour protéger le travail universitaire. Exclure les objets, dépendances, exécutables et répertoires de compilation via `.gitignore`. Vérifier les droits de partage des ressources du professeur, même dans un dépôt privé. Faire un commit après chaque étape fonctionnelle et conserver ce journal à la racine. La création effective du dépôt distant n'a pas été confirmée.

## 13. Prochaines étapes

- [ ] Confirmer compilation et validation A+C du benchmark et du module donnees.
- [ ] Fiabiliser le chronométrage (ordre des lectures, barrières, conditions matérielles) et vérifier le code machine.
- [ ] Ajouter l'export CSV des minima et des statistiques, avec métadonnées de configuration.
- [ ] Factoriser les variantes par pointeurs de fonctions ou interfaces adaptées ; éviter d'ajouter un coût de sélection non maîtrisé à la mesure.
- [ ] Implémenter et valider les permutations de boucles et le stockage transposé ; définir si le coût de transposition est inclus ou mesuré séparément.
- [ ] Intégrer les types demandés et OpenBLAS pour les flottants ; définir les tolérances.
- [ ] Étudier -O0, -O1, -O2, -O3, -Ofast et -funroll-all-loops ; vérifier notamment les implications numériques de -Ofast.
- [ ] Automatiser les campagnes en conservant le programme expérimental en C.
- [ ] Étudier l'influence de N, des caches et de la localité mémoire ; analyser les accélérations.
- [ ] Rédiger le rapport et préparer la comparaison avec les versions parallèles.

## 14. Plan proposé pour le rapport

1. Introduction et objectifs du travail préparatoire.
2. Analyse du programme initial et choix de modularisation.
3. Algorithmes naïfs, complexités et organisation mémoire.
4. Génération des données et validation indépendante.
5. Compilation paramétrable et environnement expérimental.
6. Instrument de mesure, coût du chronométrage et protocole statistique.
7. Variantes algorithmiques et types numériques.
8. Résultats, graphiques et interprétation (à compléter avec les mesures réelles).
9. Limites, conclusion et perspectives parallèles.

## 15. Modèle pour les prochaines entrées

### Séance du AAAA-MM-JJ — Titre

- **Objectif :**
- **Fichiers modifiés :**
- **Décisions et justifications :**
- **Commandes et configuration :**
- **Résultats réellement observés :**
- **Difficultés et solutions :**
- **Limites / hypothèses à vérifier :**
- **Prochaine étape :**
- **Commit Git :**
