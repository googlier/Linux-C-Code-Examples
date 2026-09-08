#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

struct Database {
    int data;
    struct Database *instance;
};

struct Database* getInstance() {
    static struct Database *instance = NULL;
    if (instance == NULL) {
        instance = (struct Database*)malloc(sizeof(struct Database));
        instance->data = 42;
        instance->instance = instance;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    int random_number = rand() % 100;

    struct Database* db = getInstance();
    db->data = random_number;

    printf("Random Number: %d\n", db->data);

    return 0;
}