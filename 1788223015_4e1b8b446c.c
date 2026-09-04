#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

// Singleton instance
static struct Singleton* instance = NULL;

// Singleton structure
struct Singleton {
    int data;
};

// Get Singleton instance
struct Singleton* getSingleton() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        if (instance == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            exit(EXIT_FAILURE);
        }
        instance->data = rand() % 100;
    }
    return instance;
}

// Free Singleton instance
void freeSingleton() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Main function
int main() {
    srand(time(NULL));

    // Get Singleton instance
    struct Singleton* singleton = getSingleton();
    printf("Singleton data: %d\n", singleton->data);

    // Free Singleton instance
    freeSingleton();

    return 0;
}