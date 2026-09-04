#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Database {
    static Database* instance;
    Database() {}
    static Database* getInstance() {
        if (instance == nullptr) {
            instance = new Database();
        }
        return instance;
    }
    void connect() {
        printf("Connecting to database\n");
    }
};
Database* Database::instance = nullptr;

// Factory Design Pattern
enum DatabaseType {
    MYSQL,
    POSTGRESQL
};

struct DatabaseFactory {
    static Database* createDatabase(DatabaseType type) {
        switch (type) {
            case MYSQL:
                return Database::getInstance();
            case POSTGRESQL:
                return Database::getInstance();
            default:
                return nullptr;
        }
    }
};

// Strategy Design Pattern
struct QueryStrategy {
    virtual void execute() = 0;
};

struct SelectStrategy : public QueryStrategy {
    void execute() override {
        printf("Executing select query\n");
    }
};

struct InsertStrategy : public QueryStrategy {
    void execute() override {
        printf("Executing insert query\n");
    }
};

// Context
struct QueryContext {
    QueryStrategy* strategy;
    QueryContext(QueryStrategy* s) : strategy(s) {}
    void executeQuery() {
        strategy->execute();
    }
};

int main() {
    srand(time(0));
    DatabaseType dbType = (DatabaseType)(rand() % 2);
    Database* db = DatabaseFactory::createDatabase(dbType);
    db->connect();

    QueryStrategy* strategy = (rand() % 2 == 0) ? new SelectStrategy() : new InsertStrategy();
    QueryContext context(strategy);
    context.executeQuery();

    delete strategy;
    return 0;
}