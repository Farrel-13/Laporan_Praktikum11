
# <h1 align="center">Laporan Praktikum Modul 14 - GRAPH    </h1>

<p align="center">Muhammad Farrel Argiyanto - 109082500018</p>

## Dasar Teori

Graph merupakan struktur data non-linear yang terdiri atas himpunan tidak kosong dari simpul (*node* atau *vertex*) serta garis penghubung antar simpul yang disebut sisi (*edge*). Berdasarkan arah sisi penghubungnya, graph dibedakan menjadi *Directed Graph* (graph berarah), di mana setiap sisi memiliki arah keterhubungan tertentu dari satu simpul ke simpul lain, dan *Undirected Graph* (graph tidak berarah), di mana sisi menghubungkan dua simpul secara dua arah tanpa arah khusus. Dua simpul dikatakan bertetangga apabila terhubung langsung oleh sebuah sisi, dan pada sisi juga dapat ditambahkan bobot atau nilai tertentu seperti jarak maupun biaya.

Dalam pemrograman, keterhubungan antar simpul pada graph dapat direpresentasikan menggunakan matriks ketetanggaan (*adjacency matrix*), baik melalui *array* dua dimensi maupun *multi linked list*. Representasi *multi linked list* banyak digunakan karena sifatnya yang dinamis terhadap perubahan jumlah simpul maupun sisi, di mana setiap node simpul dapat menyimpan informasi, status kunjungan (*visited*), pointer ke daftar sisi pertamanya (*firstEdge*), serta pointer ke node berikutnya (*Next*). Selain itu, pada graph berarah dengan urutan parsial dikenal pula konsep *topological sort* untuk menyusun elemen ke dalam urutan linear sesuai ketergantungan pendahulunya (*predecessor* dan *successor*).

Untuk menelusuri simpul-simpul di dalam graph, terdapat dua metode utama, yaitu *Breadth First Search* (BFS) dan *Depth First Search* (DFS). BFS menelusuri graph secara melebar per level atau kedalaman (*depth*) dimulai dari simpul awal dengan bantuan struktur data *queue* (antrean), sedangkan DFS menelusuri graph secara mendalam dengan mengunjungi simpul lalu menelusuri cabangnya secara rekursif atau menggunakan struktur data *stack* (tumpukan).

## Guided

### 1. Implementasi Graph

#### a. File `graph.h`

```cpp
#ifndef GRAPH_H
#define GRAPH_H
#include <iostream>

using namespace std;

typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode {
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge {
    adrNode Node;
    adrEdge Next;
};

struct Graph {
    adrNode First;
};

void CreateGraph(Graph &G);
adrNode AlokasiNode(infoGraph data);
adrEdge AlokasiEdge(adrNode nodeTujuan);
void InsertNode(Graph &G, infoGraph data);
adrNode FindNode(Graph G, infoGraph data);
void ConnectNode(Graph &G, infoGraph info1, infoGraph info2);
void DisconnectNode(adrNode node1, adrNode node2);
void DeleteNode(Graph &G, infoGraph X);
void PrintInfoGraph(Graph G);
void ResetVisited(Graph &G);
void PrintBFS(Graph G, infoGraph StartInfo);
void PrintDFS(Graph G, infoGraph StartInfo);

#endif
```

#### b. File `graph.cpp`

