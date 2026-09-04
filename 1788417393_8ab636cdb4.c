#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Factory pattern implementation
typedef struct {
    void (*generate)(int*);
} Generator;

void generateRandom(int* array) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100;
    }
}

void generateSorted(int* array) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = i * 10;
    }
}

Generator* createGenerator(char* type) {
    if (strcmp(type, "random") == 0) {
        Generator* gen = (Generator*)malloc(sizeof(Generator));
        gen->generate = generateRandom;
        return gen;
    } else if (strcmp(type, "sorted") == 0) {
        Generator* gen = (Generator*)malloc(sizeof(Generator));
        gen->generate = generateSorted;
        return gen;
    } else {
        return NULL;
    }
}

int main() {
    srand(time(NULL));
    char* type = "random"; // Change to "sorted" to test sorted array
    int array[ARRAY_SIZE];
    Generator* generator = createGenerator(type);

    if (generator != NULL) {
        generator->generate(array);
        for (int i = 0; i < ARRAY_SIZE; i++) {
            printf("%d ", array[i]);
        }
        printf("\n");
        free(generator);
    } else {
        printf("Invalid generator type\n");
    }

    return 0;
}