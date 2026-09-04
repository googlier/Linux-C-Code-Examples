#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

#define MAX_USERS 100

typedef struct User {
    int id;
    char name[256];
} User;

typedef struct UserDatabase {
    User users[MAX_USERS];
    int count;
    struct UserDatabase *instance;
} UserDatabase;

UserDatabase* UserDatabase_getInstance() {
    static UserDatabase instance;
    instance.instance = &instance;
    return instance.instance;
}

void UserDatabase_addUser(UserDatabase* db, User user) {
    if (db->count < MAX_USERS) {
        db->users[db->count++] = user;
    } else {
        printf("Database is full\n");
    }
}

User* UserDatabase_getUserById(UserDatabase* db, int id) {
    for (int i = 0; i < db->count; i++) {
        if (db->users[i].id == id) {
            return &db->users[i];
        }
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    UserDatabase* db = UserDatabase_getInstance();

    User user1 = {1, "Alice"};
    User user2 = {2, "Bob"};

    UserDatabase_addUser(db, user1);
    UserDatabase_addUser(db, user2);

    User* foundUser = UserDatabase_getUserById(db, 1);
    if (foundUser) {
        printf("Found User: %d, %s\n", foundUser->id, foundUser->name);
    } else {
        printf("User not found\n");
    }

    return 0;
}