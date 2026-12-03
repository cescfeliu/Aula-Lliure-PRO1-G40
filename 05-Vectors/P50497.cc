// És un palíndrom?
// https://jutge.org/problems/P50497_ca

#include <iostream>
#include <string>
using namespace std;

// pre: ---
// post: retorna true sii s es llegeix igual d'esquerra a dreta que de dreta a esquerra
// Passem s per referència constant (const string&) per no copiar el text
bool es_palindrom(const string& s) {
    const int sz = s.size();

    // Només cal comprovar fins a la meitat (sz / 2): comparem cada posició i
    // amb la seva simètrica des del final (sz - 1 - i)
    for (int i = 0; i < sz / 2; i++) {
        if (s[i] != s[sz - 1 - i]) {
            return false; // Esborrem qualsevol dubte: aturem de seguida (esquema de cerca)
        }
    }
    return true;
}
