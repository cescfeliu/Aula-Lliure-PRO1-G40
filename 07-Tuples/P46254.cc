// Distància entre dos punts
// https://jutge.org/problems/P46254_ca

#include <cmath>
#include <iostream>
using namespace std;

struct Punt {
    double x, y;
};

// pre: ---
// post: retorna la distància euclidiana entre els punts a i b
// Passem els punts per referència constant (const Punt&) per evitar còpies innecessàries
double distancia(const Punt& a, const Punt& b) {
    const double dx = a.x - b.x;
    const double dy = a.y - b.y;
    return sqrt(dx * dx + dy * dy);
}

int main() {
    // Podem crear punts al vol passant els camps entre claus: {x, y}
    cout << distancia({0, 0}, {2, 1}) << endl;
}
