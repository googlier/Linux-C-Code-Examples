#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int value;
} Element;

typedef struct {
    Element *elements;
    int size;
} Vector;

Vector* createVector(int size) {
    Vector *v = (Vector*)malloc(sizeof(Vector));
    v->elements = (Element*)malloc(size * sizeof(Element));
    v->size = size;
    return v;
}

void destroyVector(Vector *v) {
    free(v->elements);
    free(v);
}

void shuffle(Vector *v) {
    srand(time(NULL));
    for (int i = v->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Element temp = v->elements[i];
        v->elements[i] = v->elements[j];
        v->elements[j] = temp;
    }
}

int linearSearch(Vector *v, int target) {
    for (int i = 0; i < v->size; i++) {
        if (v->elements[i].value == target) {
            return i;
        }
    }
    return -1;
}

int main() {
    Vector *v = createVector(ARRAY_SIZE);
    for (int i = 0; i < ARRAY_SIZE; i++) {
        v->elements[i].value = i + 1;
    }
    shuffle(v);
    int target = 42;
    int index = linearSearch(v, target);
    if (index != -1) {
        printf("Element %d found at index %d\n", target, index);
    } else {
        printf("Element %d not found\n", target);
    }
    destroyVector(v);
    return 0;
}