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
        instance->data = 0;
    }
    return instance;
}

void updateData(int value) {
    struct Database* db = getInstance();
    db->data = value;
}

int getData() {
    struct Database* db = getInstance();
    return db->data;
}

int main() {
    srand(time(0));
    int randomValue = rand() % 100;
    updateData(randomValue);
    printf("Random Value: %d\n", getData());
    return 0;
}