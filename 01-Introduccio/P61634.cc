// Anys de traspàs
// https://jutge.org/problems/P61634_ca

#include <iostream>
using namespace std;

int main() {
    int any;
    cin >> any;

    // Un any és de traspàs si és múltiple de 4 i NO de 100, o bé si és múltiple de 400.
    // Posem parèntesis per deixar ben clara la precedència entre && i ||.
    if ((any % 4 == 0 && any % 100 != 0) || any % 400 == 0) {
        cout << "YES" << endl;
    } else {
        cout << "NO" << endl;
    }
}
