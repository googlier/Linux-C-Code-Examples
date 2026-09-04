#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static FILE* instance = NULL;

FILE* GetFileInstance(const char* filename) {
    if (instance == NULL) {
        instance = fopen(filename, "w+");
        if (instance == NULL) {
            fprintf(stderr, "Failed to open file\n");
            exit(EXIT_FAILURE);
        }
    }
    return instance;
}

void WriteToFile(FILE* file, const char* data) {
    fprintf(file, "%s\n", data);
}

void CloseFile() {
    if (instance != NULL) {
        fclose(instance);
        instance = NULL;
    }
}

int main() {
    srand(time(NULL));

    FILE* file = GetFileInstance("output.txt");

    for (int i = 0; i < 10; i++) {
        int num = rand() % 100;
        WriteToFile(file, "Random Number: ");
        fprintf(file, "%d\n", num);
    }

    CloseFile();

    return 0;
}