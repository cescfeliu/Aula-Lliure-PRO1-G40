// Girant una llista de paraules (1)
// https://jutge.org/problems/P26041_ca

#include <iostream>
using namespace std;

// pre: hi ha una seqüència de paraules al canal d'entrada
// post: escriu les paraules en ordre invers, una per línia
void girar() {
    string a;

    // Cas recursiu: mentre puguem llegir una paraula,
    // primer processem la resta de l'entrada (crida recursiva)...
    if (cin >> a) {
        girar();
        // ...i a la tornada de la pila de crides, escrivim la paraula.
        // Així l'última paraula llegida és la primera que s'escriu!
        cout << a << endl;
    }
    // Cas base implícit: quan s'acaba l'entrada (cin >> a és fals),
    // la funció retorna sense fer res i comença a desfer la pila.
}

int main() {
    girar();
    return 0;
}
