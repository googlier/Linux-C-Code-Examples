#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Database {
    static Database* instance;
    static void* operator new(size_t size) = delete;
    static void operator delete(void* ptr) = delete;
    Database() {
        srand(time(0));
    }
    int query(const char* sql) {
        return rand() % 100;
    }
};

Database* Database::instance = new Database();

class UserService {
public:
    static UserService& getInstance() {
        static UserService instance;
        return instance;
    }
    UserService(const UserService&) = delete;
    UserService& operator=(const UserService&) = delete;
    int getUserCount() {
        return Database::instance->query("SELECT COUNT(*) FROM users");
    }
};

int main() {
    printf("User count: %d\n", UserService::getInstance().getUserCount());
    return 0;
}