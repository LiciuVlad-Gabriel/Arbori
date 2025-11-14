#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node
{
    char name[300];
    int freq;
    struct Node *left, *right;
} Node;

typedef struct
{
    Node **data;
    int size;
    int capacity;
} MinHeap;

typedef struct QueueCell
{
    Node *elem;
    struct QueueCell *next;
} QueueCell, *PQueue;

PQueue front, rear;

// Compară noduri: întâi după frecvență, apoi alfabetic
int compare(Node *a, Node *b)
{
    if (a->freq != b->freq)
        return a->freq - b->freq;
    return strcmp(a->name, b->name);
}

void swap(Node **a, Node **b)
{
    Node *tmp = *a;
    *a = *b;
    *b = tmp;
}

// restabileste proprietatea de minheap dupa inserare
void insert_aux(MinHeap *h, int idx)
{
    if (idx == 0)
        return;
    int parent = (idx - 1) / 2;
    if (compare(h->data[parent], h->data[idx]) > 0)
    {
        swap(&h->data[idx], &h->data[parent]);
        insert_aux(h, parent);
    }
}

// Mentine proprietatea de minheap
void heapify(MinHeap *h, int idx)
{
    int minim = idx;
    int left = 2 * idx + 1;
    int right = 2 * idx + 2;

    if (left < h->size && compare(h->data[left], h->data[minim]) < 0)
        minim = left;
    if (right < h->size && compare(h->data[right], h->data[minim]) < 0)
        minim = right;

    if (minim != idx)
    {
        swap(&h->data[idx], &h->data[minim]);
        heapify(h, minim);
    }
}

void insert(MinHeap *h, Node *n)
{
    if (h->size == h->capacity)
    {
        h->capacity += 1;
        h->data = realloc(h->data, h->capacity * sizeof(Node *));
    }
    h->data[h->size] = n;
    insert_aux(h, h->size);
    h->size++;
}

Node *extract_min(MinHeap *h)
{
    if (h->size == 0)
        return NULL;
    Node *minim = h->data[0];
    h->data[0] = h->data[h->size - 1];
    h->size--;
    heapify(h, 0);
    return minim;
}

Node *create_tree(MinHeap *h)
{
    while (h->size > 1)
    {
        Node *a = extract_min(h);
        Node *b = extract_min(h);

        Node *new_node = malloc(sizeof(Node));
        new_node->freq = a->freq + b->freq;
        new_node->left = a;
        new_node->right = b;
        new_node->name[0] = '\0'; // ⚠️ prevenim UB
        strcat(new_node->name, a->name);
        strcat(new_node->name, b->name);

        insert(h, new_node);
    }
    return extract_min(h);
}

// Găsește calea (codul binar) de la rădăcină la un satelit
// Dacă găsește nodul, construiește calea în stringul "path" folosind '0' pentru stânga și '1' pentru dreapta.
// Returnează 1 dacă nodul a fost găsit, altfel 0.
int find_path(Node *root, char *name, char *path)
{
    if (root == NULL)
        return 0; // arbore/subarbore vid, nu am găsit

    if (strcmp(root->name, name) == 0)
        return 1; // am găsit nodul căutat

    // cauta stanga
    strcat(path, "0");
    if (find_path(root->left, name, path))
        return 1;                  // dacă a găsit, returnează 1
    path[strlen(path) - 1] = '\0'; // dacă nu, șterge ultimul caracter adăugat

    // caut dreapta
    strcat(path, "1");
    if (find_path(root->right, name, path))
        return 1;                  // dacă a găsit, returnează 1
    path[strlen(path) - 1] = '\0'; // dacă nu, șterge ultimul caracter adăugat

    return 0; // nu a găsit nodul în niciun subarbore
}

void free_tree(Node *root)
{
    if (!root)
        return;
    free_tree(root->left);
    free_tree(root->right);
    free(root);
}

void initQueue() { front = rear = NULL; }

int isEmptyQueue() { return front == NULL; }
// Adauga un nod din coadă
void enqueue(Node *a)
{
    PQueue q = malloc(sizeof(QueueCell));
    if (q == NULL)
    {
        printf("memorie insuficienta\n");
        return;
    }
    q->elem = a;
    q->next = NULL;
    if (!rear)
        front = rear = q;
    else
    {
        rear->next = q;
        rear = q;
    }
}
// Scoate un nod din coadă
Node *dequeue()
{
    if (!front)
        return NULL;
    PQueue q = front;
    Node *t = front->elem;
    front = front->next;
    if (!front)
        rear = NULL;
    free(q);
    return t;
}

