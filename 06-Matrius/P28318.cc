// Files i Columnes
// https://jutge.org/problems/P28318_ca

#include <iostream>
#include <vector>
using namespace std;

typedef vector<int> Fila;
typedef vector<Fila> Matriu;

// pre: f > 0, c > 0 i hi ha f * c enters a l'entrada
// post: retorna la matriu f x c llegida fila per fila
Matriu llegeix(int f, int c) {
    Matriu resultat(f, Fila(c, 0));
    for (int i = 0; i < f; i++) {
        for (int j = 0; j < c; j++) {
            cin >> resultat[i][j];
        }
    }
    return resultat;
}

// pre: 1 <= f <= M.size()
// post: mostra tots els elements de la fila f (indexats des d'1 a l'entrada)
void mostra_fila(const Matriu& M, int f) {
    cout << "fila " << f << ":";
    // Restem 1 perquè a C++ les files comencen al 0
    const Fila& fila = M[f - 1];
    for (int i = 0; i < int(fila.size()); i++) {
        cout << ' ' << fila[i];
    }
    cout << endl;
}

// pre: 1 <= c <= M[0].size()
// post: mostra tots els elements de la columna c (indexats des d'1 a l'entrada)
void mostra_columna(const Matriu& M, int c) {
    cout << "columna " << c << ":";
    const int nfiles = M.size();
    // Per recórrer una columna fixa (c - 1), anem canviant l'índex de fila i
    for (int i = 0; i < nfiles; i++) {
        cout << ' ' << M[i][c - 1];
    }
    cout << endl;
}

// pre: 1 <= f <= M.size(), 1 <= c <= M[0].size()
// post: mostra l'element de la fila f i columna c
void mostra_element(const Matriu& M, int f, int c) {
    cout << "element " << f << ' ' << c << ": " << M[f - 1][c - 1] << endl;
}

int main() {
    int f, c;
    cin >> f >> c;

    Matriu M = llegeix(f, c);

    // Llegim les consultes fins a final d'entrada
    string comanda;
    while (cin >> comanda) {
        if (comanda == "fila") {
            cin >> f;
            mostra_fila(M, f);
        } else if (comanda == "columna") {
            cin >> c;
            mostra_columna(M, c);
        } else {
            cin >> f >> c;
            mostra_element(M, f, c);
        }
    }
}
