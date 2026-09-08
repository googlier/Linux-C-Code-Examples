#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
// Purpose: Ensure a class has only one instance and provide a global point of access to it

// Singleton instance
static struct Singleton* instance = NULL;

// Singleton structure
struct Singleton {
    int data;
};

// Function to get the instance of Singleton
struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        if (instance == NULL) {
            printf("Memory allocation failed\n");
            exit(1);
        }
        instance->data = rand();
    }
    return instance;
}

// Function to destroy the Singleton instance
void destroyInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

int main() {
    srand(time(NULL));

    // Get the Singleton instance
    struct Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    // Destroy the Singleton instance
    destroyInstance();

    return 0;
}