#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        if (instance != NULL) {
            instance->data = rand() % MAX;
            instance->instance = instance;
        }
    }
    return instance;
}

int main() {
    srand(time(0));

    Singleton *singleton1 = getInstance();
    Singleton *singleton2 = getInstance();

    printf("Data in Singleton 1: %d\n", singleton1->data);
    printf("Data in Singleton 2: %d\n", singleton2->data);

    if (singleton1 == singleton2) {
        printf("Both Pointers Point to the Same Instance\n");
    } else {
        printf("Error: Pointers Point to Different Instances\n");
    }

    free(singleton1);
    free(singleton2);

    return 0;
}