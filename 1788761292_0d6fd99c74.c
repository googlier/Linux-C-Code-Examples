#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getSingleton() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    Singleton* s1 = getSingleton();
    Singleton* s2 = getSingleton();
    
    printf("Value in Singleton instance: %d\n", s1->value);
    printf("Both s1 and s2 point to the same instance: %p == %p\n", s1, s2);
    
    return 0;
}