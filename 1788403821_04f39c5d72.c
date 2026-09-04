#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int generate_random_number(int min, int max) {
    return rand() % (max - min + 1) + min;
}

void* allocate_memory(int size) {
    return malloc(size);
}

void free_memory(void* ptr) {
    free(ptr);
}

void* design_pattern_observer(void* context, void* data) {
    printf("Observer notified with data: %d\n", *(int*)data);
    return NULL;
}

int main() {
    srand(time(NULL));
    int number = generate_random_number(1, 100);
    int* number_ptr = (int*)allocate_memory(sizeof(int));
    *number_ptr = number;

    void (*observer_func)(void*, void*);
    observer_func = design_pattern_observer;

    observer_func(NULL, number_ptr);

    free_memory(number_ptr);
    return 0;
}