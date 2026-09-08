#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Data;

typedef struct {
    void (*accept)(void*);
    Data data;
} Element;

typedef struct {
    void (*visit)(void*);
} Visitor;

void accept(Element* e, Visitor* v) {
    e->accept(e);
}

void visitInt(Element* e) {
    printf("Visited int: %d\n", ((Data*)e->data.value)->value);
}

void visitDouble(Element* e) {
    printf("Visited double: %f\n", ((double*)e->data.value));
}

Element* createIntElement(int value) {
    Element* e = (Element*)malloc(sizeof(Element));
    e->data.value = malloc(sizeof(Data));
    ((Data*)e->data.value)->value = value;
    e->accept = visitInt;
    return e;
}

Element* createDoubleElement(double value) {
    Element* e = (Element*)malloc(sizeof(Element));
    e->data.value = malloc(sizeof(double));
    *((double*)e->data.value) = value;
    e->accept = visitDouble;
    return e;
}

int main() {
    srand(time(NULL));
    int type = rand() % 2;

    Element* e;
    if (type == 0) {
        e = createIntElement(rand() % 100);
    } else {
        e = createDoubleElement((double)rand() / RAND_MAX * 100.0);
    }

    Visitor* v = (Visitor*)malloc(sizeof(Visitor));
    v->visit = visitInt;

    accept(e, v);

    free(e->data.value);
    free(e);
    free(v);

    return 0;
}