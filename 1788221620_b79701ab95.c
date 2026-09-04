#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
struct Database {
    int data;
    struct Database *instance;
};

struct Database* getInstance() {
    static struct Database* instance = NULL;
    if (instance == NULL) {
        instance = (struct Database*)malloc(sizeof(struct Database));
        instance->data = 0;
        instance->instance = instance;
    }
    return instance;
}

void updateData(int newData) {
    struct Database* db = getInstance();
    db->data = newData;
}

int getData() {
    struct Database* db = getInstance();
    return db->data;
}

// Problem: Generate a random number between 1 and 100, update the data in the singleton database with this number, and print the updated data.

int main() {
    srand(time(NULL));
    int randomNumber = rand() % 100 + 1;
    updateData(randomNumber);
    printf("Updated data in the database: %d\n", getData());
    return 0;
}