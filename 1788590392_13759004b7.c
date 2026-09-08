#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

int main() {
    srand(time(NULL));

    Singleton* s1 = getInstance();
    Singleton* s2 = getInstance();

    printf("Singleton value: %d\n", s1->value);
    printf("s1 and s2 are the same instance: %s\n", (s1 == s2) ? "Yes" : "No");

    return 0;
}