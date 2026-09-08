#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

static int instance_count = 0;

void* SingletonGetInstance(void) {
    if (instance_count >= MAX_INSTANCE) {
        printf("Instance limit reached\n");
        return NULL;
    }
    instance_count++;
    return (void*)1;
}

// Problem: Implement a function to generate a random number between 1 and 100
void GenerateRandomNumber(void* instance) {
    srand(time(NULL));
    int random_number = rand() % 100 + 1;
    printf("Random Number: %d\n", random_number);
}

int main() {
    void* instance = SingletonGetInstance();
    if (instance != NULL) {
        GenerateRandomNumber(instance);
    }
    return 0;
}