#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
#define MAX_NUM 100

// Singleton instance
static int* unique_instance = NULL;

// Function to get the singleton instance
int* get_unique_instance() {
    if (unique_instance == NULL) {
        unique_instance = (int*)malloc(sizeof(int));
        *unique_instance = rand() % MAX_NUM;
    }
    return unique_instance;
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    int* instance = get_unique_instance();
    printf("Random number from Singleton: %d\n", *instance);

    return 0;
}