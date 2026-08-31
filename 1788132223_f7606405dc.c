```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

// Singleton Design Pattern
static int *shared_data = NULL;
static int instance_count = 0;

int* get_shared_data() {
    if (instance_count == 0) {
        shared_data = (int*)malloc(SIZE * sizeof(int));
        if (shared_data == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            exit(1);
        }
        for (int i = 0; i < SIZE; i++) {
            shared_data[i] = rand() % 100;
        }
        instance_count++;
    }
    return shared_data;
}

void free_shared_data() {
    if (shared_data != NULL) {
        free(shared_data);
        shared_data = NULL;
        instance_count = 0;
    }
}

int main() {
    srand(time(NULL));
    
    int *data = get_shared_data();
    
    printf("Data from shared instance:\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", data[i]);
    }
    printf("\n");
    
    free_shared_data();
    
    return 0;
}
```