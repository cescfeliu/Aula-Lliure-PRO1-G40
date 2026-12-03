// Nombres creixents
// https://jutge.org/problems/P35537_ca

#include <iostream>
using namespace std;

// pre: n >= 0
// post: retorna true sii els dígits de n estan en ordre creixent (d'esquerra a dreta)
bool es_creixent(int n) {
    // Cas base: un nombre d'un sol dígit (< 10) sempre és creixent
    if (n < 10) return true;

    // Comparem l'últim dígit (n % 10) amb el penúltim ((n / 10) % 10)
    // Si el penúltim és més gran que l'últim, ja no és creixent
    if ((n / 10) % 10 > n % 10) return false;

    // Cas recursiu: treiem l'últim dígit (n / 10) i comprovem la resta del nombre
    return es_creixent(n / 10);
}

int main() {
    int n;
    while (cin >> n) {
        cout << (es_creixent(n) ? "true" : "false") << endl;
    }
    return 0;
}
