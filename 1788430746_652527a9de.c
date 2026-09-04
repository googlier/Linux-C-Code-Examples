#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCE 1

typedef struct {
    int value;
    int count;
} Singleton;

Singleton* instance[MAX_INSTANCE];

Singleton* getInstance() {
    static int initialized = 0;
    if (!initialized) {
        instance[0] = (Singleton*)malloc(sizeof(Singleton));
        if (instance[0] == NULL) {
            return NULL;
        }
        instance[0]->value = rand() % 100;
        instance[0]->count = 1;
        initialized = 1;
    } else {
        instance[0]->count++;
    }
    return instance[0];
}

void freeInstance() {
    for (int i = 0; i < MAX_INSTANCE; i++) {
        if (instance[i] != NULL) {
            free(instance[i]);
            instance[i] = NULL;
        }
    }
}

int main() {
    srand(time(NULL));

    Singleton* s1 = getInstance();
    Singleton* s2 = getInstance();

    printf("Value from s1: %d\n", s1->value);
    printf("Value from s2: %d\n", s2->value);

    printf("Count from s1: %d\n", s1->count);
    printf("Count from s2: %d\n", s2->count);

    freeInstance();

    return 0;
}