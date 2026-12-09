// Rectangles (1)
// https://jutge.org/problems/P56635_ca

#include <iostream>
using namespace std;

struct Rectangle {
    int x_esq, x_dre, y_baix, y_dalt;
};

// pre: hi ha 4 enters a l'entrada (x_esq, x_dre, y_baix, y_dalt)
// post: llegeix les coordenades del rectangle r
// Passem r per referència (&) perquè l'acció l'ha d'omplir
void llegeix(Rectangle& r) {
    cin >> r.x_esq >> r.x_dre >> r.y_baix >> r.y_dalt;
}

// pre: a1 <= a2 i b1 <= b2
// post: retorna la relació entre dos intervals 1D [a1, a2] i [b1, b2]:
//       0 = no intersecten, 1 = primer dins del segon,
//       2 = segon dins del primer, 3 = intersecten parcialment, 4 = iguals
int relacio_1D(int a1, int a2, int b1, int b2) {
    if (a2 < b1 || b2 < a1) {
        return 0;
    } else if (a1 == b1 && a2 == b2) {
        return 4;
    } else if (a1 >= b1 && a2 <= b2) {
        return 1;
    } else if (b1 >= a1 && b2 <= a2) {
        return 2;
    } else {
        return 3;
    }
}

// pre: r1 i r2 són rectangles vàlids
// post: retorna la relació entre r1 i r2 combinant la relació en X i en Y (disseny Top-Down)
int relacio(const Rectangle& r1, const Rectangle& r2) {
    const int rel_x = relacio_1D(r1.x_esq, r1.x_dre, r2.x_esq, r2.x_dre);
    const int rel_y = relacio_1D(r1.y_baix, r1.y_dalt, r2.y_baix, r2.y_dalt);

    if (rel_x == 0 || rel_y == 0) {
        // Si no intersecten en algun dels dos eixos, no intersecten en 2D
        return 0;
    } else if (rel_x == 4 && rel_y == 4) {
        return 4;
    } else if ((rel_x == 2 && rel_y == 4) || (rel_x == 4 && rel_y == 2) ||
               (rel_x == 2 && rel_y == 2)) {
        return 2;
    } else if ((rel_x == 1 && rel_y == 4) || (rel_x == 4 && rel_y == 1) ||
               (rel_x == 1 && rel_y == 1)) {
        return 1;
    } else {
        return 3;
    }
}

int main() {
    int n;
    cin >> n;

    for (int i = 0; i < n; i++) {
        Rectangle ra, rb;
        llegeix(ra);
        llegeix(rb);
        int rel = relacio(ra, rb);
        if (rel == 0) {
            cout << "els rectangles no intersecten" << endl;
        } else if (rel == 1) {
            cout << "el primer rectangle es interior al segon" << endl;
        } else if (rel == 2) {
            cout << "el segon rectangle es interior al primer" << endl;
        } else if (rel == 4) {
            cout << "els rectangles son iguals" << endl;
        } else {
            cout << "els rectangles intersecten" << endl;
        }
    }
}
