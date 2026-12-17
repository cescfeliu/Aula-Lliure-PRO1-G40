// Descomposició horària (2)
// https://jutge.org/problems/P22654_ca

#include <iostream>
using namespace std;

// pre: n >= 0 (segons)
// post: h, m i s contenen les hores, minuts (0..59) i segons (0..59) corresponents a n
// n entra per valor (entrada) i h, m, s es passen per referència & (3 sortides)
void descompon(int n, int& h, int& m, int& s) {
    h = n / 3600;
    n %= 3600;
    m = n / 60;
    n %= 60;
    s = n;
}

int main() {
    int n, h, m, s;
    while (cin >> n) {
        descompon(n, h, m, s);
        cout << h << " " << m << " " << s << endl;
    }
    return 0;
}
