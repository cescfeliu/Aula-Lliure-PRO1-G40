🌐 **Català** | [Castellano](README.es.md)

# Algorismes fonamentals

## 1. El problema d'ordenar (*In-place*)

Volem ordenar un vector `v` de `n` elements de petit a gran. Preferim algorismes que treballin **sobre el mateix vector** (*in-place*) per estalviar memòria.

Existeixen dues grans famílies d'algorismes:
* **Algorismes simples — `O(n²)`:** inserció, selecció i bombolla (*bubble sort*). Fàcils d'escriure, només aptes per a vectors petits.
* **Algorismes eficients — `O(n log n)`:** *Mergesort* (ordenació per fusió), *Quicksort* i *Heapsort*. Molt més ràpids per a `n` gran.

## 2. Ordenació per inserció (*Insertion sort*)

**Idea:** Si `v[0..i-1]` ja està ordenat, inserim `v[i]` al seu lloc desplaçant cap a la dreta els elements més grans:

<p align="center">
  <img src="img/insertion_sort.svg" alt="Traça d'Insertion Sort" />
</p>

```cpp
// pre: ---
// post: v queda ordenat de petit a gran (in-place)
void insertion_sort(vector<int>& v) {
    int n = v.size();
    // Inv: el subvector v[0..i-1] ja està ordenat
    for (int i = 1; i < n; ++i) {
        int x = v[i];                   // guardem l'element que volem inserir
        int j = i;                      // posició candidata on col·locarem x
        // Desplacem cap a la dreta tots els elements majors que x
        while (j > 0 and v[j - 1] > x) {
            v[j] = v[j - 1];            // movem l'element una posició a la dreta
            --j;
        }
        v[j] = x;                       // inserim x al forat que hem obert
    }
}
```

> **Vigila l'ordre a la condició:** `j > 0 and v[j - 1] > x`. Gràcies al curtcircuit de l'`and`, quan `j == 0` no s'accedeix a `v[-1]`.

* **Millor cas (vector ja ordenat):** `O(n)` (`n - 1` comparacions).
* **Pitjor cas (ordenat al revés):** `O(n²)` (`n(n - 1) / 2` comparacions).
* És molt ràpid en vectors **quasi ordenats** (per això `sort()` el fa servir en trossos petits).

## 3. Ordenació per selecció (*Selection sort*)

**Idea:** Al pas `i`, busquem la posició `pos_min` del mínim dins `v[i..n-1]` i l'intercanviem amb `v[i]`:

<p align="center">
  <img src="img/selection_sort.svg" alt="Traça de Selection Sort" />
</p>

```cpp
// pre: ---
// post: v queda ordenat de petit a gran (in-place)
void selection_sort(vector<int>& v) {
    int n = v.size();
    // Inv: v[0..i-1] està ordenat i conté els i valors més petits de v
    for (int i = 0; i < n - 1; ++i) {
        int pos_min = i;                // suposem que el mínim és a la posició i
        // Cerquem l'índex del valor més petit a la part no ordenada v[i+1..n-1]
        for (int j = i + 1; j < n; ++j)
            if (v[j] < v[pos_min]) pos_min = j;
        // Col·loquem el mínim trobat a la seva posició definitiva i
        swap(v[i], v[pos_min]);
    }
}
```

* **Cost:** sempre fa `n(n - 1) / 2` comparacions (**`O(n²)`** en tots els casos), però només `n - 1` intercanvis (`swap`).

*(L'algorisme de **bombolla / bubble sort** també és `O(n²)` però sol ser més lent que el d'inserció.)*

## 4. Fusió de dos vectors ordenats (*Merge*)

Donats dos vectors ordenats `u` (mida `n`) i `v` (mida `m`), podem fusionar-los en un sol vector ordenat en **`O(n + m)`** sense tornar a ordenar: mantenim un índex `i` per `u` i un índex `j` per `v`, i anem copiant el més petit dels dos.

<p align="center">
  <img src="img/merge.svg" alt="Traça de Merge" />
</p>

