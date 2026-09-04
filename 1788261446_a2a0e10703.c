#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int value;
    struct Singleton *instance;
};

struct Singleton* getInstance() {
    static struct Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

int main() {
    srand(time(0));
    struct Singleton* s1 = getInstance();
    struct Singleton* s2 = getInstance();
    printf("Singleton value: %d\n", s1->value);
    printf("s1 == s2: %d\n", s1 == s2);
    return 0;
}