#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Factory Design Pattern
typedef struct {
    void (*generate)(int arr[], int size);
} Generator;

void generateRandom(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

void generateSorted(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = i * 10;
    }
}

Generator* getGenerator(char* type) {
    if (strcmp(type, "random") == 0) {
        Generator* generator = malloc(sizeof(Generator));
        generator->generate = generateRandom;
        return generator;
    } else if (strcmp(type, "sorted") == 0) {
        Generator* generator = malloc(sizeof(Generator));
        generator->generate = generateSorted;
        return generator;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    char type[10];
    printf("Enter generator type (random/sorted): ");
    scanf("%s", type);

    Generator* generator = getGenerator(type);
    if (generator == NULL) {
        printf("Invalid generator type\n");
        return 1;
    }

    int arr[ARRAY_SIZE];
    generator->generate(arr, ARRAY_SIZE);

    printf("Generated array:\n");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    free(generator);
    return 0;
}