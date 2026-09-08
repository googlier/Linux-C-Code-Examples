#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
    void (*applyOperation)(int);
} DataProcessor;

void multiplyByTwo(int data) {
    printf("Result: %d\n", data * 2);
}

void addTen(int data) {
    printf("Result: %d\n", data + 10);
}

void processData(DataProcessor *processor, int data) {
    processor->applyOperation(data);
}

int main() {
    srand(time(NULL));

    DataProcessor processor;
    processor.value = rand() % 100;

    int operation = rand() % 2;
    if (operation == 0) {
        processor.applyOperation = multiplyByTwo;
    } else {
        processor.applyOperation = addTen;
    }

    processData(&processor, processor.value);

    return 0;
}