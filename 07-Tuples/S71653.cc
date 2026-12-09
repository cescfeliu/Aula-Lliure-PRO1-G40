// Cases i pobles
// https://jutge.org/problems/S71653_ca

#include <string>
#include <vector>
using namespace std;

#ifndef TIPUS
#define TIPUS

struct Casa {
    string nom;
    int pos;
};

struct Poble {
    int inici, fi;
    int num_cases;
};

#endif

// pre: ---
// post: ordena el vector 'cases' de menor a major segons el camp .pos (per inserció)
void sort_by_position(vector<Casa>& cases) {
    for (int i = 1; i < int(cases.size()); i++) {
        Casa actual = cases[i];
        int j = i;
        // Desplacem cap a la dreta les cases amb posició més gran que actual.pos
        while (j > 0 && cases[j - 1].pos > actual.pos) {
            cases[j] = cases[j - 1];
            j--;
        }
        cases[j] = actual;
    }
}

// pre: ---
// post: retorna un vector amb els pobles detectats (grups d'almenys 2 cases
//       on la distància entre cases consecutives és < 3)
vector<Poble> detecta_pobles(vector<Casa>& cases) {
    // Primer ordenem les cases per posició perquè quedin consecutives
    sort_by_position(cases);

    vector<Poble> pobles;
    if (cases.empty()) {
        return pobles;
    }

    // Iniciem el primer grup amb la primera casa
    Poble actual = {cases[0].pos, cases[0].pos, 1};

    for (int i = 1; i < int(cases.size()); i++) {
        int dist = cases[i].pos - cases[i - 1].pos;
        if (dist < 3) {
            // La casa pertany al mateix poble: ampliem el final i sumem 1 casa
            actual.fi = cases[i].pos;
            actual.num_cases++;
        } else {
            // S'ha acabat el grup: només és un poble si té almenys 2 cases
            if (actual.num_cases >= 2) {
                pobles.push_back(actual);
            }
            // Comencem un grup nou amb la casa actual
            actual = {cases[i].pos, cases[i].pos, 1};
        }
    }

    // No oblidem comprovar l'últim grup en sortir del bucle!
    if (actual.num_cases >= 2) {
        pobles.push_back(actual);
    }

    return pobles;
}
