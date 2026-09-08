#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
static FILE* file = NULL;

FILE* getFile() {
    if (file == NULL) {
        file = fopen("log.txt", "w");
    }
    return file;
}

void closeFile() {
    if (file != NULL) {
        fclose(file);
        file = NULL;
    }
}

void logMessage(const char* message) {
    FILE* file = getFile();
    fprintf(file, "%s\n", message);
}

int main() {
    srand(time(NULL));

    int randomValue = rand() % 100;
    logMessage("Generated random value: ");
    logMessage(intToString(randomValue));

    closeFile();
    return 0;
}