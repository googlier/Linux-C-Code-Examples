#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void* clone(void* obj, size_t size) {
    void* copy = malloc(size);
    if (copy != NULL) {
        memcpy(copy, obj, size);
    }
    return copy;
}

typedef struct {
    int data;
    void* (*clone_func)(void*, size_t);
} Prototype;

void init_prototype(Prototype* p, int value) {
    p->data = value;
    p->clone_func = clone;
}

int main() {
    srand(time(NULL));

    Prototype p1;
    init_prototype(&p1, rand() % 100);

    Prototype p2;
    p2 = *(Prototype*)p1.clone_func(&p1, sizeof(p1));

    printf("Original: %d\n", p1.data);
    printf("Cloned: %d\n", p2.data);

    return 0;
}