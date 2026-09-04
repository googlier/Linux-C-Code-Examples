#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_BUFFER_SIZE 1024

typedef struct {
    char buffer[MAX_BUFFER_SIZE];
    int count;
} BufferSingleton;

BufferSingleton* getBufferSingleton() {
    static BufferSingleton instance;
    return &instance;
}

// Factory Design Pattern
typedef struct {
    int id;
    void (*process)(int);
} Processor;

void process1(int data) {
    printf("Processing data %d using processor 1\n", data);
}

void process2(int data) {
    printf("Processing data %d using processor 2\n", data);
}

Processor* createProcessor(int id) {
    Processor* processor = (Processor*)malloc(sizeof(Processor));
    processor->id = id;
    if (id == 1) {
        processor->process = process1;
    } else if (id == 2) {
        processor->process = process2;
    }
    return processor;
}

// Strategy Design Pattern
typedef struct {
    int id;
    void (*execute)(int);
} Strategy;

void strategy1(int data) {
    printf("Executing strategy 1 with data %d\n", data);
}

void strategy2(int data) {
    printf("Executing strategy 2 with data %d\n", data);
}

Strategy* createStrategy(int id) {
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    strategy->id = id;
    if (id == 1) {
        strategy->execute = strategy1;
    } else if (id == 2) {
        strategy->execute = strategy2;
    }
    return strategy;
}

int main() {
    srand(time(NULL));

    BufferSingleton* bufferSingleton = getBufferSingleton();
    Processor* processor = createProcessor(rand() % 2 + 1);
    Strategy* strategy = createStrategy(rand() % 2 + 1);

    int data = rand() % 100;

    processor->process(data);
    strategy->execute(data);

    bufferSingleton->count++;
    if (bufferSingleton->count >= MAX_BUFFER_SIZE) {
        printf("Buffer full\n");
        bufferSingleton->count = 0;
    }

    free(processor);
    free(strategy);

    return 0;
}