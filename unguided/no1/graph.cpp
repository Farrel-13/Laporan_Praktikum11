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
