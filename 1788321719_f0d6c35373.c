#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Singleton design pattern
static int* shared_data = NULL;

int* get_shared_data() {
    if (shared_data == NULL) {
        shared_data = (int*)malloc(sizeof(int));
        *shared_data = rand() % (MAX_NUM + 1);
    }
    return shared_data;
}

int main() {
    srand(time(NULL));
    int* data = get_shared_data();
    printf("Shared Data: %d\n", *data);
    return 0;
}