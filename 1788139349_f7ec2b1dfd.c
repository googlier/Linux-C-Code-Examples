```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static FILE* instance = NULL;

// Create a singleton instance of a file
FILE* getInstance(const char* filename, const char* mode) {
    if (instance == NULL) {
        instance = fopen(filename, mode);
        if (instance == NULL) {
            printf("Error opening file\n");
            exit(1);
        }
    }
    return instance;
}

// Singleton instance cleanup
void cleanupInstance() {
    if (instance != NULL) {
        fclose(instance);
        instance = NULL;
    }
}

// Factory Design Pattern
typedef FILE* (*FileFactory)(const char*, const char*);

// Create a factory function
FileFactory createFactory() {
    return getInstance;
}

int main() {
    srand(time(NULL));

    FileFactory factory = createFactory();
    FILE* file = factory("random_numbers.txt", "w");

    for (int i = 0; i < 10; i++) {
        fprintf(file, "%d\n", rand() % 100);
    }

    cleanupInstance();

    return 0;
}
```