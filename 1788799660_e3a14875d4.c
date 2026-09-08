#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define Singleton(class) \
static class& GetInstance() \
{ \
    static class instance; \
    return instance; \
}

class DatabaseConnection
{
    Singleton(DatabaseConnection)

    DatabaseConnection() 
    { 
        printf("DatabaseConnection created\n"); 
        srand(time(NULL)); 
    }

    ~DatabaseConnection() 
    { 
        printf("DatabaseConnection destroyed\n"); 
    }

public:
    int QueryData()
    {
        int data = rand() % 100;
        printf("Data queried: %d\n", data);
        return data;
    }
};

int main()
{
    DatabaseConnection& db = DatabaseConnection::GetInstance();
    int data = db.QueryData();
    return 0;
}