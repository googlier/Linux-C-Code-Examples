#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
struct Singleton {
    int data;
    struct Singleton *instance;
};

struct Singleton* getInstance(int data) {
    static struct Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = data;
    }
    return instance;
}

void printData() {
    struct Singleton *singleton = getInstance(42);
    printf("Data: %d\n", singleton->data);
}

int main() {
    srand(time(NULL));
    int randomArray[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        randomArray[i] = rand() % 100;
    }

    printf("Random Array: ");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", randomArray[i]);
    }
    printf("\n");

    printData();

    return 0;
}