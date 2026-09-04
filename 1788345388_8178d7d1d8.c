#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

// Singleton structure
typedef struct {
    int data;
} Singleton;

// Global instance of Singleton
Singleton* instance = NULL;

// Function to get the instance of Singleton
Singleton* getInstance(int data) {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        if (instance == NULL) {
            exit(EXIT_FAILURE);
        }
        instance->data = data;
    }
    return instance;
}

// Function to set data in Singleton
void setData(Singleton* s, int data) {
    s->data = data;
}

// Function to get data from Singleton
int getData(Singleton* s) {
    return s->data;
}

// Main function to demonstrate Singleton
int main() {
    srand(time(NULL));

    int data = rand() % 100;
    Singleton* s = getInstance(data);

    printf("Initial data: %d\n", getData(s));

    data = rand() % 100;
    setData(s, data);

    printf("Updated data: %d\n", getData(s));

    free(s);

    return 0;
}