// Factorial recursiu
// https://jutge.org/problems/P12509_ca

#include <iostream>
using namespace std;

// pre: n >= 0
// post: retorna el factorial de n (n!)
int factorial(int n) {
    // Cas base: 0! = 1 per definició (atura la recursivitat)
    if (n == 0) return 1;

    // Cas recursiu: n! = (n - 1)! * n
    // Reduïm el problema en 1 fins arribar a n == 0
    else return factorial(n - 1) * n;
}

int main() {
    int x;
    while (cin >> x) {
        cout << factorial(x) << endl;
    }
    return 0;
}
