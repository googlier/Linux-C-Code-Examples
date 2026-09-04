#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Design Pattern: Singleton
// Ensures a class has only one instance and provides a global point of access to it.

// Singleton instance
int* singleton_instance = NULL;

// Function to get the singleton instance
int* get_singleton_instance() {
    if (singleton_instance == NULL) {
        singleton_instance = (int*)malloc(sizeof(int));
        *singleton_instance = rand() % MAX;
    }
    return singleton_instance;
}

// Function to reset the singleton instance
void reset_singleton_instance() {
    if (singleton_instance != NULL) {
        free(singleton_instance);
        singleton_instance = NULL;
    }
}

int main() {
    srand(time(NULL));

    // Get the singleton instance
    int* instance = get_singleton_instance();
    printf("Singleton instance value: %d\n", *instance);

    // Reset the singleton instance
    reset_singleton_instance();
    printf("Singleton instance after reset: %s\n", (singleton_instance == NULL) ? "NULL" : "Not NULL");

    return 0;
}