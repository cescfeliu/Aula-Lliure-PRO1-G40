// Majúscules i minúscules
// https://jutge.org/problems/P98960_ca

#include <iostream>
using namespace std;

int main() {
    char c;
    cin >> c;

    // Les lletres minúscules ('a'..'z') i majúscules ('A'..'Z') tenen codis consecutius.
    // Calculem la posició relativa dins l'alfabet (0..25) i la sumem a 'A' o 'a'.
    if (c >= 'a' && c <= 'z') {
        const int index = int(c) - int('a');
        cout << char(int('A') + index) << endl;
    } else {
        const int index = int(c) - int('A');
        cout << char(int('a') + index) << endl;
    }
}
