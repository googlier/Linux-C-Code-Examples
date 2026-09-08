#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static FILE* file = NULL;

FILE* getFilePointer() {
    if (file == NULL) {
        file = fopen("log.txt", "w");
    }
    return file;
}

void logMessage(const char* message) {
    FILE* fp = getFilePointer();
    if (fp != NULL) {
        fprintf(fp, "%s\n", message);
        fclose(fp);
    }
}

int main() {
    srand(time(NULL));
    int randomNumber = rand() % 100 + 1;

    if (randomNumber > 50) {
        logMessage("Number is greater than 50");
    } else {
        logMessage("Number is 50 or less");
    }

    return 0;
}