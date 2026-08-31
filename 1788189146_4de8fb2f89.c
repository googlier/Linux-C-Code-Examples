#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_USERS 100
typedef struct {
    int userId;
    char username[50];
} User;

static User* users[MAX_USERS];
static int userCount = 0;

User* getUser(int id) {
    for (int i = 0; i < userCount; i++) {
        if (users[i]->userId == id) {
            return users[i];
        }
    }
    return NULL;
}

void addUser(int id, char* username) {
    if (userCount < MAX_USERS) {
        User* newUser = (User*)malloc(sizeof(User));
        newUser->userId = id;
        strcpy(newUser->username, username);
        users[userCount++] = newUser;
    }
}

// Problem: Implement a function to randomly select a user and print their username

int main() {
    srand(time(NULL));

    addUser(1, "Alice");
    addUser(2, "Bob");
    addUser(3, "Charlie");

    int randomId = rand() % userCount;
    User* selectedUser = getUser(randomId);

    if (selectedUser != NULL) {
        printf("Selected User: %s\n", selectedUser->username);
    } else {
        printf("No users available.\n");
    }

    return 0;
}