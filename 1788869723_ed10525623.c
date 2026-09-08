#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct {
    int *data;
    int count;
} Singleton;

Singleton* Singleton getInstance() {
    static Singleton instance;
    if (instance.data == NULL) {
        instance.data = malloc(SIZE * sizeof(int));
        instance.count = 0;
    }
    return &instance;
}

void Singleton addData(int value) {
    Singleton *s = getInstance();
    if (s->count < SIZE) {
        s->data[s->count++] = value;
    }
}

void Singleton printData() {
    Singleton *s = getInstance();
    for (int i = 0; i < s->count; i++) {
        printf("%d ", s->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 15; i++) {
        addData(rand() % 100);
    }
    printData();
    return 0;
}