#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int data[MAX_OBJECTS];
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.count == 0) {
        srand(time(0));
        for (int i = 0; i < MAX_OBJECTS; i++) {
            instance.data[i] = rand() % 100;
        }
        instance.count++;
    }
    return &instance;
}

// Factory Design Pattern
typedef struct {
    int number;
} Number;

Number* createNumber(int num) {
    Number* n = (Number*)malloc(sizeof(Number));
    n->number = num;
    return n;
}

// Bridge Design Pattern
typedef struct {
    void (*display)(Number*);
} Display;

void consoleDisplay(Number* num) {
    printf("Number: %d\n", num->number);
}

void fileDisplay(Number* num) {
    FILE* file = fopen("number.txt", "w");
    fprintf(file, "Number: %d\n", num->number);
    fclose(file);
}

Display displayArray[2] = {consoleDisplay, fileDisplay};

int main() {
    Singleton* singleton = getInstance();
    Number* number = createNumber(singleton->data[0]);
    displayArray[0](number);
    displayArray[1](number);
    free(number);
    return 0;
}