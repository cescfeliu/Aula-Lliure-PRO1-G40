// Països i províncies (1)
// https://jutge.org/problems/P90532_ca

#include <iostream>
#include <vector>
using namespace std;

struct Provincia {
    string nom, capital;
    int habitants, area;
    double pib;
};

struct Pais {
    string nom, capital;
    // Una tupla pot contenir un vector d'altres tuples
    vector<Provincia> provs;
};

typedef vector<Pais> Paisos;

// pre: ---
// post: retorna la suma dels PIB de totes les províncies amb densitat > 'densitat'
//       pertanyents a països el nom dels quals comença per 'lletra'
double pib(const Paisos& paisos, char lletra, double densitat) {
    double pib_total = 0.0;
    for (int i = 0; i < int(paisos.size()); i++) {
        // Fem servir una referència constant per evitar copiar tot el Pais (i el seu vector!)
        const Pais& pais = paisos[i];
        if (pais.nom[0] == lletra) {
            for (int j = 0; j < int(pais.provs.size()); j++) {
                const Provincia& prov = pais.provs[j];
                // Convertim a double per evitar divisió entera!
                const double d = double(prov.habitants) / double(prov.area);
                if (d > densitat) {
                    pib_total += prov.pib;
                }
            }
        }
    }
    return pib_total;
}

int main() {}
