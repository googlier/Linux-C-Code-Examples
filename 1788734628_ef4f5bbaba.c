#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define GET_SINGLETON(cls, ...) ((cls *)cls::getInstance(__VA_ARGS__))

class Database {
private:
    static Database* instance;
    Database() {}
public:
    static Database* getInstance() {
        if (instance == NULL) {
            instance = new Database();
        }
        return instance;
    }
    void query(const char* sql) {
        printf("Querying: %s\n", sql);
    }
};

Database* Database::instance = NULL;

int main() {
    srand(time(NULL));

    Database* db = GET_SINGLETON(Database);
    db->query("SELECT * FROM users");

    return 0;
}