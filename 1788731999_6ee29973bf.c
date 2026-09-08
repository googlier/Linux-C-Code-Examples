#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

int main() {
    srand(time(0));
    Singleton* singletonInstance1 = getInstance();
    Singleton* singletonInstance2 = getInstance();

    if (singletonInstance1 == singletonInstance2) {
        printf("Singleton Pattern Verified!\n");
        printf("Data: %d\n", singletonInstance1->data);
    } else {
        printf("Singleton Pattern Failed!\n");
    }

    free(singletonInstance1);
    free(singletonInstance2);

    return 0;
}