```cpp
// pre: u i v estan ordenats de petit a gran
// post: retorna un vector ordenat amb tots els elements de u i v en O(n + m)
vector<int> merge_vectors(const vector<int>& u, const vector<int>& v) {
    int n = u.size(), m = v.size();
    vector<int> res(n + m);
    int i = 0;                          // índex del següent element d'u
    int j = 0;                          // índex del següent element de v
    int k = 0;                          // primera posició lliure a res

    // Mentre quedin elements a tots dos vectors, agafem sempre el més petit
    while (i < n and j < m) {
        if (u[i] <= v[j]) { res[k] = u[i]; ++i; }
        else { res[k] = v[j]; ++j; }
        ++k;
    }
    // Copiem els elements sobrants del vector que encara no s'hagi acabat
    // (només s'executarà un d'aquests dos bucles)
    while (i < n) { res[k] = u[i]; ++i; ++k; }
    while (j < m) { res[k] = v[j]; ++j; ++k; }
    return res;
}
```

## 5. Ordenació per fusió (*Mergesort*)

**Estratègia *Divideix i venceràs* (recursiva):**
1. **Cas base:** un tros de mida 0 o 1 (`esq >= dre`) ja està ordenat.
2. **Cas recursiu:** ordena la meitat esquerra, ordena la meitat dreta i **fusiona** totes dues meitats amb `merge`.

<p align="center">
  <img src="img/mergesort.svg" alt="Traça de Mergesort" />
</p>

```cpp
// pre: v[esq..mid] i v[mid+1..dre] estan ordenats de petit a gran
// post: v[esq..dre] queda ordenat (la resta del vector no canvia)
void merge(vector<int>& v, int esq, int mid, int dre) {
    vector<int> aux(dre - esq + 1);     // vector auxiliar per construir la fusió
    int i = esq;                        // recorre la meitat esquerra v[esq..mid]
    int j = mid + 1;                    // recorre la meitat dreta v[mid+1..dre]
    int k = 0;                          // primera posició lliure d'aux

    // Fusionem les dues meitats agafant sempre l'element més petit
    while (i <= mid and j <= dre) {
        if (v[i] <= v[j]) { aux[k] = v[i]; ++i; }
        else { aux[k] = v[j]; ++j; }
        ++k;
    }
    // Copiem els elements que hagin quedat pendents en alguna de les dues meitats
    while (i <= mid) { aux[k] = v[i]; ++i; ++k; }
    while (j <= dre) { aux[k] = v[j]; ++j; ++k; }

    // Tornem a copiar el resultat ordenat d'aux cap a v[esq..dre]
    for (int p = 0; p < int(aux.size()); ++p) v[esq + p] = aux[p];
}

// pre: 0 <= esq, dre < v.size() (o esq > dre si és buit)
// post: ordena el subvector v[esq..dre] de petit a gran
void mergesort(vector<int>& v, int esq, int dre) {
    // Cas base implícit: si esq >= dre (0 o 1 element), ja està ordenat
    if (esq < dre) {
        int mid = (esq + dre) / 2;      // dividim el tram per la meitat
        mergesort(v, esq, mid);         // ordenem recursivament la meitat esquerra
        mergesort(v, mid + 1, dre);     // ordenem recursivament la meitat dreta
        merge(v, esq, mid, dre);        // fusionem les dues meitats ja ordenades
    }
}
// Crida inicial: mergesort(v, 0, int(v.size()) - 1);
```

* **Cost:** `≈ log₂ n` nivells i `O(n)` passos per nivell → **`O(n log n)` en tots els casos**.
* **Punt feble:** necessita un vector auxiliar `aux`, per tant fa servir **`O(n)` memòria extra**.

## 6. Cerca dicotòmica (binària)

**Precondició:** el vector `v` ha d'estar **ordenat** de petit a gran.

En lloc de recórrer el vector d'un en un (`O(n)`), mirem l'element central `mid` i descartem la meitat on sabem segur que no pot ser `x`:

<p align="center">
  <img src="img/binary_search.svg" alt="Traça de Cerca Binària" />
</p>

### Versió iterativa

