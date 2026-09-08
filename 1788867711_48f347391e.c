#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int *data;
    int size;
} DataHolder;

DataHolder* getInstance() {
    static DataHolder instance;
    if (instance.data == NULL) {
        srand(time(NULL));
        instance.value = rand() % 100;
        instance.size = rand() % 10 + 1;
        instance.data = (int*)malloc(instance.size * sizeof(int));
        for (int i = 0; i < instance.size; i++) {
            instance.data[i] = rand() % 100;
        }
    }
    return &instance;
}

void freeInstance(DataHolder *instance) {
    if (instance->data != NULL) {
        free(instance->data);
        instance->data = NULL;
    }
}

int main() {
    DataHolder *holder = getInstance();
    printf("Singleton Value: %d\n", holder->value);
    printf("Data Size: %d\n", holder->size);
    printf("Data: ");
    for (int i = 0; i < holder->size; i++) {
        printf("%d ", holder->data[i]);
    }
    printf("\n");

    freeInstance(holder);

    return 0;
}