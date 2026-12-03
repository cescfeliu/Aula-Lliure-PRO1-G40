// Nombre de dígits recursiu
// https://jutge.org/problems/P51222_ca

#include <iostream>
using namespace std;

// pre: n >= 0
// post: retorna quants dígits té n
int nombre_digits(int n) {
    // Cas base: si n té un sol dígit (< 10), retornem 1
    if (n < 10) return 1;

    // Cas recursiu: treiem l'últim dígit dividint per 10 (n / 10)
    // i sumem 1 pel dígit que acabem de treure
    else return nombre_digits(n / 10) + 1;
}

int main() {
    int n;
    while (cin >> n) {
        cout << nombre_digits(n) << endl;
    }
    return 0;
}
