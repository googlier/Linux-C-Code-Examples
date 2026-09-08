#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

// Singleton Pattern
typedef struct {
    int *data;
    int size;
    int next;
} Singleton;

Singleton* getInstance() {
    static Singleton instance = {NULL, 0, 0};
    if (instance.data == NULL) {
        instance.data = (int *)malloc(ARRAY_SIZE * sizeof(int));
        instance.size = ARRAY_SIZE;
        instance.next = 0;
        srand(time(NULL));
        for (int i = 0; i < instance.size; i++) {
            instance.data[i] = rand();
        }
    }
    return &instance;
}

int main() {
    Singleton *singleton = getInstance();
    int *randomValue = &singleton->data[singleton->next];
    singleton->next = (singleton->next + 1) % singleton->size;
    printf("Random Value: %d\n", *randomValue);
    return 0;
}