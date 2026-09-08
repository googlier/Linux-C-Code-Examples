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
    srand(time(NULL));

    Singleton* instance1 = getInstance();
    Singleton* instance2 = getInstance();

    if (instance1 == instance2) {
        printf("Singleton instance is working correctly.\n");
    } else {
        printf("Singleton instance is not working correctly.\n");
    }

    printf("Data in singleton instance: %d\n", instance1->data);

    free(instance1); // Freeing the allocated memory to avoid memory leak

    return 0;
}