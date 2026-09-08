#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

int main() {
    srand(time(NULL));

    // Create instance of Singleton
    Singleton* singleton = getInstance();

    // Print the data from Singleton instance
    printf("Data from Singleton instance: %d\n", singleton->data);

    return 0;
}