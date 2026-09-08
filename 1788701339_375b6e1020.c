#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
static int instance_count = 0;
static void* instance = NULL;

void* SingletonGetInstance() {
    if (instance_count < MAX_INSTANCES) {
        instance = malloc(sizeof(void*));
        instance_count++;
    }
    return instance;
}

void SingletonFreeInstance(void* obj) {
    if (instance == obj) {
        free(instance);
        instance = NULL;
        instance_count--;
    }
}

// Problem: Implement a random number generator that ensures each number is generated only once per session
int main() {
    srand(time(NULL));
    int num_elements = 10;
    int* numbers = (int*)malloc(num_elements * sizeof(int));
    
    for (int i = 0; i < num_elements; i++) {
        int random_number;
        do {
            random_number = rand() % num_elements;
        } while (numbers[random_number] != 0);
        numbers[random_number] = 1;
        printf("Random Number %d: %d\n", i + 1, random_number);
    }
    
    free(numbers);
    return 0;
}