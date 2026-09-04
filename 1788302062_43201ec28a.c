#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX 5

typedef struct {
    int array[MAX];
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

void addNumber(int num) {
    Singleton* instance = getInstance();
    if (instance->count < MAX) {
        instance->array[instance->count++] = num;
    }
}

void displayNumbers() {
    Singleton* instance = getInstance();
    printf("Numbers: ");
    for (int i = 0; i < instance->count; i++) {
        printf("%d ", instance->array[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    for (int i = 0; i < 10; i++) {
        addNumber(rand() % 100);
    }
    displayNumbers();
    return 0;
}