#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton design pattern
static struct {
    int data;
    int initialized;
} SingletonInstance = {0, 0};

int getSingletonData() {
    if (!SingletonInstance.initialized) {
        SingletonInstance.data = rand() % 1000;
        SingletonInstance.initialized = 1;
    }
    return SingletonInstance.data;
}

void setSingletonData(int value) {
    SingletonInstance.data = value;
    SingletonInstance.initialized = 1;
}

int main() {
    srand(time(NULL));
    int array[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100;
    }

    int max = array[0];
    for (int i = 1; i < ARRAY_SIZE; i++) {
        if (array[i] > max) {
            max = array[i];
        }
    }

    setSingletonData(max);

    printf("The maximum value in the array is: %d\n", getSingletonData());

    return 0;
}