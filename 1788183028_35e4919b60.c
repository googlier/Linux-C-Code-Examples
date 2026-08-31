#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton

// Singleton instance
static int* singleton_instance = NULL;

// Function to get the singleton instance
int* get_singleton_instance() {
    if (singleton_instance == NULL) {
        singleton_instance = (int*)malloc(sizeof(int));
        *singleton_instance = rand();
    }
    return singleton_instance;
}

// Main function
int main() {
    srand(time(NULL));

    int* instance1 = get_singleton_instance();
    int* instance2 = get_singleton_instance();

    if (instance1 == instance2) {
        printf("Singleton instance is working correctly.\n");
        printf("Instance value: %d\n", *instance1);
    } else {
        printf("Singleton pattern is not working correctly.\n");
    }

    free(instance1);
    return 0;
}