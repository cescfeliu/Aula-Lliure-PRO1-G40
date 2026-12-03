// Productes de matrius qualssevol
// https://jutge.org/problems/P88905_ca

#include <iostream>
#include <vector>
using namespace std;

typedef vector<vector<int>> Matriu;

// pre: A és F x N i B és N x C (les columnes d'A coincideixen amb les files de B)
// post: retorna la matriu producte A * B de mida F x C
Matriu producte(const Matriu& A, const Matriu& B) {
    const int F = A.size();       // Files de A (i de la matriu resultat)
    const int N = B.size();       // Columnes de A == Files de B
    const int C = B[0].size();    // Columnes de B (i de la matriu resultat)

    // Inicialitzem la matriu resultat F x C amb tots els valors a 0
    Matriu resultat(F, vector<int>(C, 0));

    // Per a cada casella (i, j) del resultat, fem el producte escalar
    // de la fila i d'A per la columna j de B
    for (int i = 0; i < F; i++) {
        for (int j = 0; j < C; j++) {
            for (int k = 0; k < N; k++) {
                resultat[i][j] += A[i][k] * B[k][j];
            }
        }
    }

    return resultat;
}
