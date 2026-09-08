#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

void* singleton_instance = NULL;

void* singleton_get_instance() {
    if (singleton_instance == NULL) {
        singleton_instance = malloc(sizeof(int));
        *((int*)singleton_instance) = rand() % 100;
    }
    return singleton_instance;
}

void print_random_number() {
    int* instance = (int*)singleton_get_instance();
    printf("Random Number: %d\n", *instance);
}

int main() {
    srand(time(NULL));
    print_random_number();
    print_random_number();
    return 0;
}