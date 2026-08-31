#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Singleton Design Pattern
typedef struct {
    int data[MAX];
    int count;
    int *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->count = 0;
        instance->instance = instance;
    }
    return instance;
}

void addData(int value) {
    Singleton* s = getInstance();
    if (s->count < MAX) {
        s->data[s->count++] = value;
    }
}

void printData() {
    Singleton* s = getInstance();
    for (int i = 0; i < s->count; i++) {
        printf("%d ", s->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        addData(rand() % 100);
    }
    printData();
    return 0;
}