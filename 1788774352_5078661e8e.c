#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*get_data)(void);
    void (*set_data)(int);
} Singleton;

Singleton* Singleton_instance = NULL;

int Singleton_get_data(void) {
    return Singleton_instance->data;
}

void Singleton_set_data(int value) {
    Singleton_instance->data = value;
}

Singleton* Singleton_get_instance(void) {
    if (Singleton_instance == NULL) {
        Singleton_instance = (Singleton*)malloc(sizeof(Singleton));
        Singleton_instance->get_data = Singleton_get_data;
        Singleton_instance->set_data = Singleton_set_data;
        Singleton_instance->data = 0;
    }
    return Singleton_instance;
}

// Problem: Implement a function to shuffle an array of integers using the Fisher-Yates (aka Knuth) shuffle algorithm

void shuffle(int* array, int n) {
    srand(time(NULL));
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }
}

int main() {
    int array[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    int n = sizeof(array) / sizeof(array[0]);

    shuffle(array, n);

    for (int i = 0; i < n; i++) {
        printf("%d ", array[i]);
    }

    return 0;
}