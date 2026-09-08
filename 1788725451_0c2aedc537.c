#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern

// Singleton instance
static struct Singleton* instance = NULL;

// Singleton struct
struct Singleton {
    int data;
};

// Function to get the Singleton instance
struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = 0;
    }
    return instance;
}

// Function to set data in the Singleton
void setData(int data) {
    getInstance()->data = data;
}

// Function to get data from the Singleton
int getData() {
    return getInstance()->data;
}

int main() {
    srand(time(0));

    // Set random data in Singleton
    setData(rand() % 100);

    // Get data from Singleton
    int data = getData();

    printf("Data in Singleton: %d\n", data);

    return 0;
}