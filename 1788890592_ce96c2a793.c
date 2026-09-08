#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Pattern
typedef struct {
    int value;
    int* array;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.array == NULL) {
        instance.array = (int*)malloc(ARRAY_SIZE * sizeof(int));
        if (instance.array == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            exit(1);
        }
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance.array[i] = rand() % 100;
        }
        instance.value = 0;
    }
    return &instance;
}

// Observer Pattern
typedef struct {
    int data;
    void (*update)(void*);
} Observer;

Observer observers[ARRAY_SIZE];
int observerCount = 0;

void addObserver(Observer* observer) {
    if (observerCount < ARRAY_SIZE) {
        observers[observerCount++] = *observer;
    }
}

void notifyObservers(int value) {
    for (int i = 0; i < observerCount; i++) {
        observers[i].update(&observers[i]);
    }
}

void updateObserver(void* observerPtr) {
    Observer* observer = (Observer*)observerPtr;
    observer->data += 1;
    printf("Observer updated: %d\n", observer->data);
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);
    printf("Array values: ");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", singleton->array[i]);
    }
    printf("\n");

    for (int i = 0; i < ARRAY_SIZE; i++) {
        Observer observer = {0, updateObserver};
        addObserver(&observer);
    }

    notifyObservers(10);

    return 0;
}