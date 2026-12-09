// Point inside a rectangle
// https://jutge.org/problems/X82451_en

#include <iostream>
#include <string>
using namespace std;

struct Point {
    int x, y;
};

struct Rectangle {
    int xmin, ymin, xmax, ymax;
};

// pre: r és un rectangle vàlid (xmin <= xmax i ymin <= ymax)
// post: retorna "outside", "inside" o "border" segons la posició de p respecte a r
string containtment(const Point& p, const Rectangle& r) {
    // Si està fora de qualsevol dels 4 límits, és a l'exterior
    if (p.x < r.xmin || p.x > r.xmax || p.y < r.ymin || p.y > r.ymax) {
        return "outside";
    }
    // Si està estrictament dins de tots 4 límits, és a l'interior
    else if (p.x > r.xmin && p.x < r.xmax && p.y > r.ymin && p.y < r.ymax) {
        return "inside";
    }
    // Altrament, coincideix amb algun dels costats (vora)
    else {
        return "border";
    }
}

int main() {
    int n;
    cin >> n;

    for (int i = 0; i < n; i++) {
        int x, y, x1, y1, x2, y2;
        cin >> x >> y >> x1 >> y1 >> x2 >> y2;
        // Construïm les tuples al vol amb { ... }
        cout << containtment({x, y}, {x1, y1, x2, y2}) << endl;
    }
}
