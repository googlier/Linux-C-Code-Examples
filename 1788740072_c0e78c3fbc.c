#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Design pattern: Singleton
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % MAX;
        instance->instance = instance;
    }
    return instance;
}

void printData() {
    Singleton* singleton = getInstance();
    printf("Data: %d\n", singleton->data);
}

int main() {
    srand(time(NULL));
    printData();
    printData();
    printData();
    return 0;
}