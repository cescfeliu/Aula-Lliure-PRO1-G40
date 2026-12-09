// Rellotge
// https://jutge.org/problems/P45616_ca

#include <iostream>
using namespace std;

struct Rellotge {
    int h, m, s;
};

// pre: ---
// post: retorna un Rellotge inicialitzat a mitjanit (00:00:00)
Rellotge mitja_nit() {
    return Rellotge{0, 0, 0};
}

// pre: R és una hora vàlida
// post: incrementa R en 1 segon (controlant els canvis de minut, hora i dia)
// Passem R per referència (&) perquè l'acció ha de modificar l'original
void incrementa(Rellotge& R) {
    R.s++;
    if (R.s == 60) {
        R.s = 0;
        R.m++;
        if (R.m == 60) {
            R.m = 0;
            R.h++;
            if (R.h == 24) {
                R.h = 0;
            }
        }
    }
}

// Funció auxiliar per escriure un enter amb 2 dígits (afegeix un '0' davant si < 10)
inline void pr_NN(int n) {
    cout << (n < 10 ? "0" : "") << n;
}

// pre: r és una hora vàlida
// post: escriu el rellotge r en format HH:MM:SS
void escriu(const Rellotge& r) {
    pr_NN(r.h);
    cout << ":";
    pr_NN(r.m);
    cout << ":";
    pr_NN(r.s);
    cout << endl;
}

int main() {
    Rellotge r = Rellotge{23, 59, 59};
    incrementa(r);
    escriu(r);
}
