// Matriu transposta
// https://jutge.org/problems/P27498_ca

#include <iostream>
#include <vector>
using namespace std;

typedef vector<vector<int>> Matriu;

// pre: M és una matriu quadrada N x N
// post: modifica M in-place perquè quedi transposada (files per columnes)
// Passem M per referència (&) perquè l'hem de modificar directament
void transposa(Matriu& M) {
    const int N = M.size();
    for (int i = 0; i < N; i++) {
        // IMPORTANT: comencem a j = i + 1 (només el triangle superior per sobre la diagonal).
        // Si féssim j = 0, intercanviaríem cada parella dos cops i la matriu quedaria igual!
        for (int j = i + 1; j < N; j++) {
            swap(M[i][j], M[j][i]);
        }
    }
}
