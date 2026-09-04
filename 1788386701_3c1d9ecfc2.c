#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int value;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

void freeInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

int main() {
    srand(time(0));
    
    struct Singleton* singleton1 = getInstance();
    printf("Singleton value: %d\n", singleton1->value);
    
    struct Singleton* singleton2 = getInstance();
    printf("Singleton value: %d\n", singleton2->value);
    
    if (singleton1 == singleton2) {
        printf("Same instance\n");
    } else {
        printf("Different instances\n");
    }
    
    freeInstance();
    
    return 0;
}