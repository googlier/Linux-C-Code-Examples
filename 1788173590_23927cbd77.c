#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Design Pattern
#define MAX_USERS 100
typedef struct {
    int id;
    char name[50];
} User;

static User users[MAX_USERS];
static int user_count = 0;

User* get_user(int id) {
    for (int i = 0; i < user_count; i++) {
        if (users[i].id == id) {
            return &users[i];
        }
    }
    return NULL;
}

void add_user(int id, char* name) {
    if (user_count < MAX_USERS) {
        users[user_count].id = id;
        strcpy(users[user_count].name, name);
        user_count++;
    }
}

// Command Pattern
typedef struct {
    void (*execute)();
} Command;

typedef struct {
    Command command;
} UserCommand;

void user_add_command(int id, char* name, UserCommand* user_cmd) {
    user_cmd->command.execute = (void (*)())add_user;
    add_user(id, name);
}

void user_get_command(int id, UserCommand* user_cmd) {
    user_cmd->command.execute = (void (*)())get_user;
    get_user(id);
}

int main() {
    UserCommand user_cmd;

    // Add User
    user_add_command(1, "Alice", &user_cmd);
    user_add_command(2, "Bob", &user_cmd);

    // Get User
    User* alice = (User*)user_get_command(1, &user_cmd);
    if (alice != NULL) {
        printf("User ID: %d, Name: %s\n", alice->id, alice->name);
    } else {
        printf("User not found\n");
    }

    return 0;
}