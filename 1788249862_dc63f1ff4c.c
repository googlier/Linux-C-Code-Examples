#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static FILE* file = NULL;

FILE* GetFile() {
    if (file == NULL) {
        file = fopen("random.txt", "w+");
        if (file == NULL) {
            perror("Failed to open file");
            exit(1);
        }
    }
    return file;
}

void LogMessage(const char* message) {
    FILE* file = GetFile();
    fprintf(file, "%s\n", message);
    fclose(file);
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        LogMessage("Log entry: ");
    }
    return 0;
}