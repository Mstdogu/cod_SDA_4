#include "arbore_binar.h"

/* ================= UTILITARE ================= */

void clearInputBuffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {}
}

void citesteComputer(Computer* c) {
    printf("Model: ");
    fgets(c->model, STR, stdin);
    c->model[strcspn(c->model, "\n")] = '\0';

    printf("Procesor: ");
    fgets(c->procesor, STR, stdin);
    c->procesor[strcspn(c->procesor, "\n")] = '\0';

    printf("Memoria (GB): ");
    scanf("%d", &c->memoria);

    printf("Viteza procesorului (GHz): ");
    scanf("%f", &c->viteza);

    printf("Pret: ");
    scanf("%f", &c->pret);

    clearInputBuffer();
}

void afiseazaComputer(Computer c) {
    printf("Model: %s | Procesor: %s | Memorie: %d GB | Viteza: %.2f GHz | Pret: %.2f\n",
           c.model, c.procesor, c.memoria, c.viteza, c.pret);
}

Nod* creareNod(Computer c) {
    Nod* nou = (Nod*)malloc(sizeof(Nod));
    if (!nou) {
        printf("Eroare la alocarea memoriei!\n");
        exit(1);
    }
    nou->info = c;
    nou->st = NULL;
    nou->dr = NULL;
    return nou;
}

/* ================= COADA ================= */

void initQueue(Queue* q) {
    q->front = q->rear = NULL;
}

int isQueueEmpty(Queue* q) {
    return q->front == NULL;
}

void enqueue(Queue* q, Nod* x) {
    QNode* nou = (QNode*)malloc(sizeof(QNode));
    if (!nou) {
        printf("Eroare la alocarea memoriei pentru coada!\n");
        exit(1);
    }
    nou->data = x;
    nou->next = NULL;

    if (q->rear == NULL) {
        q->front = q->rear = nou;
    } else {
        q->rear->next = nou;
        q->rear = nou;
    }
}

Nod* dequeue(Queue* q) {
    if (isQueueEmpty(q)) return NULL;

    QNode* temp = q->front;
    Nod* x = temp->data;

    q->front = q->front->next;
    if (q->front == NULL)
        q->rear = NULL;

    free(temp);
    return x;
}

/* ================= STIVA ================= */

void initStack(Stack* s) {
    s->top = NULL;
}

int isStackEmpty(Stack* s) {
    return s->top == NULL;
}

void push(Stack* s, Nod* x) {
    SNode* nou = (SNode*)malloc(sizeof(SNode));
    if (!nou) {
        printf("Eroare la alocarea memoriei pentru stiva!\n");
        exit(1);
    }
    nou->data = x;
    nou->next = s->top;
    s->top = nou;
}

Nod* pop(Stack* s) {
    if (isStackEmpty(s)) return NULL;

    SNode* temp = s->top;
    Nod* x = temp->data;
    s->top = s->top->next;
    free(temp);
    return x;
}

Nod* peek(Stack* s) {
    if (isStackEmpty(s)) return NULL;
    return s->top->data;
}

/* ================= CREAREA ARBORELUI ================= */

Nod* creareArboreInteractive() {
    Computer c;
    printf("\nIntroduceti informatia pentru radacina:\n");
    citesteComputer(&c);

    Nod* rad = creareNod(c);

    Queue q;
    initQueue(&q);
    enqueue(&q, rad);

    while (!isQueueEmpty(&q)) {
        Nod* curent = dequeue(&q);
        int opt;

        printf("\nNod curent: %s\n", curent->info.model);

        printf("Exista fiu stang pentru %s? (1-da / 0-nu): ", curent->info.model);
        scanf("%d", &opt);
        clearInputBuffer();

        if (opt == 1) {
            Computer cs;
            printf("Introduceti informatia pentru fiul stang al nodului %s:\n", curent->info.model);
            citesteComputer(&cs);
            curent->st = creareNod(cs);
            enqueue(&q, curent->st);
        }

        printf("Exista fiu drept pentru %s? (1-da / 0-nu): ", curent->info.model);
        scanf("%d", &opt);
        clearInputBuffer();

        if (opt == 1) {
            Computer cd;
            printf("Introduceti informatia pentru fiul drept al nodului %s:\n", curent->info.model);
            citesteComputer(&cd);
            curent->dr = creareNod(cd);
            enqueue(&q, curent->dr);
        }
    }

    return rad;
}

/* ================= AFISARE ================= */

/* varianta cu coada - in latime */
void afisareLatime(Nod* rad) {
    if (rad == NULL) {
        printf("Arborele este gol.\n");
        return;
    }

    Queue q;
    initQueue(&q);
    enqueue(&q, rad);

    printf("\n=== Afisare in latime ===\n");

    while (!isQueueEmpty(&q)) {
        Nod* curent = dequeue(&q);

        printf("Adresa nod curent: %p\n", (void*)curent);
        printf("Adresa fiu stang : %p\n", (void*)curent->st);
        printf("Adresa fiu drept : %p\n", (void*)curent->dr);
        afiseazaComputer(curent->info);
        printf("------------------------------------------\n");

        if (curent->st) enqueue(&q, curent->st);
        if (curent->dr) enqueue(&q, curent->dr);
    }
}