```cpp
#include "graph.h"
#include <iostream>
#include <queue> //library queue untuk BFS
#include <stack> //library stack untuk DFS

using namespace std;

// prosedur untuk mengeset first dari graph sebagai NULL
void CreateGraph(Graph &G)
{
    G.First = NULL;
}

// alokasi Node baru
adrNode AlokasiNode(infoGraph data)
{
    adrNode nodeBaru = new ElmNode;
    nodeBaru->info = data;
    nodeBaru->visited = 0; // isinya 0/1
    nodeBaru->firstEdge = NULL;
    nodeBaru->Next = NULL;
    return nodeBaru;
}

// alokasi Edge baru
adrEdge AlokasiEdge(adrNode nodeTujuan)
{
    adrEdge edgeBaru = new ElmEdge;
    edgeBaru->Node = nodeTujuan;
    edgeBaru->Next = NULL;
    return edgeBaru;
}

// Menambahkan Node ke dalam Graph
void InsertNode(Graph &G, infoGraph data)
{
    adrNode nodeBaru = AlokasiNode(data);
    if (G.First == NULL)
    {
        G.First = nodeBaru;
    }
    else
    {
        // konsepnya insert last
        adrNode nodeBantu = G.First;
        while (nodeBantu->Next != NULL)
        {
            nodeBantu = nodeBantu->Next;
        }
        nodeBantu->Next = nodeBaru;
    }
}

// function untuk mencari alamat Node berdasarkan infonya
adrNode FindNode(Graph G, infoGraph data)
{
    adrNode nodeBantu = G.First;
    while (nodeBantu != NULL)
    {
        if (nodeBantu->info == data)
        {
            return nodeBantu;
        }
        nodeBantu = nodeBantu->Next;
    }
    return NULL;
}

// prosedur untuk menghubungkan dua Node (Undirected Graph)
void ConnectNode(Graph &G, infoGraph info1, infoGraph info2)
{
    adrNode node1 = FindNode(G, info1);
    adrNode node2 = FindNode(G, info2);

    if (node1 != NULL && node2 != NULL)
    {
        // Hubungkan node1 ke node2
        adrEdge Edge1 = AlokasiEdge(node2);
        Edge1->Next = node1->firstEdge; // Insert First pada list edge
        node1->firstEdge = Edge1;

        // Hubungkan node2 ke node1 (Karena Undirected/Bolak-balik)
        adrEdge Edge2 = AlokasiEdge(node1);
        Edge2->Next = node2->firstEdge;
        node2->firstEdge = Edge2;
    }
    else
    {
        cout << "Node tidak ditemukan!" << endl;
    }
}

// prosedur untuk memutuskan hubungan dua node
void DisconnectNode(adrNode node1, adrNode node2)
{
    if (node1 != NULL && node2 != NULL)
    {
        adrEdge edgeBantu = node1->firstEdge;
        adrEdge PrevE = NULL;

        // Cari edge yang mengarah ke node2 di dalam list milik node1
        while (edgeBantu != NULL && edgeBantu->Node != node2)
        {
            PrevE = edgeBantu;
            edgeBantu = edgeBantu->Next;
        }

        if (edgeBantu != NULL)
        { // jika Edge ditemukan
            if (PrevE == NULL)
            {
                // Hapus edge pertama
                node1->firstEdge = edgeBantu->Next;
            }
            else
            {
                // Hapus edge di tengah/akhir
                PrevE->Next = edgeBantu->Next;
            }
            delete edgeBantu;
        }
    }
}

// prosedur untuk menghapus Node X beserta semua edge yang berhubungan dengannya
void DeleteNode(Graph &G, infoGraph X)
{
    // 1. Cari Node yang akan dihapus (nodeHapus)
    adrNode nodeHapus = FindNode(G, X);
    if (nodeHapus == NULL)
    {
        cout << "Node tidak ditemukan." << endl;
        return;
    }

    // 2. Hapus semua Edge yang MENGARAH ke nodeHapus (Incoming Edges)
    // cek setiap node di graph, apakah punya edge ke nodeHapus
    adrNode nodeLainnya = G.First;
    while (nodeLainnya != NULL)
    {
        DisconnectNode(nodeLainnya, nodeHapus); // putus hubungan nodeLainnya ke nodeHapus
        nodeLainnya = nodeLainnya->Next;
    }

    // 3. Hapus semua Edge yang KELUAR dari nodeHapus (Outgoing Edges)
    // Deallokasi list edge milik nodeHapus
    adrEdge edgeBantu = nodeHapus->firstEdge;
    while (edgeBantu != NULL)
    {
        adrEdge tempE = edgeBantu;
        edgeBantu = edgeBantu->Next;
        delete tempE;
    }
    nodeHapus->firstEdge = NULL;

    // 4. Hapus nodeHapus dari List Utama Graph
    if (G.First == nodeHapus)
    {
        // jika nodeHapus di awal
        G.First = nodeHapus->Next;
    }
    else
    {
        // jika nodeHapus di tengah/akhir
        adrNode nodeBantu = G.First;
        while (nodeBantu->Next != nodeHapus)
        {
            nodeBantu = nodeBantu->Next;
        }
        nodeBantu->Next = nodeHapus->Next;
    }

    // 5. delete nodeHapus
    delete nodeHapus;
}

// Menampilkan isi Graph (Adjacency List)
void PrintInfoGraph(Graph G)
{
    adrNode nodeBantu = G.First;
    while (nodeBantu != NULL)
    {
        cout << "Node " << nodeBantu->info << " terhubung ke: ";
        adrEdge edgeBantu = nodeBantu->firstEdge;
        while (edgeBantu != NULL)
        {
            cout << edgeBantu->Node->info << " "; // Akses info dari node tujuan
            edgeBantu = edgeBantu->Next;
        }
        cout << endl;
        nodeBantu = nodeBantu->Next;
    }
}

// Reset status visited sebelum traversal
void ResetVisited(Graph &G)
{
    adrNode nodeReset = G.First;
    while (nodeReset != NULL)
    {
        nodeReset->visited = 0;
        nodeReset = nodeReset->Next;
    }
}

// traversal Breadth First Search / BFS (Menggunakan Queue)
void PrintBFS(Graph G, infoGraph StartInfo)
{
    ResetVisited(G);
    adrNode StartNode = FindNode(G, StartInfo);

    if (StartNode == NULL)
        return;

    queue<adrNode> Qyu;

    // Enqueue start
    Qyu.push(StartNode);
    StartNode->visited = 1;

    cout << "BFS Traversal: ";
    while (!Qyu.empty())
    {
        adrNode nodeBantu = Qyu.front();
        Qyu.pop();
        cout << nodeBantu->info << " - ";

        // Cek semua tetangga atau edge nya
        adrEdge edgeBantu = nodeBantu->firstEdge;
        while (edgeBantu != NULL)
        {
            if (edgeBantu->Node->visited == 0)
            {
                edgeBantu->Node->visited = 1;
                Qyu.push(edgeBantu->Node);
            }
            edgeBantu = edgeBantu->Next;
        }
    }
    cout << endl;
}

// Traversal Depth First Search / DFS (Menggunakan Stack)
void PrintDFS(Graph G, infoGraph StartInfo)
{
    ResetVisited(G);
    adrNode StartNode = FindNode(G, StartInfo);

    if (StartNode == NULL)
        return;

    stack<adrNode> Stak;

    Stak.push(StartNode);

    cout << "DFS Traversal: ";
    while (!Stak.empty())
    {
        adrNode nodeBantu = Stak.top();
        Stak.pop();

        if (nodeBantu->visited == 0)
        {
            nodeBantu->visited = 1;
            cout << nodeBantu->info << " - ";

            // masukkan tetangga ke stack
            adrEdge edgeBantu = nodeBantu->firstEdge;
            while (edgeBantu != NULL)
            {
                if (edgeBantu->Node->visited == 0)
                {
                    Stak.push(edgeBantu->Node);
                }
                edgeBantu = edgeBantu->Next;
            }
        }
    }
    cout << endl;
}
```
#### c. File `main.cpp`

