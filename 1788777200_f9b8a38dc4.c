#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    struct Singleton *instance;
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

void destroyInstance(Singleton* instance) {
    free(instance);
}

int main() {
    srand(time(NULL));

    Singleton* s1 = getInstance();
    printf("Random data from Singleton: %d\n", s1->data);

    Singleton* s2 = getInstance();
    printf("Same random data from Singleton: %d\n", s2->data);

    destroyInstance(s1);

    return 0;
}