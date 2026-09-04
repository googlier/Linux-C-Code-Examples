#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = 0;
    }
    return instance;
}

// Factory Design Pattern
typedef struct {
    void (*create)(int*);
} Factory;

void createInteger(int* num) {
    *num = rand() % 100;
}

Factory factory = {createInteger};

int main() {
    srand(time(NULL));

    int randomArray[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        factory.create(&randomArray[i]);
    }

    Singleton* singleton = getInstance();
    singleton->value = randomArray[0];

    printf("Singleton Value: %d\n", singleton->value);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", randomArray[i]);
    }
    printf("\n");

    return 0;
}