#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern implementation
#define INSTANCE_SINGLETON(Class) \
    static Class* instance = NULL; \
    Class* getInstance() { \
        if (instance == NULL) { \
            instance = (Class*)malloc(sizeof(Class)); \
            if (instance != NULL) { \
                instance->init(); \
            } \
        } \
        return instance; \
    }

class Database {
public:
    INSTANCE_SINGLETON(Database)
    void init() {
        srand(time(NULL));
    }
    int query(int id) {
        return rand() % 100;  // Simulate database query
    }
};

int main() {
    Database* db = Database::getInstance();
    int result = db->query(1);
    printf("Query result: %d\n", result);
    return 0;
}