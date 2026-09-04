#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
// Singleton ensures a class has only one instance and provides a global point of access to it.

// Singleton structure
typedef struct {
    int data;
} Singleton;

// Global instance of Singleton
static Singleton* instance = NULL;

// Function to get the instance of Singleton
Singleton* getInstance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        if (instance != NULL) {
            instance->data = 0;
        }
    }
    return instance;
}

// Function to set data in Singleton
void setData(int data) {
    getInstance()->data = data;
}

// Function to get data from Singleton
int getData() {
    return getInstance()->data;
}

int main() {
    srand(time(NULL));

    // Set random data in Singleton
    setData(rand() % 100);

    // Print data from Singleton
    printf("Data in Singleton: %d\n", getData());

    return 0;
}