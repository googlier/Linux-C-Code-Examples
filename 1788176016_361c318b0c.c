#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Pattern
typedef struct {
    int *data;
    int size;
} DataHolder;

DataHolder* getInstance() {
    static DataHolder instance;
    if (instance.data == NULL) {
        instance.data = (int*)malloc(sizeof(int) * ARRAY_SIZE);
        instance.size = ARRAY_SIZE;
        srand(time(NULL));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance.data[i] = rand() % 100;
        }
    }
    return &instance;
}

int main() {
    DataHolder *holder = getInstance();
    printf("Data: ");
    for (int i = 0; i < holder->size; i++) {
        printf("%d ", holder->data[i]);
    }
    printf("\n");
    free(holder->data);
    return 0;
}