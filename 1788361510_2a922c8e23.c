#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern to ensure only one instance of the logger exists
typedef struct Logger {
    FILE *file;
} Logger;

Logger* Logger_getInstance() {
    static Logger instance;
    static int initialized = 0;
    if (!initialized) {
        instance.file = fopen("log.txt", "a");
        initialized = 1;
    }
    return &instance;
}

void Logger_log(const char* message) {
    Logger* logger = Logger_getInstance();
    fprintf(logger->file, "%s\n", message);
    fflush(logger->file);
}

void* custom_malloc(size_t size) {
    void* ptr = malloc(size);
    Logger_log("Allocated memory");
    return ptr;
}

void custom_free(void* ptr) {
    Logger_log("Freed memory");
    free(ptr);
}

int main() {
    srand(time(NULL));
    int* array = (int*)custom_malloc(10 * sizeof(int));
    for (int i = 0; i < 10; i++) {
        array[i] = rand() % 100;
        printf("%d ", array[i]);
    }
    printf("\n");
    custom_free(array);
    return 0;
}