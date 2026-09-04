#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
#define MAX_INSTANCE 1

typedef struct {
    int value;
} Singleton;

Singleton* instance = NULL;
int count = 0;

Singleton* getInstance() {
    if (instance == NULL && count < MAX_INSTANCE) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        count++;
    }
    return instance;
}

// Factory design pattern
typedef struct {
    void (*createInstance)();
} Factory;

Factory factory = {getInstance};

void* createObject() {
    return factory.createInstance();
}

int main() {
    srand(time(NULL));

    Singleton* s1 = (Singleton*)createObject();
    Singleton* s2 = (Singleton*)createObject();

    printf("Singleton value: %d\n", s1->value);
    printf("Singleton value: %d\n", s2->value);

    if (s1 == s2) {
        printf("Both pointers point to the same instance\n");
    } else {
        printf("Both pointers point to different instances\n");
    }

    free(s1);
    free(s2);

    return 0;
}