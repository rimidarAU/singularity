# compiles the two drawing programs
set -e
F="-O3 -march=native -mprefer-vector-width=512 -ffast-math -fopenmp"
gcc $F -o film film.c -lm
gcc $F -DPICTURES -o pictures film.c -lm
