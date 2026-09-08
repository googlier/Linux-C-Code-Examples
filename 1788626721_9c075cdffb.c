#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* allocate_memory(size_t size) {
    void* ptr = malloc(size);
    if (ptr == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
    return ptr;
}

void free_memory(void* ptr) {
    free(ptr);
}

typedef struct {
    int data;
    void (*process)(int);
} DataProcessor;

void process_data(int data) {
    printf("Processing data: %d\n", data);
}

DataProcessor* create_data_processor(int data) {
    DataProcessor* dp = (DataProcessor*)allocate_memory(sizeof(DataProcessor));
    dp->data = data;
    dp->process = process_data;
    return dp;
}

void destroy_data_processor(DataProcessor* dp) {
    free_memory(dp);
}

int main() {
    srand(time(NULL));
    int data = rand() % 100;
    DataProcessor* dp = create_data_processor(data);
    dp->process(dp->data);
    destroy_data_processor(dp);
    return 0;
}