```cpp
#include "graph.h"
#include <iostream>
#include <queue>
#include <stack>
using namespace std;

int main()
{
    Graph G;
    CreateGraph(G);

    InsertNode(G, 'A');
    InsertNode(G, 'B');
    InsertNode(G, 'C');
    InsertNode(G, 'D');
    InsertNode(G, 'E');
    InsertNode(G, 'F');

    // Hubungkan antar node
    ConnectNode(G, 'A', 'B');
    ConnectNode(G, 'A', 'D');
    ConnectNode(G, 'B', 'C');
    ConnectNode(G, 'D', 'C');
    ConnectNode(G, 'B', 'E');
    ConnectNode(G, 'C', 'E');
    ConnectNode(G, 'C', 'F');
    ConnectNode(G, 'E', 'F');

    cout << "=== REPRESENTASI ADJACENCY LIST ===" << endl;
    PrintInfoGraph(G);
    cout << endl;

    cout << "=== HASIL TRAVERSAL ==" << endl;
    PrintBFS(G, 'A');
    PrintDFS(G, 'A');
    cout << endl;

    cout << "=== HAPUS NODE E ===" << endl;
    DeleteNode(G, 'E');
    if (FindNode(G, 'E') == NULL)
    {
        cout << "Node E berhasil terhapus" << endl;
    }
    else
    {
        cout << "Node E tidak berhasil terhapus" << endl;
    }
    cout << endl;

    cout << "=== REPRESENTASI ADJACENCY LIST ===" << endl;
    PrintInfoGraph(G);
    cout << endl;

    cout << "=== HASIL TRAVERSAL ===" << endl;
    PrintBFS(G, 'A');
    PrintDFS(G, 'A');
    return 0;
}

```

### Penjelasan Program

Program ini mengimplementasikan struktur data Multi Linked List (MLL) berbasis doubly linked list untuk mengelola data kategori makanan sebagai node induk (*parent*) dan data menu makanan sebagai node anak (*child*). Pada file `mll.h`, didefinisikan struktur `DataMakanan` (`idMakanan`, `namaMakanan`, `harga`), `KategoriMakanan` (`idKategori`, `namaKategori`), `nodeChild`, `listAnak`, `nodeParent`, dan `listInduk`, serta dideklarasikan prototipe fungsi dan prosedur pengelolaan list. File `mll.cpp` berisi implementasi operasi dasar seperti `isEmptyInduk()`, `isEmptyAnak()`, `createListInduk()`, `createListAnak()`, alokasi serta dealokasi node, penyisipan (`insertFirstParent`, `insertLastParent`, `insertAfterParent`, `insertFirstChild`, `insertLastChild`, `insertAfterChild`), penghapusan (`deleteFirstParent`, `deleteLastParent`, `deleteAfterParent`, `deleteFirstChild`, `deleteLastChild`, `deleteAfterChild`, `hapusListInduk`, `hapusListAnak`) yang otomatis menghapus list anak saat node induk dihapus, pencarian dan pembaruan data berdasarkan ID (`findParentByID`, `updateDataParentByID`, `findChildByID`, `updateDataChildByID`), serta fungsi pencetakan (`printStrukturMLL`, `printListInduk`, `printListAnak`). Sementara itu, file `main.cpp` menguji keseluruhan alur pengelolaan menu restoran mulai dari pembuatan list induk dan anak, penampilan struktur MLL awal, pencarian data berdasarkan ID, pembaruan nama kategori serta nama dan harga makanan, hingga penghapusan elemen anak dan parent beserta tampilan akhir menu.

