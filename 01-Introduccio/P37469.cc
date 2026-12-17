// Descomposició horària (1)
// https://jutge.org/problems/P37469_ca

#include <iostream>
using namespace std;

int main() {
    int segons;
    cin >> segons;

    // 1 hora = 3600 segons: divisió entera per obtenir hores, residu (%) pels segons sobrants
    int hores = segons / 3600;
    segons = segons % 3600;

    // 1 minut = 60 segons: fem el mateix amb els segons restants
    int minuts = segons / 60;
    segons = segons % 60;

    cout << hores << ' ' << minuts << ' ' << segons << endl;
}
