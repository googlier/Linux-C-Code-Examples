#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

// Singleton structure
typedef struct {
    int data;
} Singleton;

// Static instance of Singleton
static Singleton* instance = NULL;

// Function to get the instance of Singleton
Singleton* getInstance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        if (instance == NULL) {
            printf("Memory allocation failed\n");
            exit(1);
        }
        instance->data = 0;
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
    int randomData = rand() % 100;
    setData(randomData);
    printf("Data: %d\n", getData());
    return 0;
}