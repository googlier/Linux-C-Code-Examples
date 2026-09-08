#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int* data;
} Singleton;

Singleton* getInstance(int size) {
    static Singleton instance = {0, NULL};
    if (instance.data == NULL) {
        instance.data = (int*)malloc(size * sizeof(int));
        for (int i = 0; i < size; i++) {
            instance.data[i] = rand() % 100;
        }
        instance.value = 0;
    }
    return &instance;
}

void useSingleton() {
    Singleton* instance = getInstance(10);
    printf("Value: %d\n", instance->value);
    for (int i = 0; i < 10; i++) {
        printf("Data[%d]: %d\n", i, instance->data[i]);
    }
}

int main() {
    srand(time(0));
    useSingleton();
    return 0;
}