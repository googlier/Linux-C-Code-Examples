#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static FILE* instance = NULL;

// Get instance of the file
FILE* getInstance(const char* filename, const char* mode) {
    if (instance == NULL) {
        instance = fopen(filename, mode);
        if (instance == NULL) {
            perror("Failed to open file");
            exit(EXIT_FAILURE);
        }
    }
    return instance;
}

// Factory Design Pattern
typedef FILE* (*FileFactory)(const char*, const char*);

FILE* createFile(const char* filename, const char* mode) {
    return getInstance(filename, mode);
}

// Strategy Design Pattern
typedef void (*FileOperation)(FILE*, const char*);

void writeToFile(FILE* file, const char* data) {
    fprintf(file, "%s", data);
}

void readFromFile(FILE* file) {
    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        printf("%s", buffer);
    }
}

int main() {
    srand(time(NULL));
    FileFactory factory = createFile;
    FileOperation operations[] = {writeToFile, readFromFile};
    const char* filename = "example.txt";

    // Create file
    FILE* file = factory(filename, "w");

    // Perform random operations
    for (int i = 0; i < 5; i++) {
        operations[rand() % 2](file, "Random data\n");
    }

    // Close file
    fclose(file);

    // Reopen file for reading
    file = factory(filename, "r");
    readFromFile(file);
    fclose(file);

    return 0;
}