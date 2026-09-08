#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int id;
    char *data;
} SingletonObject;

SingletonObject *singletonObjects[MAX_OBJECTS] = {NULL};
int objectCount = 0;

SingletonObject* getSingletonObject(int id, char *data) {
    for (int i = 0; i < objectCount; i++) {
        if (singletonObjects[i]->id == id) {
            return singletonObjects[i];
        }
    }
    if (objectCount < MAX_OBJECTS) {
        singletonObjects[objectCount] = (SingletonObject*)malloc(sizeof(SingletonObject));
        singletonObjects[objectCount]->id = id;
        singletonObjects[objectCount]->data = data;
        objectCount++;
        return singletonObjects[objectCount - 1];
    }
    return NULL;
}

void freeSingletonObjects() {
    for (int i = 0; i < objectCount; i++) {
        free(singletonObjects[i]->data);
        free(singletonObjects[i]);
    }
    objectCount = 0;
}

// Problem: Generate a random number between 1 and 100 and check if it's a prime number
int isPrime(int num) {
    if (num <= 1) return 0;
    for (int i = 2; i * i <= num; i++) {
        if (num % i == 0) return 0;
    }
    return 1;
}

int main() {
    srand(time(NULL));
    int randomNum = rand() % 100 + 1;
    printf("Random Number: %d\n", randomNum);
    if (isPrime(randomNum)) {
        printf("%d is a prime number\n", randomNum);
    } else {
        printf("%d is not a prime number\n", randomNum);
    }
    freeSingletonObjects();
    return 0;
}