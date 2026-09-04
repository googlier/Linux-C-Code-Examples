#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct Singleton {
    int data;
} Singleton;

static Singleton *instance = NULL;
static int instance_count = 0;

Singleton* getSingleton(int value) {
    if (instance == NULL && instance_count < MAX_INSTANCE) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        if (instance != NULL) {
            instance->data = value;
            instance_count++;
        }
    }
    return instance;
}

void setSingletonData(int value) {
    if (instance != NULL) {
        instance->data = value;
    }
}

int getSingletonData() {
    if (instance != NULL) {
        return instance->data;
    }
    return -1;
}

// Problem: Generate and display a random number between 1 and 100 using Singleton Design Pattern

int main() {
    srand(time(NULL));
    int random_number = rand() % 100 + 1;

    Singleton* singleton = getSingleton(random_number);
    if (singleton != NULL) {
        printf("Random Number: %d\n", getSingletonData());
    } else {
        printf("Failed to create Singleton instance.\n");
    }

    return 0;
}