#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Database {
    int id;
    struct Database* instance;

    struct Database* getInstance() {
        if (instance == NULL) {
            instance = (struct Database*)malloc(sizeof(struct Database));
            instance->id = rand() % 100;
        }
        return instance;
    }
};

struct Database* dbInstance = NULL;

void connectDatabase() {
    if (dbInstance == NULL) {
        dbInstance = ((struct Database*)dbInstance)->getInstance();
    }
    printf("Connected to database with ID: %d\n", dbInstance->id);
}

int main() {
    srand(time(NULL));
    connectDatabase();
    connectDatabase();
    return 0;
}