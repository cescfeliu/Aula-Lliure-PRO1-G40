// Nombre de dígits (1)
// https://jutge.org/problems/P55622_ca

#include <iostream>
using namespace std;

// pre: n >= 0
// post: retorna el nombre de dígits de n en base 10
int num_digits(int n) {
    // Cas especial: el 0 té 1 dígit (si no el tractéssim, el while no s'executaria!)
    if (n == 0) {
        return 1;
    }
    int ndigits = 0;
    // Cada divisió entera per 10 elimina l'últim dígit del nombre
    while (n > 0) {
        ndigits++;
        n /= 10;
    }
    return ndigits;
}

int main() {
    int n;
    cin >> n;
    cout << "El nombre de digits de " << n << " es " << num_digits(n) << "." << endl;
}
