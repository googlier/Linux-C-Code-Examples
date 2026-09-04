#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Factory Pattern
typedef struct {
    void (*create)(int);
} Factory;

void createEven(int size) {
    for(int i = 0; i < size; i++) {
        if(i % 2 == 0) {
            printf("%d ", i);
        }
    }
}

void createOdd(int size) {
    for(int i = 0; i < size; i++) {
        if(i % 2 != 0) {
            printf("%d ", i);
        }
    }
}

Factory factories[2] = {{.create = createEven}, {.create = createOdd}};

int main() {
    srand(time(0));
    int choice = rand() % 2;
    factories[choice].create(ARRAY_SIZE);
    return 0;
}