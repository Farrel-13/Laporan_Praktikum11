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