/* varianta cu stiva - in adancime (preordine: radacina-stanga-dreapta) */
void afisareAdancime(Nod* rad) {
    if (rad == NULL) {
        printf("Arborele este gol.\n");
        return;
    }

    Stack s;
    initStack(&s);
    push(&s, rad);

    printf("\n=== Afisare in adancime ===\n");

    while (!isStackEmpty(&s)) {
        Nod* curent = pop(&s);

        printf("Adresa nod curent: %p\n", (void*)curent);
        printf("Adresa fiu stang : %p\n", (void*)curent->st);
        printf("Adresa fiu drept : %p\n", (void*)curent->dr);
        afiseazaComputer(curent->info);
        printf("------------------------------------------\n");

        /* intai dreapta, apoi stanga -> ca sa se prelucreze stanga prima */
        if (curent->dr) push(&s, curent->dr);
        if (curent->st) push(&s, curent->st);
    }
}

/* ================= CAUTARE ================= */

Nod* cautaNodLatime(Nod* rad, const char* modelCautat) {
    if (rad == NULL) return NULL;

    Queue q;
    initQueue(&q);
    enqueue(&q, rad);

    while (!isQueueEmpty(&q)) {
        Nod* curent = dequeue(&q);

        if (strcmp(curent->info.model, modelCautat) == 0)
            return curent;

        if (curent->st) enqueue(&q, curent->st);
        if (curent->dr) enqueue(&q, curent->dr);
    }

    return NULL;
}

Nod* cautaNodAdancime(Nod* rad, const char* modelCautat) {
    if (rad == NULL) return NULL;

    Stack s;
    initStack(&s);
    push(&s, rad);

    while (!isStackEmpty(&s)) {
        Nod* curent = pop(&s);

        if (strcmp(curent->info.model, modelCautat) == 0)
            return curent;

        if (curent->dr) push(&s, curent->dr);
        if (curent->st) push(&s, curent->st);
    }

    return NULL;
}

/* ================= NUMAR NODURI ================= */

int numarNoduriLatime(Nod* rad) {
    if (rad == NULL) return 0;

    int cnt = 0;
    Queue q;
    initQueue(&q);
    enqueue(&q, rad);

    while (!isQueueEmpty(&q)) {
        Nod* curent = dequeue(&q);
        cnt++;

        if (curent->st) enqueue(&q, curent->st);
        if (curent->dr) enqueue(&q, curent->dr);
    }

    return cnt;
}

int numarNoduriAdancime(Nod* rad) {
    if (rad == NULL) return 0;

    int cnt = 0;
    Stack s;
    initStack(&s);
    push(&s, rad);

    while (!isStackEmpty(&s)) {
        Nod* curent = pop(&s);
        cnt++;

        if (curent->dr) push(&s, curent->dr);
        if (curent->st) push(&s, curent->st);
    }

    return cnt;
}

/* ================= INALTIME ================= */

/* inaltime pe niveluri, cu queue */
int inaltimeArbore(Nod* rad) {
    if (rad == NULL) return 0;

    Queue q;
    initQueue(&q);
    enqueue(&q, rad);

    int inaltime = 0;

    while (!isQueueEmpty(&q)) {
        int nivelCount = 0;

        QNode* temp = q.front;
        while (temp) {
            nivelCount++;
            temp = temp->next;
        }

        while (nivelCount--) {
            Nod* curent = dequeue(&q);

            if (curent->st) enqueue(&q, curent->st);
            if (curent->dr) enqueue(&q, curent->dr);
        }

        inaltime++;
    }

    return inaltime;
}

/* ================= MODIFICARE ================= */

int modificaNod(Nod* rad, const char* modelCautat) {
    Nod* p = cautaNodLatime(rad, modelCautat);
    if (p == NULL) return 0;

    printf("\nNod gasit. Introduceti noile date:\n");
    citesteComputer(&p->info);
    return 1;
}

/* ================= ELIBERARE MEMORIE ================= */
/* postordine iterativa cu 2 stive */

void elibereazaArbore(Nod** rad) {
    if (rad == NULL || *rad == NULL) {
        printf("Arborele este deja gol.\n");
        return;
    }

    Stack s1, s2;
    initStack(&s1);
    initStack(&s2);

    push(&s1, *rad);

    while (!isStackEmpty(&s1)) {
        Nod* curent = pop(&s1);
        push(&s2, curent);

        if (curent->st) push(&s1, curent->st);
        if (curent->dr) push(&s1, curent->dr);
    }

    while (!isStackEmpty(&s2)) {
        Nod* curent = pop(&s2);
        free(curent);
    }

    *rad = NULL;
    printf("Memoria arborelui a fost eliberata.\n");
}