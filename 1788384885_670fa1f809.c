#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
static int* singleton_instance = NULL;

int* get_instance() {
    if (singleton_instance == NULL) {
        singleton_instance = (int*)malloc(sizeof(int));
        *singleton_instance = rand() % 100; // Initialize with a random value
    }
    return singleton_instance;
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    int* instance = get_instance();
    printf("Random number: %d\n", *instance);
    return 0;
}