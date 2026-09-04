#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define a simple factory pattern for creating objects
typedef struct {
    void (*create)();
} ObjectFactory;

void Object1_create() {
    printf("Object 1 created\n");
}

void Object2_create() {
    printf("Object 2 created\n");
}

ObjectFactory factories[] = {
    {Object1_create},
    {Object2_create}
};

// Function to generate a random number between 0 and max
int rand_num(int max) {
    return rand() % (max + 1);
}

int main() {
    srand(time(0)); // Seed for random number generation
    int choice = rand_num(sizeof(factories) / sizeof(factories[0]) - 1);

    // Create an object using the factory pattern
    factories[choice].create();

    return 0;
}