void free_queue()
{
    while (!isEmptyQueue())
    {
        PQueue q = front;
        front = front->next;
        free(q);
    }
    rear = NULL;
}

void parcurgeNivel(Node *root, FILE *out)
{
    if (!root)
    {
        fprintf(out, "arbore vid\n");
        return;
    }

    initQueue();
    enqueue(root);

    int nivel = 1, urm_nivel = 0;

    while (!isEmptyQueue())
    {
        Node *t = dequeue();
        fprintf(out, "%d-%s", t->freq, t->name);
        nivel--;

        if (t->left)
        {
            enqueue(t->left);
            urm_nivel++;
        }
        if (t->right)
        {
            enqueue(t->right);
            urm_nivel++;
        }

        if (nivel == 0)
        {
            fprintf(out, "\n"); // sfârșit de nivel
            nivel = urm_nivel;
            urm_nivel = 0;
        }
        else
        {
            fprintf(out, " "); // spațiu între noduri pe același nivel
        }
    }

    free_queue(); // 🧹 eliberăm coada
}

int main(int argc, char *argv[])
{
    if (argc != 4)
        return 1;
    FILE *in = fopen(argv[2], "r");
    FILE *out = fopen(argv[3], "w");

    int n;
    fscanf(in, "%d", &n);

    MinHeap heap;
    heap.size = 0;
    heap.capacity = n;
    heap.data = malloc(heap.capacity * sizeof(Node *));

    for (int i = 0; i < n; i++)
    {
        Node *s = malloc(sizeof(Node));
        fscanf(in, "%d %s", &s->freq, s->name);
        s->left = s->right = NULL;
        insert(&heap, s);
    }

    Node *root = create_tree(&heap);

    if (strcmp(argv[1], "-c1") == 0)
        parcurgeNivel(root, out);

    else if (strcmp(argv[1], "-c2") == 0)
    {
        int nr_codif;
        fscanf(in, "%d", &nr_codif);
        fgetc(in);

        for (int i = 0; i < nr_codif; i++)
        {
            char buffer[1000];
            fgets(buffer, sizeof(buffer), in);
            int len = strlen(buffer);
            if (len > 0 && buffer[len - 1] == '\n')
                buffer[len - 1] = '\0';

            Node *copie = root;
            for (int j = 0; buffer[j]; j++)
            {
                int x = buffer[j] - '0'; // transform din char in int
                if (x == 0)
                    copie = copie->left;
                else
                    copie = copie->right;

                if (copie->left == NULL && copie->right == NULL)
                {
                    fprintf(out, "%s ", copie->name);
                    copie = root;
                }
            }
            fprintf(out, "\n");
        }
    }

    else if (strcmp(argv[1], "-c3") == 0)
    {
        int nr_sateliti;
        fscanf(in, "%d", &nr_sateliti);
        fgetc(in); // consuma \n
        char satelit[15];

        for (int i = 0; i < nr_sateliti; i++)
        {
            char path[100] = "";
            fscanf(in, "%s", satelit);
            if (find_path(root, satelit, path))
            {
                fprintf(out, "%s", path);
            }
        }
    }

    else if (strcmp(argv[1], "-c4") == 0)
    {
        int nr_sateliti;
        fscanf(in, "%d", &nr_sateliti);
        fgetc(in);

        char sat[100], path1[100], path2[100];
        path1[0] = '\0';
        // Citește primul satelit și setează path1
        fscanf(in, "%s", sat);
        find_path(root, sat, path1);
        // Compară cu restul sateliților
        for (int i = 1; i < nr_sateliti; i++) // începe de la 1, deoarece primul e deja procesat
        {
            fscanf(in, "%s", sat);
            path2[0] = '\0';
            find_path(root, sat, path2);

            int j = 0;
            while (path1[j] && path2[j] && path1[j] == path2[j])
                j++;
            path1[j] = '\0'; // scurtează la calea comună ex "abcd\0fgh"
        }
        // Parcurge arborele doar pe path1 și oprește la cel mai mic parinte comun
        Node *copie = root;
        for (int i = 0; path1[i]; i++)
        {
            if (path1[i] == '0')
                copie = copie->left;
            else if (path1[i] == '1')
                copie = copie->right;
        }

        fprintf(out, "%s", copie->name);
    }

    fclose(in);
    fclose(out);
    free_tree(root);
    free(heap.data);
    return 0;
}
