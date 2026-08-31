#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
    int (*increment)(struct Singleton*);
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = 0;
        instance->increment = (int (*)(struct Singleton*))increment;
    }
    return instance;
}

int increment(Singleton* self) {
    return ++self->value;
}

int main() {
    srand(time(NULL));
    int n = rand() % 10 + 1;
    Singleton* singleton = getInstance();

    for (int i = 0; i < n; i++) {
        printf("Current value: %d\n", singleton->increment(singleton));
    }

    free(singleton);
    return 0;
}