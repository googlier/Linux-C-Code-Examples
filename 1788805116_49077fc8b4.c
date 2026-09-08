#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void* SingletonGetInstance();

typedef struct {
    int value;
} Singleton;

Singleton* instance = NULL;

void* SingletonGetInstance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

int main() {
    srand(time(NULL));

    void* ptr1 = SingletonGetInstance();
    void* ptr2 = SingletonGetInstance();

    if (ptr1 == ptr2) {
        printf("Same instance\n");
        printf("Value: %d\n", ((Singleton*)ptr1)->value);
    } else {
        printf("Different instances\n");
    }

    return 0;
}