🌐 [Català](README.md) | **Castellano**

# Algoritmos fundamentales

## 1. El problema de ordenar (*In-place*)

Queremos ordenar un vector `v` de `n` elementos de menor a mayor. Preferimos algoritmos que trabajen **sobre el propio vector** (*in-place*) para ahorrar memoria.

Existen dos grandes familias de algoritmos:
* **Algoritmos simples — `O(n²)`:** inserción, selección y burbuja (*bubble sort*). Fáciles de escribir, solo aptos para vectores pequeños.
* **Algoritmos eficientes — `O(n log n)`:** *Mergesort* (ordenación por fusión), *Quicksort* y *Heapsort*. Mucho más rápidos para `n` grande.

## 2. Ordenación por inserción (*Insertion sort*)

**Idea:** Si `v[0..i-1]` ya está ordenado, insertamos `v[i]` en su sitio desplazando hacia la derecha los elementos mayores:

<p align="center">
  <img src="img/insertion_sort.svg" alt="Traza de Insertion Sort" />
</p>

```cpp
// pre: ---
// post: v queda ordenado de menor a mayor (in-place)
void insertion_sort(vector<int>& v) {
    int n = v.size();
    // Inv: el subvector v[0..i-1] ya está ordenado
    for (int i = 1; i < n; ++i) {
        int x = v[i];                   // guardamos el elemento que queremos insertar
        int j = i;                      // posición candidata donde colocaremos x
        // Desplazamos hacia la derecha todos los elementos mayores que x
        while (j > 0 and v[j - 1] > x) {
            v[j] = v[j - 1];            // movemos el elemento una posición a la derecha
            --j;
        }
        v[j] = x;                       // insertamos x en el hueco abierto
    }
}
```

> **Vigila el orden en la condición:** `j > 0 and v[j - 1] > x`. Gracias al cortocircuito del `and`, cuando `j == 0` no se accede a `v[-1]`.

* **Mejor caso (vector ya ordenado):** `O(n)` (`n - 1` comparaciones).
* **Peor caso (ordenado al revés):** `O(n²)` (`n(n - 1) / 2` comparaciones).
* Es muy rápido en vectores **casi ordenados** (por eso `sort()` lo usa en trozos pequeños).

## 3. Ordenación por selección (*Selection sort*)

**Idea:** En el paso `i`, buscamos la posición `pos_min` del mínimo dentro de `v[i..n-1]` y lo intercambiamos con `v[i]`:

<p align="center">
  <img src="img/selection_sort.svg" alt="Traza de Selection Sort" />
</p>

```cpp
// pre: ---
// post: v queda ordenado de menor a mayor (in-place)
void selection_sort(vector<int>& v) {
    int n = v.size();
    // Inv: v[0..i-1] está ordenado y contiene los i valores más pequeños de v
    for (int i = 0; i < n - 1; ++i) {
        int pos_min = i;                // suponemos que el mínimo está en la posición i
        // Buscamos el índice del valor más pequeño en la parte no ordenada v[i+1..n-1]
        for (int j = i + 1; j < n; ++j)
            if (v[j] < v[pos_min]) pos_min = j;
        // Colocamos el mínimo encontrado en su posición definitiva i
        swap(v[i], v[pos_min]);
    }
}
```

* **Coste:** siempre hace `n(n - 1) / 2` comparaciones (**`O(n²)`** en todos los casos), pero solo `n - 1` intercambios (`swap`).

*(El algoritmo de **burbuja / bubble sort** también es `O(n²)` pero suele ser más lento que el de inserción.)*

## 4. Fusión de dos vectores ordenados (*Merge*)

Dados dos vectores ordenados `u` (tamaño `n`) y `v` (tamaño `m`), podemos fusionarlos en un solo vector ordenado en **`O(n + m)`** sin volver a ordenar: mantenemos un índice `i` para `u` y un índice `j` para `v`, y vamos copiando el menor de los dos.

<p align="center">
  <img src="img/merge.svg" alt="Traza de Merge" />
</p>

