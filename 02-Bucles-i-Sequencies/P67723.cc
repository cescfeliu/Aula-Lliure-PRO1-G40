// Màxim comú divisor
// https://jutge.org/problems/P67723_ca

#include <iostream>
using namespace std;

// pre: a >= 0, b >= 0 (no tots dos 0)
// post: retorna el màxim comú divisor d'a i b amb l'algorisme d'Euclides
int mcd(int a, int b) {
    // Propietat d'Euclides: mcd(a, b) == mcd(b, a % b) i mcd(a, 0) == a
    while (b != 0) {
        int tmp = a % b;
        a = b;
        b = tmp;
    }
    return a;
}

int main() {
    int a, b;
    cin >> a >> b;
    cout << "El mcd de " << a << " i " << b << " es " << mcd(a, b) << "." << endl;
}
