```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct {
    int* data;
    int count;
} DataHolder;

DataHolder* DataHolder getInstance() {
    static DataHolder instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = (int*)malloc(SIZE * sizeof(int));
        for (int i = 0; i < SIZE; i++) {
            instance.data[i] = rand() % 100;
        }
        instance.count = SIZE;
        initialized = 1;
    }
    return &instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int*);
} Strategy;

void printStrategy(int* data) {
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", data[i]);
    }
    printf("\n");
}

void sortStrategy(int* data) {
    qsort(data, SIZE, sizeof(int), (int(*)(const void*, const void*))strcmp);
}

Strategy strategies[] = { {printStrategy}, {sortStrategy} };
int strategyCount = sizeof(strategies) / sizeof(strategies[0]);

int main() {
    srand(time(NULL));
    DataHolder* holder = getInstance();
    Strategy* strategy = &strategies[rand() % strategyCount];

    strategy->execute(holder->data);

    return 0;
}
```