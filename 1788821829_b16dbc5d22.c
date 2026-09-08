#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int firstTime = 1;
    if (firstTime) {
        instance.value = rand() % SIZE;
        firstTime = 0;
    }
    return &instance;
}

// Factory Pattern
typedef struct {
    void (*generate)(int*);
} Generator;

void generateRandom(int* array) {
    for (int i = 0; i < SIZE; i++) {
        array[i] = rand() % SIZE;
    }
}

void generateSorted(int* array) {
    for (int i = 0; i < SIZE; i++) {
        array[i] = i;
    }
}

Generator* getGenerator(int type) {
    static Generator generators[2] = {
        {generateRandom},
        {generateSorted}
    };
    return &generators[type];
}

int main() {
    srand(time(NULL));

    int array[SIZE];
    Generator* generator = getGenerator(rand() % 2);

    generator->generate(array);

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    for (int i = 0; i < SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    return 0;
}