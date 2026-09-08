#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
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
    srand(time(0));
    Singleton* s1 = getInstance();
    Singleton* s2 = getInstance();

    printf("Value of Singleton: %d\n", s1->value);
    printf("Is s1 and s2 the same instance? %s\n", (s1 == s2) ? "Yes" : "No");

    return 0;
}