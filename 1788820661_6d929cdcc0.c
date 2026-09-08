#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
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
    srand(time(NULL));
    Singleton* instance1 = getInstance();
    Singleton* instance2 = getInstance();

    printf("Data in instance1: %d\n", instance1->data);
    printf("Data in instance2: %d\n", instance2->data);

    if (instance1 == instance2) {
        printf("Both instances point to the same memory location\n");
    } else {
        printf("Instances point to different memory locations\n");
    }

    free(instance1);
    free(instance2);

    return 0;
}