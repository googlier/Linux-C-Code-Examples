#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static FILE* instance = NULL;

// Singleton instance getter
FILE* getInstance() {
    if (instance == NULL) {
        instance = fopen("random.txt", "a");
        if (instance == NULL) {
            fprintf(stderr, "Error opening file\n");
            exit(EXIT_FAILURE);
        }
    }
    return instance;
}

// Singleton instance destructor
void destroyInstance() {
    if (instance != NULL) {
        fclose(instance);
        instance = NULL;
    }
}

int main() {
    srand(time(NULL));

    FILE* file = getInstance();

    int random_number = rand() % 100;

    fprintf(file, "Random number: %d\n", random_number);

    destroyInstance();

    return 0;
}