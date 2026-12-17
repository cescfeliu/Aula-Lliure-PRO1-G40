// Màxim de quatre enters
// https://jutge.org/problems/P73231_ca

#include <iostream>
using namespace std;

// pre: ---
// post: retorna el màxim dels quatre enters a, b, c i d
// Reutilitzem la funció max() per reduir el problema a comparacions de dos en dos
int max4(int a, int b, int c, int d) {
    return max(max(a, b), max(c, d));
}

int main() {
    int a, b, c, d;
    while (cin >> a >> b >> c >> d) {
        cout << max4(a, b, c, d) << endl;
    }
    return 0;
}
