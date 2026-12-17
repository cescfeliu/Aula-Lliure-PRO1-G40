// Intercanvi
// https://jutge.org/problems/P65437_ca

#include <iostream>
using namespace std;

// pre: ---
// post: intercanvia els valors de les variables a i b
// Com que modifica dues variables, fem una acció (void) amb paràmetres per referència (&)
void swap2(int& a, int& b) {
    int tmp = a; // Guardem a en una variable auxiliar abans de sobreescriure-la
    a = b;
    b = tmp;
}

int main() {
    int x, y;
    while (cin >> x >> y) {
        swap2(x, y);
        cout << x << " " << y << endl;
    }
    return 0;
}
