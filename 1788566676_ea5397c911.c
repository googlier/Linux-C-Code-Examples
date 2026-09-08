#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

static Singleton* instance = NULL;
static int instance_count = 0;

Singleton* getInstance(int data) {
    if (instance_count >= MAX_INSTANCES) {
        printf("Singleton instance limit reached!\n");
        return NULL;
    }
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance_count++;
    }
    return instance;
}

// Function to generate random numbers
int generateRandomNumber(int min, int max) {
    return rand() % (max - min + 1) + min;
}

int main() {
    srand(time(0));

    // Generate random data
    int randomData = generateRandomNumber(1, 100);

    // Get singleton instance with random data
    Singleton* singletonInstance = getInstance(randomData);

    if (singletonInstance != NULL) {
        printf("Singleton instance created with data: %d\n", singletonInstance->data);
    }

    return 0;
}