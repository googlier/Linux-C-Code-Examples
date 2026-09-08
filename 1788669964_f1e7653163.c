#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Database {
    int data;
    struct Database* instance;
};

struct Database* getInstance() {
    static struct Database* instance = NULL;
    if (instance == NULL) {
        instance = (struct Database*)malloc(sizeof(struct Database));
        instance->data = rand() % 100; // Initialize data with a random number
        instance->instance = instance;
    }
    return instance;
}

int getData() {
    struct Database* db = getInstance();
    return db->data;
}

int main() {
    srand(time(0)); // Seed the random number generator
    int data = getData();
    printf("Data: %d\n", data);
    return 0;
}