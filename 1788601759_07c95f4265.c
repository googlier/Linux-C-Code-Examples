#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        if (instance == NULL) {
            printf("Memory allocation failed\n");
            exit(1);
        }
        instance->value = rand() % 100; // Random value between 0 and 99
        instance->instance = instance;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    Singleton* s1 = getInstance();
    Singleton* s2 = getInstance();

    if (s1 == s2) {
        printf("Singleton works: Both pointers point to the same instance\n");
    } else {
        printf("Singleton failed\n");
    }

    printf("Value in Singleton instance: %d\n", s1->value);

    free(s1); // Free the allocated memory

    return 0;
}