```cpp
// pre: u y v están ordenados de menor a mayor
// post: devuelve un vector ordenado con todos los elementos de u y v en O(n + m)
vector<int> merge_vectors(const vector<int>& u, const vector<int>& v) {
    int n = u.size(), m = v.size();
    vector<int> res(n + m);
    int i = 0;                          // índice del siguiente elemento de u
    int j = 0;                          // índice del siguiente elemento de v
    int k = 0;                          // primera posición libre en res

    // Mientras queden elementos en ambos vectores, cogemos siempre el menor
    while (i < n and j < m) {
        if (u[i] <= v[j]) { res[k] = u[i]; ++i; }
        else { res[k] = v[j]; ++j; }
        ++k;
    }
    // Copiamos los elementos sobrantes del vector que aún no se haya terminado
    // (solo se ejecutará uno de estos dos bucles)
    while (i < n) { res[k] = u[i]; ++i; ++k; }
    while (j < m) { res[k] = v[j]; ++j; ++k; }
    return res;
}
```

## 5. Ordenación por fusión (*Mergesort*)

**Estrategia *Divide y vencerás* (recursiva):**
1. **Caso base:** un trozo de tamaño 0 o 1 (`izq >= der`) ya está ordenado.
2. **Caso recursivo:** ordena la mitad izquierda, ordena la mitad derecha y **fusiona** ambas mitades con `merge`.

<p align="center">
  <img src="img/mergesort.svg" alt="Traza de Mergesort" />
</p>

```cpp
// pre: v[izq..mid] y v[mid+1..der] están ordenados de menor a mayor
// post: v[izq..der] queda ordenado (el resto del vector no cambia)
void merge(vector<int>& v, int izq, int mid, int der) {
    vector<int> aux(der - izq + 1);     // vector auxiliar para construir la fusión
    int i = izq;                        // recorre la mitad izquierda v[izq..mid]
    int j = mid + 1;                    // recorre la mitad derecha v[mid+1..der]
    int k = 0;                          // primera posición libre de aux

    // Fusionamos las dos mitades cogiendo siempre el elemento más pequeño
    while (i <= mid and j <= der) {
        if (v[i] <= v[j]) { aux[k] = v[i]; ++i; }
        else { aux[k] = v[j]; ++j; }
        ++k;
    }
    // Copiamos los elementos que hayan quedado pendientes en alguna de las dos mitades
    while (i <= mid) { aux[k] = v[i]; ++i; ++k; }
    while (j <= der) { aux[k] = v[j]; ++j; ++k; }

    // Volvemos a copiar el resultado ordenado de aux hacia v[izq..der]
    for (int p = 0; p < int(aux.size()); ++p) v[izq + p] = aux[p];
}

// pre: 0 <= izq, der < v.size() (o izq > der si está vacío)
// post: ordena el subvector v[izq..der] de menor a mayor
void mergesort(vector<int>& v, int izq, int der) {
    // Caso base implícito: si izq >= der (0 o 1 elemento), ya está ordenado
    if (izq < der) {
        int mid = (izq + der) / 2;      // dividimos el tramo por la mitad
        mergesort(v, izq, mid);         // ordenamos recursivamente la mitad izquierda
        mergesort(v, mid + 1, der);     // ordenamos recursivamente la mitad derecha
        merge(v, izq, mid, der);        // fusionamos las dos mitades ya ordenadas
    }
}
// Llamada inicial: mergesort(v, 0, int(v.size()) - 1);
```

* **Coste:** `≈ log₂ n` niveles y `O(n)` pasos por nivel → **`O(n log n)` en todos los casos**.
* **Punto débil:** necesita un vector auxiliar `aux`, por lo que usa **`O(n)` memoria extra**.

## 6. Búsqueda dicotómica (binaria)

**Precondición:** el vector `v` debe estar **ordenado** de menor a mayor.

En lugar de recorrer el vector uno a uno (`O(n)`), miramos el elemento central `mid` y descartamos la mitad donde sabemos seguro que no puede estar `x`:

<p align="center">
  <img src="img/binary_search.svg" alt="Traza de Búsqueda Binaria" />
</p>

### Versión iterativa

