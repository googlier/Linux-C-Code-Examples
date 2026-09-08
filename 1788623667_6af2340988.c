#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
static int *single_instance = NULL;

int* get_single_instance() {
    if(single_instance == NULL) {
        single_instance = (int*)malloc(sizeof(int));
        *single_instance = rand() % 100;
    }
    return single_instance;
}

void free_single_instance() {
    if(single_instance != NULL) {
        free(single_instance);
        single_instance = NULL;
    }
}

int main() {
    srand(time(0));
    printf("Single instance value: %d\n", *get_single_instance());
    free_single_instance();
    return 0;
}