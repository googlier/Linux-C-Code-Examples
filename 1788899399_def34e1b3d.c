#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Singleton Design Pattern
typedef struct {
    int *data;
    size_t size;
} Singleton;

Singleton *singleton_instance = NULL;

Singleton* get_singleton_instance() {
    if (singleton_instance == NULL) {
        singleton_instance = (Singleton*)malloc(sizeof(Singleton));
        singleton_instance->data = (int*)malloc(MAX_NUM * sizeof(int));
        singleton_instance->size = 0;
        srand(time(NULL));
    }
    return singleton_instance;
}

void add_random_number() {
    Singleton *instance = get_singleton_instance();
    if (instance->size < MAX_NUM) {
        instance->data[instance->size++] = rand() % 1000;
    } else {
        printf("Singleton instance is full\n");
    }
}

void print_numbers() {
    Singleton *instance = get_singleton_instance();
    for (size_t i = 0; i < instance->size; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");
}

int main() {
    for (int i = 0; i < 15; i++) {
        add_random_number();
    }
    print_numbers();
    return 0;
}