# Unguided

## 1. Implementasi ADT Graph Tidak Berarah (`graph.h`, `graph.cpp`, dan `main.cpp`)

Pada latihan nomor 1, dibuat ADT Graph tidak berarah berbasis multi linked list dengan tipe data `char` (`infoGraph`) melalui file `graph.h`, `graph.cpp`, dan `main.cpp`. Implementasi mencakup pembuatan graph kosong, penyisipan node simpul, penghubungan dua node secara dua arah (undirected), serta penampilan informasi keterhubungan setiap node sesuai ilustrasi graph.

### a. File `graph.h`

```cpp
#ifndef GRAPH_H
#define GRAPH_H

#define Nil NULL

typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode {
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge {
    adrNode Node;
    adrEdge Next;
};

struct Graph {
    adrNode first;
};

void CreateGraph(Graph &G);
adrNode AllocateNode(infoGraph X);
adrEdge AllocateEdge(adrNode N);
void InsertNode(Graph &G, infoGraph X);
adrNode FindNode(Graph G, infoGraph X);
void ConnectNode(adrNode N1, adrNode N2);
void PrintInfoGraph(Graph G);

#endif

```

### b. File `graph.cpp`

```cpp
#include <iostream>
#include "graph.h"

using namespace std;

void CreateGraph(Graph &G) {
    G.first = Nil;
}

adrNode AllocateNode(infoGraph X) {
    adrNode P = new ElmNode;
    P->info = X;
    P->visited = 0;
    P->firstEdge = Nil;
    P->Next = Nil;
    return P;
}

adrEdge AllocateEdge(adrNode N) {
    adrEdge E = new ElmEdge;
    E->Node = N;
    E->Next = Nil;
    return E;
}

void InsertNode(Graph &G, infoGraph X) {
    adrNode P = AllocateNode(X);
    if (G.first == Nil) {
        G.first = P;
    } else {
        adrNode last = G.first;
        while (last->Next != Nil) {
            last = last->Next;
        }
        last->Next = P;
    }
}

adrNode FindNode(Graph G, infoGraph X) {
    adrNode P = G.first;
    while (P != Nil) {
        if (P->info == X) {
            return P;
        }
        P = P->Next;
    }
    return Nil;
}

void ConnectNode(adrNode N1, adrNode N2) {
    if (N1 != Nil && N2 != Nil) {
        adrEdge E1 = AllocateEdge(N2);
        if (N1->firstEdge == Nil) {
            N1->firstEdge = E1;
        } else {
            adrEdge last = N1->firstEdge;
            while (last->Next != Nil) {
                last = last->Next;
            }
            last->Next = E1;
        }

        adrEdge E2 = AllocateEdge(N1);
        if (N2->firstEdge == Nil) {
            N2->firstEdge = E2;
        } else {
            adrEdge last = N2->firstEdge;
            while (last->Next != Nil) {
                last = last->Next;
            }
            last->Next = E2;
        }
    }
}

void PrintInfoGraph(Graph G) {
    adrNode P = G.first;
    while (P != Nil) {
        cout << "Node " << P->info << " terhubung dengan: ";
        adrEdge E = P->firstEdge;
        if (E == Nil) {
            cout << "-";
        } else {
            while (E != Nil) {
                cout << E->Node->info << " ";
                E = E->Next;
            }
        }
        cout << endl;
        P = P->Next;
    }
}

```

### c. File `main.cpp`

