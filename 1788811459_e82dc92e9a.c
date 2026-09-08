#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

#define SINGLETON_INSTANCE(obj) ((obj)->instance)

typedef struct {
    int value;
    void (*print)(void*);
} Singleton;

static Singleton* instance = NULL;

Singleton* getSingletonInstance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->print = &printSingletonValue;
    }
    return instance;
}

void printSingletonValue(void* obj) {
    Singleton* s = (Singleton*)obj;
    printf("Singleton Value: %d\n", s->value);
}

int main() {
    srand(time(NULL));

    Singleton* s1 = getSingletonInstance();
    s1->print(s1);

    Singleton* s2 = getSingletonInstance();
    s2->print(s2);

    if (s1 == s2) {
        printf("Singleton instance is same\n");
    } else {
        printf("Singleton instance is not same\n");
    }

    return 0;
}