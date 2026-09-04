#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
static int instance_count = 0;
static void* singleton_instance = NULL;

void* getInstance() {
    if (instance_count < MAX_INSTANCES) {
        if (singleton_instance == NULL) {
            singleton_instance = malloc(sizeof(int));
            *singleton_instance = rand() % 100;
            instance_count++;
        }
    }
    return singleton_instance;
}

void freeInstance() {
    if (singleton_instance != NULL) {
        free(singleton_instance);
        singleton_instance = NULL;
        instance_count = 0;
    }
}

// Problem: Generate and print a random number between 1 and 100, ensuring the same number is not printed twice
int main() {
    srand(time(NULL));
    void* instance = getInstance();
    int* random_number = (int*)instance;
    printf("Random Number: %d\n", *random_number);
    freeInstance();
    return 0;
}