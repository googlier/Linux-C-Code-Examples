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
        instance->data = rand() % 100;
    }
    return instance;
}

// Function to generate random numbers
int generateRandomNumber(int min, int max) {
    return min + rand() % (max - min + 1);
}

int main() {
    srand(time(0));

    struct Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    int randomNum = generateRandomNumber(1, 100);
    printf("Random Number: %d\n", randomNum);

    return 0;
}