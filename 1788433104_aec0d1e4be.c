#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton

// Singleton instance
static int* instance = NULL;

// Singleton class
typedef struct {
    int data;
} Singleton;

// Singleton constructor
Singleton* Singleton_Create(int data) {
    if (instance == NULL) {
        instance = malloc(sizeof(Singleton));
        if (instance != NULL) {
            instance->data = data;
        }
    }
    return instance;
}

// Singleton destructor
void Singleton_Destroy() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Singleton method to get data
int Singleton_GetData() {
    if (instance != NULL) {
        return instance->data;
    }
    return -1; // Error case
}

// Random number generator
int Random_Number(int min, int max) {
    return min + rand() % (max - min + 1);
}

int main() {
    srand(time(NULL)); // Seed random number generator

    int randomData = Random_Number(1, 100); // Generate random data
    Singleton* singleton = Singleton_Create(randomData); // Create Singleton instance

    printf("Singleton data: %d\n", Singleton_GetData()); // Get data from Singleton

    Singleton_Destroy(); // Destroy Singleton instance

    return 0;
}