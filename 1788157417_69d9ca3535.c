#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int data;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = rand() % 100; // Initialize data with a random number
    }
    return instance;
}

void displayData() {
    struct Singleton* singleton = getInstance();
    printf("Data: %d\n", singleton->data);
}

int main() {
    srand(time(0)); // Seed for random number generation

    displayData(); // First call to getInstance
    displayData(); // Second call to getInstance

    return 0;
}