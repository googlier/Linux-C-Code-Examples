#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static FILE* file = NULL;
FILE* getFileInstance() {
    if (file == NULL) {
        file = fopen("random_numbers.txt", "w");
    }
    return file;
}

int main() {
    srand(time(NULL));
    int random_number = rand() % 100 + 1;

    FILE* file = getFileInstance();
    fprintf(file, "Random Number: %d\n", random_number);
    fclose(file);

    return 0;
}