```cpp
#include <iostream>
#include "graph.h"

using namespace std;

int main() {
    Graph G;
    CreateGraph(G);

    InsertNode(G, 'A');
    InsertNode(G, 'B');
    InsertNode(G, 'C');
    InsertNode(G, 'D');
    InsertNode(G, 'E');
    InsertNode(G, 'F');
    InsertNode(G, 'G');
    InsertNode(G, 'H');

    adrNode A = FindNode(G, 'A');
    adrNode B = FindNode(G, 'B');
    adrNode C = FindNode(G, 'C');
    adrNode D = FindNode(G, 'D');
    adrNode E = FindNode(G, 'E');
    adrNode F = FindNode(G, 'F');
    adrNode G_node = FindNode(G, 'G');
    adrNode H = FindNode(G, 'H');

    ConnectNode(A, B);
    ConnectNode(A, C);
    ConnectNode(B, D);
    ConnectNode(B, E);
    ConnectNode(C, F);
    ConnectNode(C, G_node);
    ConnectNode(D, H);
    ConnectNode(E, H);
    ConnectNode(F, H);
    ConnectNode(G_node, H);

    cout << "=== Informasi Ketetanggaan Graph ===" << endl;
    PrintInfoGraph(G);

    return 0;
}

```

### Output Unguided 1

#### Output 1

