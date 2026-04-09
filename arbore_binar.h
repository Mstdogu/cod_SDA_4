#ifndef ARBORE_BINAR_H
#define ARBORE_BINAR_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STR 100

typedef struct Computer {
    char model[STR];
    char procesor[STR];
    int memoria;
    float viteza;
    float pret;
} Computer;

typedef struct Nod {
    Computer info;
    struct Nod* st;
    struct Nod* dr;
} Nod;

/* ===== Structuri pentru COADA ===== */
typedef struct QNode {
    Nod* data;
    struct QNode* next;
} QNode;

typedef struct Queue {
    QNode* front;
    QNode* rear;
} Queue;

/* ===== Structuri pentru STIVA ===== */
typedef struct SNode {
    Nod* data;
    struct SNode* next;
} SNode;

typedef struct Stack {
    SNode* top;
} Stack;

/* ===== Functii pentru coada ===== */
void initQueue(Queue* q);
int isQueueEmpty(Queue* q);
void enqueue(Queue* q, Nod* x);
Nod* dequeue(Queue* q);

/* ===== Functii pentru stiva ===== */
void initStack(Stack* s);
int isStackEmpty(Stack* s);
void push(Stack* s, Nod* x);
Nod* pop(Stack* s);
Nod* peek(Stack* s);

/* ===== Functii pentru arbore ===== */
Nod* creareArboreInteractive();
Nod* creareNod(Computer c);

void afisareLatime(Nod* rad);
void afisareAdancime(Nod* rad);

Nod* cautaNodLatime(Nod* rad, const char* modelCautat);
Nod* cautaNodAdancime(Nod* rad, const char* modelCautat);

int numarNoduriLatime(Nod* rad);
int numarNoduriAdancime(Nod* rad);

int inaltimeArbore(Nod* rad);

int modificaNod(Nod* rad, const char* modelCautat);

void elibereazaArbore(Nod** rad);

/* utilitare */
void citesteComputer(Computer* c);
void afiseazaComputer(Computer c);
void clearInputBuffer(void);

#endif