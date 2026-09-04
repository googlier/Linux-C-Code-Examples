#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static FILE* file = NULL;

FILE* getFileInstance(const char* filename) {
    if (file == NULL) {
        file = fopen(filename, "w");
        if (file == NULL) {
            perror("Error opening file");
            exit(EXIT_FAILURE);
        }
    }
    return file;
}

// Factory Design Pattern
typedef enum { TYPE_A, TYPE_B } FileType;

FILE* createFile(FileType type, const char* filename) {
    switch (type) {
        case TYPE_A:
            return fopen(filename, "w");
        case TYPE_B:
            return fopen(filename, "a");
        default:
            return NULL;
    }
}

int main() {
    srand(time(NULL));

    FILE* fileA = getFileInstance("outputA.txt");
    fprintf(fileA, "Data from file A\n");

    FILE* fileB = createFile(TYPE_B, "outputB.txt");
    fprintf(fileB, "Data from file B\n");

    fclose(fileA);
    fclose(fileB);

    return 0;
}