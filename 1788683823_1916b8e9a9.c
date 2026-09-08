#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
static int instance_count = 0;
static void* singleton_instance = NULL;

void* create_singleton(void) {
    if (instance_count < MAX_INSTANCES) {
        singleton_instance = malloc(sizeof(void*));
        instance_count++;
    }
    return singleton_instance;
}

void destroy_singleton(void) {
    if (singleton_instance != NULL) {
        free(singleton_instance);
        singleton_instance = NULL;
        instance_count = 0;
    }
}

// Problem: Generate a random integer between 1 and 100 and print it
int main(void) {
    srand(time(NULL));
    int random_number = (rand() % 100) + 1;
    printf("Random Number: %d\n", random_number);
    return 0;
}