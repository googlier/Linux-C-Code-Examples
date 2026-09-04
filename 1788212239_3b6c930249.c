#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*get_data)();
    void (*set_data)(int);
} Singleton;

Singleton* instance = NULL;

Singleton* get_instance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
        instance->get_data = &get_data;
        instance->set_data = &set_data;
    }
    return instance;
}

int get_data() {
    return instance->data;
}

void set_data(int value) {
    instance->data = value;
}

// Problem: Implement a function to find the maximum number in an array using the Singleton pattern

int find_max(int* arr, int size) {
    if (size <= 0) {
        return -1;
    }
    int max = arr[0];
    for (int i = 1; i < size; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }
    return max;
}

int main() {
    srand(time(NULL));
    int size = rand() % 10 + 1;
    int* arr = (int*)malloc(size * sizeof(int));
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }

    Singleton* singleton = get_instance();
    singleton->set_data(find_max(arr, size));

    printf("The maximum number is: %d\n", singleton->get_data());

    free(arr);
    return 0;
}