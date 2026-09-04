#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Singleton Design Pattern
#define Singleton(Class) \
    static Class* instance = NULL; \
    static Class* getInstance() { \
        if(instance == NULL) { \
            instance = (Class*)malloc(sizeof(Class)); \
            new (instance) Class(); \
        } \
        return instance; \
    }

class Database {
private:
    Singleton(Database);
    char* data;

public:
    Database() {
        srand(time(NULL));
        data = (char*)malloc(100);
        strcpy(data, "Database connected");
    }

    ~Database() {
        free(data);
    }

    void query(char* sql) {
        printf("Query: %s\n", sql);
    }

    char* getData() {
        return data;
    }
};

int main() {
    Database* db = Database::getInstance();
    db->query("SELECT * FROM users");
    printf("Data: %s\n", db->getData());
    return 0;
}