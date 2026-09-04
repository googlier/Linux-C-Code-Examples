#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
static FILE* fileInstance = NULL;

FILE* getFileInstance() {
    if (fileInstance == NULL) {
        fileInstance = fopen("random.txt", "w");
        if (fileInstance == NULL) {
            perror("Error opening file");
            exit(EXIT_FAILURE);
        }
    }
    return fileInstance;
}

void freeFileInstance() {
    if (fileInstance != NULL) {
        fclose(fileInstance);
        fileInstance = NULL;
    }
}

int main() {
    srand(time(0));
    int randomNumber = rand() % 100;

    FILE* file = getFileInstance();
    fprintf(file, "Random Number: %d\n", randomNumber);
    freeFileInstance();

    printf("Random Number Generated: %d\n", randomNumber);

    return 0;
}