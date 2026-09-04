#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int value;
    struct Singleton* getInstance() {
        if (instance == NULL) {
            instance = (struct Singleton*)malloc(sizeof(struct Singleton));
            instance->value = 0;
        }
        return instance;
    }
    void setValue(int v) {
        instance->value = v;
    }
    int getValue() {
        return instance->value;
    }
};

// Function to generate random number
int generateRandomNumber(int min, int max) {
    return (rand() % (max - min + 1)) + min;
}

int main() {
    srand(time(0));
    struct Singleton* singleton = Singleton::getInstance();
    int randomValue = generateRandomNumber(1, 100);
    singleton->setValue(randomValue);
    printf("Random Value: %d\n", singleton->getValue());
    return 0;
}