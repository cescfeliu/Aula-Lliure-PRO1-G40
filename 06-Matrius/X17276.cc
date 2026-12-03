// Diagonals creixents
// https://jutge.org/problems/X17276_ca

#include <iostream>
#include <vector>
using namespace std;

typedef vector<vector<int>> Matriu;

// pre: f > 0, c > 0
// post: retorna la matriu f x c llegida de l'entrada
Matriu llegeix_matriu(int f, int c) {
    Matriu M(f, vector<int>(c, 0));
    for (int i = 0; i < f; i++) {
        for (int j = 0; j < c; j++) {
            cin >> M[i][j];
        }
    }
    return M;
}

// pre: (i, j) és una posició vàlida dins M, i (di, dj) és el vector de direcció
// post: retorna true sii els elements al llarg de la direcció (di, dj) són estrictament creixents
bool creixent(const Matriu& M, int i, int j, int di, int dj) {
    const int F = M.size(), C = M[0].size();
    int last = M[i][j];
    // Fem el primer pas en la direcció (di, dj)
    i += di;
    j += dj;

    // Avancem mentre no sortim dels límits de la matriu
    while (0 <= i && i < F && 0 <= j && j < C) {
        // Si no és estrictament creixent, aturem de seguida (esquema de cerca)
        if (M[i][j] <= last) {
            return false;
        }
        last = M[i][j];
        i += di;
        j += dj;
    }
    return true;
}

int main() {
    int f, c;
    while (cin >> f >> c) {
        Matriu M = llegeix_matriu(f, c);

        int i, j;
        cin >> i >> j;

        // Comprovem les 4 diagonals possibles parametritzant la direcció (di, dj):
        // (1, 1) avall-dreta, (1, -1) avall-esquerra, (-1, 1) amunt-dreta, (-1, -1) amunt-esquerra
        bool diagonals_creixents =
            creixent(M, i, j, 1, 1) &&
            creixent(M, i, j, 1, -1) &&
            creixent(M, i, j, -1, 1) &&
            creixent(M, i, j, -1, -1);

        cout << (diagonals_creixents ? "si" : "no") << endl;
    }
}
