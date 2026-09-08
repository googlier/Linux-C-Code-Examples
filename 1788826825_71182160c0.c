#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    Singleton* s1 = getInstance();
    Singleton* s2 = getInstance();

    if (s1 == s2) {
        printf("Both pointers point to the same instance\n");
        printf("Data: %d\n", s1->data);
    } else {
        printf("Error: Instances are not the same\n");
    }

    free(s1);
    free(s2);

    return 0;
}