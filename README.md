Exemple d'utilisation

Depuis la racine du projet, une campagne expérimentale légère peut être lancée avec la commande suivante :

make campagne \
    DIMENSIONS="32 64" \
    TYPES="double" \
    PROFILS="O3" \
    OPERATIONS="mv vm mm" \
    SELECTION=principal \
    AVX512=1 \
    OPENMP_SIMD=1 \
    REFERENCE=library \
    WARMUP=10 \
    REPETITIONS=100 \
    SAMPLES=5 \
    OUTPUT=resultats/demo.csv

Cette campagne permet de comparer les 16 variantes principales sur deux dimensions différentes, avec un nombre réduit de mesures.

Les résultats sont enregistrés dans resultats/demo.csv.