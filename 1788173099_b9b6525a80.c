#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
static FILE* file = NULL;

FILE* getFileInstance() {
    if (file == NULL) {
        file = fopen("example.txt", "w");
    }
    return file;
}

void writeToFile(const char* data) {
    FILE* instance = getFileInstance();
    if (instance) {
        fprintf(instance, "%s\n", data);
    }
}

void closeFile() {
    if (file) {
        fclose(file);
        file = NULL;
    }
}

// Problem: Generate a random number between 1 and 100 and write it to a file every second for 10 seconds

int main() {
    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        int randomNumber = rand() % 100 + 1;
        writeToFile("Random Number: ");
        writeToFile(randomNumber);
        sleep(1);
    }
    closeFile();
    return 0;
}