#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Design Pattern: Singleton
// Ensure a class has only one instance and provide a global point of access to it.

// Singleton instance
int* shared_data = NULL;

// Function to get the singleton instance
int* get_shared_data() {
    if (shared_data == NULL) {
        shared_data = (int*)malloc(sizeof(int) * ARRAY_SIZE);
        for (int i = 0; i < ARRAY_SIZE; i++) {
            shared_data[i] = rand() % 100;
        }
    }
    return shared_data;
}

int main() {
    srand(time(NULL));

    // Get the singleton instance
    int* data = get_shared_data();

    // Use the singleton instance
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", data[i]);
    }
    printf("\n");

    // Free the allocated memory
    free(shared_data);

    return 0;
}