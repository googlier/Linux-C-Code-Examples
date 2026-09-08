#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->instance = instance;
    }
    return instance;
}

// Problem: Generate and print random numbers between 1 and 100, ensuring no number is repeated
int main() {
    srand(time(NULL));
    int numbers[100];
    int used[100] = {0};
    int count = 0;

    while (count < 100) {
        int num = rand() % 100 + 1;
        if (!used[num - 1]) {
            numbers[count++] = num;
            used[num - 1] = 1;
        }
    }

    Singleton* singleton = getInstance();
    singleton->data = numbers[0];

    for (int i = 0; i < 100; i++) {
        printf("%d ", numbers[i]);
    }
    printf("\nSingleton data: %d\n", singleton->data);

    return 0;
}