```cpp
// pre: v está ordenado de menor a mayor
// post: devuelve i tal que v[i] == x, o -1 si x no está en v
int busqueda_dicotomica(const vector<int>& v, int x) {
    int izq = 0;                        // límite izquierdo de la zona activa
    int der = int(v.size()) - 1;        // límite derecho de la zona activa
    // Inv: si x está en v, debe estar dentro de v[izq..der]
    while (izq < der) {
        int mid = (izq + der) / 2;      // posición central de la zona activa
        if (x > v[mid]) izq = mid + 1;  // x es mayor -> descartamos v[izq..mid]
        else der = mid;                 // x <= v[mid] -> descartamos v[mid+1..der]
    }
    // Al salir del bucle, solo queda un único candidato: v[izq] (si v no estaba vacío)
    if (izq == der and v[izq] == x) return izq;
    else return -1;
}
```

### Versión recursiva

```cpp
// pre: v está ordenado de menor a mayor
// post: devuelve i en [izq..der] tal que v[i] == x, o -1 si no está
int busqueda_dicotomica_rec(const vector<int>& v, int x, int izq, int der) {
    if (izq > der) return -1;                                       // caso base: zona vacía (no encontrado)
    int mid = (izq + der) / 2;                                      // posición central
    if (x > v[mid]) return busqueda_dicotomica_rec(v, x, mid + 1, der); // buscamos en la mitad derecha
    else if (x < v[mid]) return busqueda_dicotomica_rec(v, x, izq, mid - 1); // buscamos en la mitad izquierda
    else return mid;                                                // caso base: ¡encontrado! (v[mid] == x)
}
// Llamada inicial: busqueda_dicotomica_rec(v, x, 0, int(v.size()) - 1);
```

* **Coste:** cada iteración divide la zona activa por la mitad → **`O(log n)`**. En 10.000.000 de elementos ordenados, la búsqueda lineal hace hasta 10.000.000 de pasos; la dicotómica, como máximo **24**.
* **¿Cuándo vale la pena ordenar antes de buscar?** Si haces **1 o pocas búsquedas**, la búsqueda lineal (`O(n)`) es mejor. Si haces **muchas búsquedas** (`k` búsquedas), ordenar + `k` búsquedas dicotómicas (`O((n + k) log n)`) es mucho más rápido que `k` búsquedas lineales (`O(k · n)`).

## 7. Comparativa resumen

| Algoritmo | Mejor caso | Peor caso | Memoria extra | Cuándo usarlo |
| :--- | :--- | :--- | :--- | :--- |
| **Inserción** | `O(n)` | `O(n²)` | No | Vectores pequeños o casi ordenados |
| **Selección** | `O(n²)` | `O(n²)` | No | Vectores pequeños |
| **Burbuja** | `O(n²)` | `O(n²)` | No | (Mejor evitarlo) |
| **Mergesort** | `O(n log n)` | `O(n log n)` | `O(n)` | Vectores grandes |
| **`sort()` (C++)** | `O(n log n)` | `O(n log n)` | Poca | **Casi siempre** |

> En 1 millón de elementos, inserción puede tardar más de un minuto, mientras que *Mergesort* o `sort()` tardan **milisegundos**.

## 8. Ideas clave

* Inserción y selección son `O(n²)` y trabajan *in-place*; inserción destaca cuando los datos ya están casi ordenados.
* Fusionar dos vectores ordenados cuesta solo `O(n + m)`.
* *Mergesort* aplica recursividad (*divide y vencerás*) para garantizar `O(n log n)` siempre, a cambio de `O(n)` memoria auxiliar.
* En la práctica, usa `sort(v.begin(), v.end())`.
* La búsqueda dicotómica solo funciona en vectores **ordenados** y tiene coste `O(log n)`.

## 9. Ejercicios Clase
- [P29094 - Posició del màxim (Posición del máximo)](https://jutge.org/problems/P29094_ca)
- [P98179 - Inserció en taula ordenada (Inserción en tabla ordenada)](https://jutge.org/problems/P98179_ca)
- [P41412 - Ordenació per inserció (Ordenación por inserción)](https://jutge.org/problems/P41412_ca)
- [P81966 - Cerca dicotòmica (Búsqueda dicotómica)](https://jutge.org/problems/P81966_ca)
- [P70093 - Fusió de taules (Fusión de tablas)](https://jutge.org/problems/P70093_ca)
