#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
static int* shared_data = NULL;
static int initialized = 0;

int* get_shared_data() {
    if (!initialized) {
        shared_data = (int*)malloc(sizeof(int));
        *shared_data = rand() % 100;
        initialized = 1;
    }
    return shared_data;
}

void release_shared_data() {
    if (initialized) {
        free(shared_data);
        initialized = 0;
    }
}

int main() {
    srand(time(NULL));
    int* data = get_shared_data();
    printf("Shared Data: %d\n", *data);
    release_shared_data();
    return 0;
}