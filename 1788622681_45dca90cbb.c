#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
static FILE* instance = NULL;

FILE* getInstance() {
    if(instance == NULL) {
        instance = fopen("temp.txt", "w+");
    }
    return instance;
}

void releaseInstance() {
    if(instance != NULL) {
        fclose(instance);
        instance = NULL;
    }
}

// Problem: Implement a function that writes a random number to a file
// and then reads it back, ensuring thread safety using the singleton pattern

int main() {
    srand(time(NULL));
    int random_number = rand() % 100;

    FILE* file = getInstance();
    fprintf(file, "%d\n", random_number);
    fflush(file);
    releaseInstance();

    file = getInstance();
    fseek(file, 0, SEEK_SET);
    int read_number;
    fscanf(file, "%d", &read_number);
    releaseInstance();

    printf("Random number written and read: %d\n", read_number);

    return 0;
}