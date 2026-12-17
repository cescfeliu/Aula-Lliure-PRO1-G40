// Buscant una a
// https://jutge.org/problems/P75149_ca

#include <iostream>
using namespace std;

int main() {
    char c;
    cin >> c;

    // Esquema de CERCA: parem tan bon punt trobem una 'a' o arribem al punt final '.'
    while (c != 'a' && c != '.') {
        cin >> c;
    }

    // En sortir del bucle, mirem per quina de les dues condicions hem parat
    cout << (c == 'a' ? "si" : "no") << endl;
}
