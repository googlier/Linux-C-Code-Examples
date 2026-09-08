#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Singleton Design Pattern
static FILE *file = NULL;
static int instance_count = 0;

FILE* getInstance() {
    if (instance_count == 0) {
        file = fopen("output.txt", "w");
        if (file == NULL) {
            printf("Error opening file\n");
            exit(1);
        }
        instance_count++;
    }
    return file;
}

void writeToFile(int num) {
    FILE* instance = getInstance();
    fprintf(instance, "%d\n", num);
}

void closeFile() {
    if (file != NULL) {
        fclose(file);
        instance_count = 0;
    }
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < MAX_NUM; i++) {
        int random_num = rand() % MAX_NUM;
        writeToFile(random_num);
    }
    closeFile();
    return 0;
}