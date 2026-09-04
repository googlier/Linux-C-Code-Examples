#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Database {
    int id;
    struct Database* instance;
};

struct Database* getInstance() {
    static struct Database* instance = NULL;
    if (instance == NULL) {
        instance = (struct Database*)malloc(sizeof(struct Database));
        instance->id = rand() % 100;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    struct Database* db1 = getInstance();
    struct Database* db2 = getInstance();
    
    printf("Database ID: %d\n", db1->id);
    printf("Database ID: %d\n", db2->id);
    
    if (db1 == db2) {
        printf("Both variables point to the same instance.\n");
    } else {
        printf("Both variables point to different instances.\n");
    }
    
    free(db1);
    free(db2);
    return 0;
}