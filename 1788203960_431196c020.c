#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern to generate random numbers
typedef struct {
    int value;
} RandomNumberGenerator;

RandomNumberGenerator* get_random_number_generator() {
    static RandomNumberGenerator instance;
    static int initialized = 0;
    if (!initialized) {
        srand(time(NULL));
        instance.value = rand();
        initialized = 1;
    }
    return &instance;
}

// Factory design pattern to create array of random numbers
typedef struct {
    int* numbers;
    int size;
} RandomNumberArray;

RandomNumberArray* create_random_number_array(int size) {
    RandomNumberArray* array = (RandomNumberArray*)malloc(sizeof(RandomNumberArray));
    array->numbers = (int*)malloc(size * sizeof(int));
    array->size = size;
    for (int i = 0; i < size; i++) {
        array->numbers[i] = (*get_random_number_generator()).value % 100;
    }
    return array;
}

// Decorator design pattern to add functionality to the array
typedef struct {
    RandomNumberArray* array;
} RandomNumberArrayDecorator;

void print_random_number_array(RandomNumberArrayDecorator* decorator) {
    for (int i = 0; i < decorator->array->size; i++) {
        printf("%d ", decorator->array->numbers[i]);
    }
    printf("\n");
}

int main() {
    int size = 5;
    RandomNumberArray* array = create_random_number_array(size);
    RandomNumberArrayDecorator decorator = {array};
    print_random_number_array(&decorator);
    free(array->numbers);
    free(array);
    return 0;
}