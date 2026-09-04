#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.value = rand() % 100;
        instance.instance = &instance;
    }
    return instance.instance;
}

int main() {
    srand(time(NULL));
    Singleton* s = getInstance();
    printf("Singleton value: %d\n", s->value);
    return 0;
}