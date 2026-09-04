#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

int main() {
    srand(time(NULL));

    Singleton* s1 = getInstance();
    Singleton* s2 = getInstance();

    printf("s1->value = %d\n", s1->value);
    printf("s2->value = %d\n", s2->value);

    return 0;
}