```cpp
// pre: v està ordenat de petit a gran
// post: retorna i tal que v[i] == x, o -1 si x no és a v
int cerca_dicotomica(const vector<int>& v, int x) {
    int esq = 0;                        // límit esquerre de la zona activa
    int dre = int(v.size()) - 1;        // límit dret de la zona activa
    // Inv: si x és a v, ha d'estar dins de v[esq..dre]
    while (esq < dre) {
        int mid = (esq + dre) / 2;      // posició central de la zona activa
        if (x > v[mid]) esq = mid + 1;  // x és més gran -> descartem v[esq..mid]
        else dre = mid;                 // x <= v[mid] -> descartem v[mid+1..dre]
    }
    // En sortir del bucle, només queda un únic candidat: v[esq] (si v no era buit)
    if (esq == dre and v[esq] == x) return esq;
    else return -1;
}
```

### Versió recursiva

```cpp
// pre: v està ordenat de petit a gran
// post: retorna i dins [esq..dre] tal que v[i] == x, o -1 si no hi és
int cerca_dicotomica_rec(const vector<int>& v, int x, int esq, int dre) {
    if (esq > dre) return -1;                                    // cas base: zona buida (no trobat)
    int mid = (esq + dre) / 2;                                   // posició central
    if (x > v[mid]) return cerca_dicotomica_rec(v, x, mid + 1, dre); // cerquem a la meitat dreta
    else if (x < v[mid]) return cerca_dicotomica_rec(v, x, esq, mid - 1); // cerquem a la meitat esquerra
    else return mid;                                             // cas base: trobat! (v[mid] == x)
}
// Crida inicial: cerca_dicotomica_rec(v, x, 0, int(v.size()) - 1);
```

* **Cost:** cada iteració divideix la zona activa per la meitat → **`O(log n)`**. En 10.000.000 d'elements ordenats, la cerca lineal fa fins a 10.000.000 de passos; la dicotòmica, com a màxim **24**.
* **Quan val la pena ordenar abans de cercar?** Si fas **1 o poques cerques**, la cerca lineal (`O(n)`) és millor. Si fas **moltes cerques** (`k` cerques), ordenar + `k` cerques dicotòmiques (`O((n + k) log n)`) és molt més ràpid que `k` cerques lineals (`O(k · n)`).

## 7. Comparativa resum

| Algorisme | Millor cas | Pitjor cas | Memòria extra | Quan fer-lo servir |
| :--- | :--- | :--- | :--- | :--- |
| **Inserció** | `O(n)` | `O(n²)` | No | Vectors petits o quasi ordenats |
| **Selecció** | `O(n²)` | `O(n²)` | No | Vectors petits |
| **Bombolla** | `O(n²)` | `O(n²)` | No | (Millor evitar-lo) |
| **Mergesort** | `O(n log n)` | `O(n log n)` | `O(n)` | Vectors grans |
| **`sort()` (C++)** | `O(n log n)` | `O(n log n)` | Poca | **Quasi sempre** |

> En 1 milió d'elements, inserció pot trigar més d'un minut, mentre que *Mergesort* o `sort()` triguen **mil·lisegons**.

## 8. Idees clau

* Inserció i selecció són `O(n²)` i treballen *in-place*; inserció destaca quan les dades ja estan quasi ordenades.
* Fusionar dos vectors ordenats costa només `O(n + m)`.
* *Mergesort* aplica recursivitat (*divideix i venceràs*) per garantir `O(n log n)` sempre, a canvi de `O(n)` memòria auxiliar.
* A la pràctica, fes servir `sort(v.begin(), v.end())`.
* La cerca dicotòmica només funciona en vectors **ordenats** i té cost `O(log n)`.

## 9. Exercicis Classe
- [P29094 - Posició del màxim](https://jutge.org/problems/P29094_ca)
- [P98179 - Inserció en taula ordenada](https://jutge.org/problems/P98179_ca)
- [P41412 - Ordenació per inserció](https://jutge.org/problems/P41412_ca)
- [P81966 - Cerca dicotòmica](https://jutge.org/problems/P81966_ca)
- [P70093 - Fusió de taules](https://jutge.org/problems/P70093_ca)
