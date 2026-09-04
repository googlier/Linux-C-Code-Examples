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
        instance->data = 0;
    }
    return instance;
}

void setSingletonData(int value) {
    getInstance()->data = value;
}

int getSingletonData() {
    return getInstance()->data;
}

// Function to generate a random number
int generateRandomNumber(int min, int max) {
    return rand() % (max - min + 1) + min;
}

int main() {
    srand(time(NULL));

    // Using Singleton to store a random number
    int randomValue = generateRandomNumber(1, 100);
    setSingletonData(randomValue);

    printf("Random Value: %d\n", getSingletonData());

    return 0;
}