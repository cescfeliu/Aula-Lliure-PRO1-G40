// Cercles (1)
// https://jutge.org/problems/P84786_ca

#include <cmath>
#include <iostream>
using namespace std;

struct Punt {
    double x, y;
};

// pre: ---
// post: retorna la distància euclidiana entre a i b
double distancia(const Punt& a, const Punt& b) {
    const double dx = a.x - b.x;
    const double dy = a.y - b.y;
    return sqrt(dx * dx + dy * dy);
}

// pre: ---
// post: desplaça el punt p1 sumant-li les coordenades de p2
void desplaca(Punt& p1, const Punt& p2) {
    p1.x += p2.x;
    p1.y += p2.y;
}

// Composició de tuples: un Cercle conté una altra tupla (Punt) com a camp
struct Cercle {
    Punt centre;
    double radi;
};

// pre: esc > 0
// post: multiplica el radi del cercle c per esc
void escala(Cercle& c, double esc) {
    c.radi *= esc;
}

// pre: ---
// post: desplaça el centre del cercle c segons el punt p
// Reutilitzem l'acció desplaca(Punt&, const Punt&) passant-li el camp c.centre
void desplaca(Cercle& c, const Punt& p) {
    desplaca(c.centre, p);
}

// pre: ---
// post: retorna true sii el punt p és dins o sobre la frontera del cercle c
bool es_interior(const Punt& p, const Cercle& c) {
    const double dcentre = distancia(p, c.centre);
    return dcentre <= c.radi;
}
