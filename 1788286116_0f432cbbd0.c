#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
struct Singleton {
    int value;
    struct Singleton* instance;
};

struct Singleton* getInstance() {
    static struct Singleton instance = {0, NULL};
    if (instance.instance == NULL) {
        instance.instance = &instance;
    }
    return instance.instance;
}

// Factory Design Pattern
typedef struct {
    int (*create)(int);
} Factory;

int createInteger(int value) {
    return value;
}

Factory integerFactory = {createInteger};

int main() {
    srand(time(0));

    int randomValue = rand() % ARRAY_SIZE;
    struct Singleton* singletonInstance = getInstance();
    singletonInstance->value = randomValue;

    int* array = (int*)malloc(ARRAY_SIZE * sizeof(int));
    if (array == NULL) {
        printf("Memory allocation failed\n");
        return 1;
    }

    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = integerFactory.create(rand() % 100);
    }

    printf("Singleton Value: %d\n", singletonInstance->value);
    printf("Array Values: ");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    free(array);
    return 0;
}