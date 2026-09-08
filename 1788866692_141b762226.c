#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton *instance = NULL;

struct Singleton {
    int data;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        if (instance == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            exit(1);
        }
        instance->data = rand();
    }
    return instance;
}

// Function to print the singleton data
void printData() {
    struct Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);
}

int main() {
    srand(time(NULL));
    printData();
    printData();
    return 0;
}