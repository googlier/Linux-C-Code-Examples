#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Database {
    int *data;
    int size;
    static struct Database *instance;
};

struct Database *Database::instance = NULL;

struct Database* Database::getInstance(int size) {
    if (instance == NULL) {
        instance = (struct Database*) malloc(sizeof(struct Database));
        instance->data = (int*) malloc(size * sizeof(int));
        instance->size = size;
        srand(time(0));
        for (int i = 0; i < size; i++) {
            instance->data[i] = rand() % 100;
        }
    }
    return instance;
}

void Database::printData() {
    for (int i = 0; i < size; i++) {
        printf("%d ", data[i]);
    }
    printf("\n");
}

int main() {
    int size = 10;
    struct Database* db = Database::getInstance(size);
    db->printData();
    return 0;
}