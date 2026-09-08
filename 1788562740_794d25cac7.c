#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
static FILE* file = NULL;

FILE* GetFileInstance() {
    if (file == NULL) {
        file = fopen("log.txt", "w");
        if (file == NULL) {
            perror("Error opening file");
            exit(1);
        }
    }
    return file;
}

void LogMessage(const char* message) {
    FILE* file = GetFileInstance();
    fprintf(file, "%s\n", message);
    fclose(file);
}

int main() {
    srand(time(0));
    int random_number = rand() % 100;
    LogMessage("Random number generated: ");
    LogMessage(itoa(random_number));
    return 0;
}