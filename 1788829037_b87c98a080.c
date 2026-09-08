#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

// Singleton Pattern
typedef struct {
    int data[SIZE];
    int count;
} DataHolder;

DataHolder* getInstance() {
    static DataHolder* instance = NULL;
    if (instance == NULL) {
        instance = (DataHolder*)malloc(sizeof(DataHolder));
        instance->count = 0;
        srand(time(0));
        for (int i = 0; i < SIZE; i++) {
            instance->data[i] = rand() % 100;
        }
    }
    return instance;
}

// Factory Method Pattern
typedef struct {
    void (*generateData)(DataHolder*);
} DataGenerator;

void generateRandomData(DataHolder* holder) {
    for (int i = holder->count; i < SIZE; i++) {
        holder->data[i] = rand() % 100;
    }
    holder->count = SIZE;
}

void generateSequentialData(DataHolder* holder) {
    for (int i = holder->count; i < SIZE; i++) {
        holder->data[i] = i;
    }
    holder->count = SIZE;
}

DataGenerator randomGenerator = {generateRandomData};
DataGenerator sequentialGenerator = {generateSequentialData};

DataGenerator* getGenerator(int type) {
    if (type == 0) {
        return &randomGenerator;
    } else {
        return &sequentialGenerator;
    }
}

int main() {
    DataHolder* holder = getInstance();
    DataGenerator* generator = getGenerator(0); // 0 for random, 1 for sequential

    printf("Generated Data:\n");
    for (int i = 0; i < holder->count; i++) {
        printf("%d ", holder->data[i]);
    }
    printf("\n");

    generator->generateData(holder);

    printf("Updated Data:\n");
    for (int i = 0; i < holder->count; i++) {
        printf("%d ", holder->data[i]);
    }
    printf("\n");

    free(holder);

    return 0;
}