#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int value;
} Singleton;

Singleton* instance = NULL;

Singleton* getInstance() {
    if (instance == NULL && instance_count < MAX_INSTANCE) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand();
        instance_count++;
    }
    return instance;
}

int main() {
    srand(time(NULL));

    Singleton* s1 = getInstance();
    Singleton* s2 = getInstance();

    if (s1 == s2) {
        printf("Singleton works! Both pointers point to the same instance.\n");
    } else {
        printf("Singleton failed! Pointers do not point to the same instance.\n");
    }

    if (s1->value == s2->value) {
        printf("Singleton instance values are equal!\n");
    } else {
        printf("Singleton instance values are different!\n");
    }

    return 0;
}