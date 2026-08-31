#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Database {
    int data;
    struct Database *instance;
};

struct Database* getInstance() {
    static struct Database* instance = NULL;
    if (instance == NULL) {
        instance = (struct Database*)malloc(sizeof(struct Database));
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

int fetchData() {
    struct Database* db = getInstance();
    return db->data;
}

int main() {
    srand(time(NULL));
    int data = fetchData();
    printf("Data fetched from Database: %d\n", data);
    return 0;
}