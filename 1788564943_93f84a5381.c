#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

// Singleton instance
static struct Singleton *instance = NULL;

// Singleton structure
struct Singleton {
    int data;
};

// Get Singleton instance
struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = 0;
    }
    return instance;
}

// Set data in Singleton
void setData(int data) {
    getInstance()->data = data;
}

// Get data from Singleton
int getData() {
    return getInstance()->data;
}

// Main function
int main() {
    srand(time(NULL));
    int randomData = rand() % 100;
    setData(randomData);
    printf("Random data: %d\n", getData());
    return 0;
}