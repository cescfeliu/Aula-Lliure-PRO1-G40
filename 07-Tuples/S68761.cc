// Cerca per Edat
// https://jutge.org/problems/S68761_ca

#include <string>
#include <vector>
using namespace std;

#ifndef PERSONA
#define PERSONA

struct Persona {
    string nom;
    int edat;
};
#endif

// pre: el vector 'persones' està ordenat de menor a major pel camp .edat
// post: retorna l'índex de la PRIMERA persona amb edat == 'anys', o -1 si no n'hi ha cap
int cerca_per_edat(const vector<Persona>& persones, int anys) {
    int low = 0;
    int high = int(persones.size()) - 1;
    int resultat = -1; // Guardem el millor índex trobat fins ara

    // Cerca binària adaptada per trobar la primera aparició (índex mínim)
    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (persones[mid].edat < anys) {
            // Massa jove: descartem la meitat esquerra
            low = mid + 1;
        } else {
            if (persones[mid].edat == anys) {
                // Hem trobat una coincidència, però pot haver-n'hi una altra més a l'esquerra!
                resultat = mid;
            }
            // Seguim cercant a l'esquerra (tant si era == anys com si era > anys)
            high = mid - 1;
        }
    }

    return resultat;
}
