#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static FILE* file = NULL;

FILE* GetFile() {
    if (file == NULL) {
        file = fopen("data.txt", "w+");
        if (file == NULL) {
            printf("Error opening file\n");
            exit(1);
        }
    }
    return file;
}

void WriteData(const char* data) {
    FILE* f = GetFile();
    fprintf(f, "%s\n", data);
    fclose(f);
}

int main() {
    srand(time(0));
    for (int i = 0; i < 5; i++) {
        int num = rand() % 100;
        char buffer[10];
        sprintf(buffer, "Random number: %d", num);
        WriteData(buffer);
    }
    return 0;
}