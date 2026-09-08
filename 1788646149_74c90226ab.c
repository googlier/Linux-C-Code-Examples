#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Factory Design Pattern
typedef struct {
    void (*generate)(int[], int);
} ArrayGenerator;

void randomArray(int arr[], int size) {
    srand(time(0));
    for(int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

void reverseArray(int arr[], int size) {
    int start = 0;
    int end = size - 1;
    while(start < end) {
        int temp = arr[start];
        arr[start] = arr[end];
        arr[end] = temp;
        start++;
        end--;
    }
}

ArrayGenerator* createGenerator(char* type) {
    if(strcmp(type, "random") == 0) {
        ArrayGenerator* gen = (ArrayGenerator*)malloc(sizeof(ArrayGenerator));
        gen->generate = randomArray;
        return gen;
    } else if(strcmp(type, "reverse") == 0) {
        ArrayGenerator* gen = (ArrayGenerator*)malloc(sizeof(ArrayGenerator));
        gen->generate = reverseArray;
        return gen;
    }
    return NULL;
}

int main() {
    ArrayGenerator* gen = createGenerator("random");
    int arr[ARRAY_SIZE];
    gen->generate(arr, ARRAY_SIZE);

    printf("Generated array: ");
    for(int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    gen->generate(arr, ARRAY_SIZE);

    printf("Processed array: ");
    for(int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    free(gen);
    return 0;
}