![Screenshot Output 1](https://github.com/Farrel-13/Laporan_Praktikum11/blob/main/output/output01.png?raw=true)

Program ini mengimplementasikan struktur data Graph tidak berarah menggunakan representasi multi linked list untuk menyimpan simpul bertipe karakter (char). Pada file graph.h, didefinisikan tipe infoGraph, pointer adrNode dan adrEdge, struktur ElmNode yang menyimpan informasi simpul, status visited, pointer firstEdge, dan pointer Next, serta struktur ElmEdge dan Graph. File graph.cpp memuat implementasi CreateGraph() untuk menginisialisasi graph kosong, AllocateNode() dan AllocateEdge() untuk mengalokasikan memori simpul dan sisi, InsertNode() untuk menambahkan node baru, FindNode() untuk mencari alamat node berdasarkan nilainya, ConnectNode() untuk menghubungkan dua node secara dua arah, serta PrintInfoGraph() untuk menampilkan daftar tetangga setiap node. Sementara itu, file main.cpp membentuk graph dari simpul A hingga H sesuai ilustrasi pada modul dan menampilkan keterhubungan antar simpul ke layar.

---

## 2. Penelusuran Graph Menggunakan Depth First Search (`PrintDFS`)

Pada latihan nomor 2, ditambahkan prosedur `PrintDFS(Graph G, adrNode N)` pada ADT Graph untuk menelusuri seluruh simpul secara mendalam (Depth First Search) mulai dari simpul awal `N` menggunakan stack manual berbasis linked list tanpa library `<stack>`.

### a. File `graph.h`

```cpp
#ifndef GRAPH_H
#define GRAPH_H

#define Nil NULL

typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode {
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge {
    adrNode Node;
    adrEdge Next;
};

struct Graph {
    adrNode first;
};

struct ElmStack {
    adrNode data;
    ElmStack *next;
};

void CreateGraph(Graph &G);
adrNode AllocateNode(infoGraph X);
adrEdge AllocateEdge(adrNode N);
void InsertNode(Graph &G, infoGraph X);
adrNode FindNode(Graph G, infoGraph X);
void ConnectNode(adrNode N1, adrNode N2);
void PrintInfoGraph(Graph G);
void ResetVisited(Graph &G);
void PrintDFS(Graph G, adrNode N);

#endif

```

### b. File `graph.cpp`

```cpp
#include <iostream>
#include "graph.h"

using namespace std;

static void pushManual(ElmStack *&top, adrNode val) {
    ElmStack *baru = new ElmStack;
    baru->data = val;
    baru->next = top;
    top = baru;
}

static adrNode popManual(ElmStack *&top) {
    if (top == Nil) {
        return Nil;
    }
    ElmStack *hapus = top;
    adrNode val = hapus->data;
    top = top->next;
    delete hapus;
    return val;
}

static bool isEmptyManual(ElmStack *top) {
    return top == Nil;
}

void CreateGraph(Graph &G) {
    G.first = Nil;
}

adrNode AllocateNode(infoGraph X) {
    adrNode P = new ElmNode;
    P->info = X;
    P->visited = 0;
    P->firstEdge = Nil;
    P->Next = Nil;
    return P;
}

adrEdge AllocateEdge(adrNode N) {
    adrEdge E = new ElmEdge;
    E->Node = N;
    E->Next = Nil;
    return E;
}

void InsertNode(Graph &G, infoGraph X) {
    adrNode P = AllocateNode(X);
    if (G.first == Nil) {
        G.first = P;
    } else {
        adrNode last = G.first;
        while (last->Next != Nil) {
            last = last->Next;
        }
        last->Next = P;
    }
}

adrNode FindNode(Graph G, infoGraph X) {
    adrNode P = G.first;
    while (P != Nil) {
        if (P->info == X) {
            return P;
        }
        P = P->Next;
    }
    return Nil;
}

void ConnectNode(adrNode N1, adrNode N2) {
    if (N1 != Nil && N2 != Nil) {
        adrEdge E1 = AllocateEdge(N2);
        if (N1->firstEdge == Nil) {
            N1->firstEdge = E1;
        } else {
            adrEdge last = N1->firstEdge;
            while (last->Next != Nil) {
                last = last->Next;
            }
            last->Next = E1;
        }

        adrEdge E2 = AllocateEdge(N1);
        if (N2->firstEdge == Nil) {
            N2->firstEdge = E2;
        } else {
            adrEdge last = N2->firstEdge;
            while (last->Next != Nil) {
                last = last->Next;
            }
            last->Next = E2;
        }
    }
}

void PrintInfoGraph(Graph G) {
    adrNode P = G.first;
    while (P != Nil) {
        cout << "Node " << P->info << " terhubung dengan: ";
        adrEdge E = P->firstEdge;
        if (E == Nil) {
            cout << "-";
        } else {
            while (E != Nil) {
                cout << E->Node->info << " ";
                E = E->Next;
            }
        }
        cout << endl;
        P = P->Next;
    }
}

void ResetVisited(Graph &G) {
    adrNode P = G.first;
    while (P != Nil) {
        P->visited = 0;
        P = P->Next;
    }
}

void PrintDFS(Graph G, adrNode N) {
    if (N == Nil) {
        return;
    }
    ResetVisited(G);
    ElmStack *top = Nil;
    pushManual(top, N);

    while (!isEmptyManual(top)) {
        adrNode X = popManual(top);

        if (X->visited == 0) {
            X->visited = 1;
            cout << X->info << " ";

            adrEdge E = X->firstEdge;
            while (E != Nil) {
                if (E->Node->visited == 0) {
                    pushManual(top, E->Node);
                }
                E = E->Next;
            }
        }
    }
    cout << endl;
}

```

### c. File `main.cpp`

```cpp
#include <iostream>
#include "graph.h"

using namespace std;

int main() {
    Graph G;
    CreateGraph(G);

    InsertNode(G, 'A');
    InsertNode(G, 'B');
    InsertNode(G, 'C');
    InsertNode(G, 'D');
    InsertNode(G, 'E');
    InsertNode(G, 'F');
    InsertNode(G, 'G');
    InsertNode(G, 'H');

    adrNode A = FindNode(G, 'A');
    adrNode B = FindNode(G, 'B');
    adrNode C = FindNode(G, 'C');
    adrNode D = FindNode(G, 'D');
    adrNode E = FindNode(G, 'E');
    adrNode F = FindNode(G, 'F');
    adrNode G_node = FindNode(G, 'G');
    adrNode H = FindNode(G, 'H');

    ConnectNode(A, B);
    ConnectNode(A, C);
    ConnectNode(B, D);
    ConnectNode(B, E);
    ConnectNode(C, F);
    ConnectNode(C, G_node);
    ConnectNode(D, H);
    ConnectNode(E, H);
    ConnectNode(F, H);
    ConnectNode(G_node, H);

    cout << "Hasil Penelusuran DFS dari Node A: ";
    PrintDFS(G, A);

    return 0;
}

```

### Output Unguided 2

#### Output 1

![Screenshot Output 1](https://github.com/Farrel-13/Laporan_Praktikum11/blob/main/output/output02.png?raw=true)

Program ini menambahkan metode penelusuran Depth First Search (DFS) pada ADT Graph tidak berarah menggunakan stack manual berbasis pointer. Pada file graph.h dan graph.cpp, didefinisikan struktur ElmStack serta operasi manual pushManual(), popManual(), dan isEmptyManual() tanpa bergantung pada pustaka standar stack, dilengkapi ResetVisited() untuk mengatur ulang status kunjungan simpul dan PrintDFS() untuk menampilkan urutan penelusuran mendalam mulai dari simpul awal. Sementara itu, file main.cpp memanggil PrintDFS(G, A) untuk menguji hasil penelusuran mulai dari node A.

---

## 3. Penelusuran Graph Menggunakan Breadth First Search (`PrintBFS`)

Pada latihan nomor 3, ditambahkan prosedur `PrintBFS(Graph G, adrNode N)` pada ADT Graph untuk menelusuri seluruh simpul secara melebar per level (Breadth First Search) mulai dari simpul awal `N` menggunakan queue manual berbasis linked list tanpa library `<queue>`.

### a. File `graph.h`

```cpp
#ifndef GRAPH_H
#define GRAPH_H

#define Nil NULL

typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode {
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge {
    adrNode Node;
    adrEdge Next;
};

struct Graph {
    adrNode first;
};

struct ElmStack {
    adrNode data;
    ElmStack *next;
};

struct ElmQueue {
    adrNode data;
    ElmQueue *next;
};

struct ManualQueue {
    ElmQueue *head;
    ElmQueue *tail;
};

void CreateGraph(Graph &G);
adrNode AllocateNode(infoGraph X);
adrEdge AllocateEdge(adrNode N);
void InsertNode(Graph &G, infoGraph X);
adrNode FindNode(Graph G, infoGraph X);
void ConnectNode(adrNode N1, adrNode N2);
void PrintInfoGraph(Graph G);
void ResetVisited(Graph &G);
void PrintDFS(Graph G, adrNode N);
void PrintBFS(Graph G, adrNode N);

#endif

```

### b. File `graph.cpp`

```cpp
#include <iostream>
#include "graph.h"

using namespace std;

static void pushManual(ElmStack *&top, adrNode val) {
    ElmStack *baru = new ElmStack;
    baru->data = val;
    baru->next = top;
    top = baru;
}

static adrNode popManual(ElmStack *&top) {
    if (top == Nil) {
        return Nil;
    }
    ElmStack *hapus = top;
    adrNode val = hapus->data;
    top = top->next;
    delete hapus;
    return val;
}

static bool isEmptyStackManual(ElmStack *top) {
    return top == Nil;
}

static void createQueueManual(ManualQueue &Q) {
    Q.head = Nil;
    Q.tail = Nil;
}

static bool isEmptyQueueManual(ManualQueue Q) {
    return Q.head == Nil;
}

static void enqueueManual(ManualQueue &Q, adrNode val) {
    ElmQueue *baru = new ElmQueue;
    baru->data = val;
    baru->next = Nil;
    if (isEmptyQueueManual(Q)) {
        Q.head = baru;
        Q.tail = baru;
    } else {
        Q.tail->next = baru;
        Q.tail = baru;
    }
}

static adrNode dequeueManual(ManualQueue &Q) {
    if (isEmptyQueueManual(Q)) {
        return Nil;
    }
    ElmQueue *hapus = Q.head;
    adrNode val = hapus->data;
    Q.head = Q.head->next;
    if (Q.head == Nil) {
        Q.tail = Nil;
    }
    delete hapus;
    return val;
}

void CreateGraph(Graph &G) {
    G.first = Nil;
}

adrNode AllocateNode(infoGraph X) {
    adrNode P = new ElmNode;
    P->info = X;
    P->visited = 0;
    P->firstEdge = Nil;
    P->Next = Nil;
    return P;
}

adrEdge AllocateEdge(adrNode N) {
    adrEdge E = new ElmEdge;
    E->Node = N;
    E->Next = Nil;
    return E;
}

void InsertNode(Graph &G, infoGraph X) {
    adrNode P = AllocateNode(X);
    if (G.first == Nil) {
        G.first = P;
    } else {
        adrNode last = G.first;
        while (last->Next != Nil) {
            last = last->Next;
        }
        last->Next = P;
    }
}

adrNode FindNode(Graph G, infoGraph X) {
    adrNode P = G.first;
    while (P != Nil) {
        if (P->info == X) {
            return P;
        }
        P = P->Next;
    }
    return Nil;
}

void ConnectNode(adrNode N1, adrNode N2) {
    if (N1 != Nil && N2 != Nil) {
        adrEdge E1 = AllocateEdge(N2);
        if (N1->firstEdge == Nil) {
            N1->firstEdge = E1;
        } else {
            adrEdge last = N1->firstEdge;
            while (last->Next != Nil) {
                last = last->Next;
            }
            last->Next = E1;
        }

        adrEdge E2 = AllocateEdge(N1);
        if (N2->firstEdge == Nil) {
            N2->firstEdge = E2;
        } else {
            adrEdge last = N2->firstEdge;
            while (last->Next != Nil) {
                last = last->Next;
            }
            last->Next = E2;
        }
    }
}

void PrintInfoGraph(Graph G) {
    adrNode P = G.first;
    while (P != Nil) {
        cout << "Node " << P->info << " terhubung dengan: ";
        adrEdge E = P->firstEdge;
        if (E == Nil) {
            cout << "-";
        } else {
            while (E != Nil) {
                cout << E->Node->info << " ";
                E = E->Next;
            }
        }
        cout << endl;
        P = P->Next;
    }
}

void ResetVisited(Graph &G) {
    adrNode P = G.first;
    while (P != Nil) {
        P->visited = 0;
        P = P->Next;
    }
}

void PrintDFS(Graph G, adrNode N) {
    if (N == Nil) {
        return;
    }
    ResetVisited(G);
    ElmStack *top = Nil;
    pushManual(top, N);

    while (!isEmptyStackManual(top)) {
        adrNode X = popManual(top);

        if (X->visited == 0) {
            X->visited = 1;
            cout << X->info << " ";

            adrEdge E = X->firstEdge;
            while (E != Nil) {
                if (E->Node->visited == 0) {
                    pushManual(top, E->Node);
                }
                E = E->Next;
            }
        }
    }
    cout << endl;
}

void PrintBFS(Graph G, adrNode N) {
    if (N == Nil) {
        return;
    }
    ResetVisited(G);
    ManualQueue Q;
    createQueueManual(Q);
    enqueueManual(Q, N);

    while (!isEmptyQueueManual(Q)) {
        adrNode X = dequeueManual(Q);

        if (X->visited == 0) {
            X->visited = 1;
            cout << X->info << " ";

            adrEdge E = X->firstEdge;
            while (E != Nil) {
                if (E->Node->visited == 0) {
                    enqueueManual(Q, E->Node);
                }
                E = E->Next;
            }
        }
    }
    cout << endl;
}

```

### c. File `main.cpp`

```cpp
#include <iostream>
#include "graph.h"

using namespace std;

int main() {
    Graph G;
    CreateGraph(G);

    InsertNode(G, 'A');
    InsertNode(G, 'B');
    InsertNode(G, 'C');
    InsertNode(G, 'D');
    InsertNode(G, 'E');
    InsertNode(G, 'F');
    InsertNode(G, 'G');
    InsertNode(G, 'H');

    adrNode A = FindNode(G, 'A');
    adrNode B = FindNode(G, 'B');
    adrNode C = FindNode(G, 'C');
    adrNode D = FindNode(G, 'D');
    adrNode E = FindNode(G, 'E');
    adrNode F = FindNode(G, 'F');
    adrNode G_node = FindNode(G, 'G');
    adrNode H = FindNode(G, 'H');

    ConnectNode(A, B);
    ConnectNode(A, C);
    ConnectNode(B, D);
    ConnectNode(B, E);
    ConnectNode(C, F);
    ConnectNode(C, G_node);
    ConnectNode(D, H);
    ConnectNode(E, H);
    ConnectNode(F, H);
    ConnectNode(G_node, H);

    cout << "Hasil Penelusuran DFS dari Node A: ";
    PrintDFS(G, A);

    cout << "Hasil Penelusuran BFS dari Node A: ";
    PrintBFS(G, A);

    return 0;
}

```

### Output Unguided 3

#### Output 1

![Screenshot Output 1](https://github.com/Farrel-13/Laporan_Praktikum11/blob/main/output/output03.png?raw=true)

Program ini melengkapi ADT Graph tidak berarah dengan metode penelusuran Breadth First Search (BFS) menggunakan queue manual berbasis pointer tanpa pustaka queue. Pada file graph.h dan graph.cpp, didefinisikan struktur ElmQueue dan ManualQueue beserta operasi createQueueManual(), isEmptyQueueManual(), enqueueManual(), dan dequeueManual() untuk menelusuri simpul secara melebar per level melalui PrintBFS(). Sementara itu, file main.cpp menjalankan PrintDFS(G, A) dan PrintBFS(G, A) pada graph yang sama agar perbedaan urutan penelusuran dapat diamati.


## Kesimpulan

Berdasarkan praktikum Modul 14 tentang Graph, dapat disimpulkan bahwa graph merupakan struktur data non-linear yang terdiri atas himpunan simpul (*node* atau *vertex*) dan sisi (*edge*) yang merepresentasikan keterhubungan antar data, baik secara berarah (*directed graph*) maupun tidak berarah (*undirected graph*). Dalam representasi dinamis menggunakan *multi linked list*, setiap simpul dapat menyimpan informasi, status kunjungan (*visited*), daftar sisi yang terhubung (*firstEdge*), serta pointer ke simpul berikutnya sehingga penambahan simpul maupun sisi dapat dilakukan secara fleksibel. Pada latihan praktikum, ADT graph tidak berarah diimplementasikan melalui operasi pembuatan graph, alokasi simpul dan sisi, penyisipan simpul, penghubungan dua simpul secara dua arah, serta penelusuran menggunakan metode *Depth First Search* (DFS) dengan bantuan *stack* manual dan *Breadth First Search* (BFS) dengan bantuan *queue* manual. Melalui seluruh rangkaian praktikum dan latihan tersebut, pemahaman mengenai konsep keterhubungan pada graph, representasi *multi linked list*, serta perbedaan urutan penelusuran mendalam (DFS) dan melebar (BFS) dapat ditingkatkan.

## Referensi

1. Tim Penyusun Laboratorium Informatika. (t.t.). Modul 14: Graph. Program Studi Informatika, Fakultas Informatika, Telkom University, hlm. 102–111.

2. Goodrich, M. T., Tamassia, R., & Mount, D. M. (2011). Data Structures and Algorithms in C++ (Edisi ke-2). John Wiley & Sons.

3. Malik, D. S. (2018). C++ Programming: From Problem Analysis to Program Design (Edisi ke-8). Cengage Learning.
