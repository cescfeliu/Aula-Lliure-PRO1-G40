// Sumar i restar un segon
// https://jutge.org/problems/P56358_ca

#include <iostream>
using namespace std;

struct Temps {
    int hora, minut, segon;
};

// pre: t és un temps vàlid
// post: retorna t menys 1 segon (controlant els canvis de minut, hora i dia)
// Passem t per valor perquè en volem modificar i retornar una còpia
Temps restar(Temps t) {
    t.segon--;
    if (t.segon < 0) {
        t.segon = 59;
        t.minut--;
        if (t.minut < 0) {
            t.minut = 59;
            t.hora--;
            if (t.hora < 0) {
                t.hora = 23;
            }
        }
    }
    return t;
}

// pre: t és un temps vàlid
// post: retorna t més 1 segon (controlant els canvis de minut, hora i dia)
Temps sumar(Temps t) {
    t.segon++;
    if (t.segon >= 60) {
        t.segon = 0;
        t.minut++;
        if (t.minut >= 60) {
            t.minut = 0;
            t.hora++;
            if (t.hora >= 24) {
                t.hora = 0;
            }
        }
    }
    return t;
}

// pre: t és un temps vàlid
// post: t1 és t + 1 segon i t2 és t - 1 segon
// Fem servir una acció amb t per const & (entrada) i t1, t2 per & (dues sortides)
void un_segon(const Temps& t, Temps& t1, Temps& t2) {
    t1 = sumar(t);
    t2 = restar(t);
}

int main() {
    Temps t;
    // Llegim els tres camps directament dins la tupla t
    while (cin >> t.hora >> t.minut >> t.segon) {
        Temps p1, m1;
        un_segon(t, p1, m1);
        cout << p1.hora << ' ' << p1.minut << ' ' << p1.segon << endl;
        cout << m1.hora << ' ' << m1.minut << ' ' << m1.segon << endl;
    }
}
