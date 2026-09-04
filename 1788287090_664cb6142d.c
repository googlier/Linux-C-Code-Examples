#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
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
    srand(time(NULL));

    Singleton* instance1 = getInstance();
    Singleton* instance2 = getInstance();

    printf("Instance1 data: %d\n", instance1->data);
    printf("Instance2 data: %d\n", instance2->data);

    if (instance1 == instance2) {
        printf("Singleton pattern is working!\n");
    } else {
        printf("Singleton pattern is not working!\n");
    }

    free(instance1);
    return 0;
}