# Tema 2 - Arbore de Codificare și Procesare

## 🔧 Funcții

### `compare(Node *a, Node *b)`

Compară două noduri:
- Dacă frecvențele sunt diferite, ordonează crescător după frecvență.
- Dacă sunt egale, ordonează alfabetic după nume.

---

### `swap(Node **a, Node **b)`

Interschimbă doi pointeri la noduri (pentru manipularea heapului).

---

### `insert_aux`, `heapify`

Aceste două funcții mențin proprietatea de min-heap, adică fiecare nod are o valoare mai mică decât a copiilor săi.
- insert_aux: urcă recursiv un element nou adăugat în heap dacă este mai mic decât părintele său.
- heapify: coboară un element în jos dacă este mai mare decât unul dintre copii, pentru a reface structura corectă.

---

### `insert(MinHeap *h, Node *n)`

Inserează un nou nod în heap, redimensionând dacă este necesar.

---

### `extract_min(MinHeap *h)`

Extrage și returnează nodul cu frecvența minimă din heap.

---

### `create_tree(MinHeap *h)`

Construiește arborele binar:

- Extrage cele mai mici două noduri.
- Creează un nod părinte cu frecvență = suma lor.
- Numele nodului părinte este concatenarea numelor copiilor.
- Repetă până când rămâne un singur nod (rădăcina).

---

### `initQueue`, `isEmptyQueue`, `enqueue`, `dequeue`

Funcții pentru gestionarea unei cozi, folosită în `parcurgeNivel` pentru traversarea arborelui pe niveluri.

---

### `parcurgeNivel(Node *root, FILE *out)`

Parcurge arborele pe niveluri și afișează nodurile în formatul `<freq>-<nume>`, câte un nivel pe linie. Se folosește o coadă și se numără câte noduri sunt pe fiecare nivel.

---

### `find_path(Node *root, char *name, char *path)`

Caută un nod frunză cu numele `name` și construiește codul binar care duce la acel nod:
- `0` înseamnă mers la stânga
- `1` înseamnă mers la dreapta

Este folosit pentru cerințele de codificare și pentru găsirea strămoșului comun.

---

### `free_tree(Node *root)`

Eliberează recursiv memoria alocată pentru arbore.

---

## 🧪 `main()`

Funcția principală:
1. Deschide fișierele de intrare și ieșire.
2. Construiește heapul și arborele binar.
3. Execută cerința specificată prin `argv[1]`:
   - `-c1`: afișare pe niveluri (`parcurgeNivel`)
   - `-c2`: decodificare mesaje binare
   - `-c3`: generează coduri binare pentru sateliți
   - `-c4`: determină strămoșul comun pentru o listă de frunze
4. Eliberează memoria și închide fișierele.

