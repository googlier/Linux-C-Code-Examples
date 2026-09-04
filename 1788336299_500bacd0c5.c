#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Database {
    static struct Database* instance;
    int data;
    Database(int data) : data(data) {}
    static struct Database* getInstance(int data) {
        if (instance == NULL) {
            instance = new Database(data);
        }
        return instance;
    }
};
struct Database* Database::instance = NULL;

// Factory Method Design Pattern
struct DataSource {
    virtual void connect() = 0;
    virtual ~DataSource() {}
};

struct MySQL : public DataSource {
    void connect() override {
        printf("Connecting to MySQL database...\n");
    }
};

struct PostgreSQL : public DataSource {
    void connect() override {
        printf("Connecting to PostgreSQL database...\n");
    }
};

struct DataSourceFactory {
    static DataSource* createDataSource(const char* dbType) {
        if (strcmp(dbType, "MySQL") == 0) {
            return new MySQL();
        } else if (strcmp(dbType, "PostgreSQL") == 0) {
            return new PostgreSQL();
        }
        return NULL;
    }
};

int main() {
    srand(time(NULL));

    int data = rand() % 1000;

    Database* db = Database::getInstance(data);
    printf("Database instance created with data: %d\n", db->data);

    const char* dbType = (rand() % 2 == 0) ? "MySQL" : "PostgreSQL";
    DataSource* dataSource = DataSourceFactory::createDataSource(dbType);
    if (dataSource != NULL) {
        dataSource->connect();
    } else {
        printf("Invalid database type\n");
    }

    return 0;
}