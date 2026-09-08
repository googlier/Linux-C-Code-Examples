#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Pattern
static int* instance = NULL;

int* getInstance() {
    if (instance == NULL) {
        instance = malloc(sizeof(int) * SIZE);
        srand(time(NULL));
        for (int i = 0; i < SIZE; i++) {
            instance[i] = rand() % 100;
        }
    }
    return instance;
}

// Factory Method Pattern
typedef struct {
    void (*generate)(int*);
} Generator;

void generateRandom(int* arr) {
    for (int i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100;
    }
}

Generator* createRandomGenerator() {
    static Generator generator = { generateRandom };
    return &generator;
}

int main() {
    // Using Singleton Pattern
    int* singletonArray = getInstance();
    printf("Singleton Array: ");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", singletonArray[i]);
    }
    printf("\n");

    // Using Factory Method Pattern
    Generator* factoryGenerator = createRandomGenerator();
    int factoryArray[SIZE];
    factoryGenerator->generate(factoryArray);
    printf("Factory Array: ");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", factoryArray[i]);
    }
    printf("\n");

    return 0;
}