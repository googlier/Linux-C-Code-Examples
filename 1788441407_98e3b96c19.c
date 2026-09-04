#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static FILE* instance = NULL;

FILE* getInstance() {
    if (instance == NULL) {
        instance = fopen("random_file.txt", "w+");
    }
    return instance;
}

void releaseInstance() {
    if (instance != NULL) {
        fclose(instance);
        instance = NULL;
    }
}

int generateRandomNumber(int min, int max) {
    return min + rand() % (max - min + 1);
}

int main() {
    srand(time(NULL));

    FILE* file = getInstance();
    if (file == NULL) {
        printf("Failed to open file\n");
        return 1;
    }

    for (int i = 0; i < 10; i++) {
        int randomNum = generateRandomNumber(1, 100);
        fprintf(file, "Random Number %d: %d\n", i + 1, randomNum);
    }

    releaseInstance();
    return 0;
}