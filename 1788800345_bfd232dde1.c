#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 100

typedef struct {
    char *data;
    size_t length;
} String;

String* create_string(const char *init_data) {
    String *str = (String *)malloc(sizeof(String));
    str->data = strdup(init_data);
    str->length = strlen(init_data);
    return str;
}

void destroy_string(String *str) {
    free(str->data);
    free(str);
}

void string_append(String *str, const char *append_data) {
    size_t new_length = str->length + strlen(append_data);
    str->data = realloc(str->data, new_length + 1);
    strcpy(str->data + str->length, append_data);
    str->length = new_length;
}

typedef struct {
    void (*operation)(const char *);
} Strategy;

void print_uppercase(const char *str) {
    String *upper = create_string("");
    for (size_t i = 0; i < strlen(str); i++) {
        char ch = str[i];
        if (ch >= 'a' && ch <= 'z') {
            ch = ch - ('a' - 'A');
        }
        string_append(upper, &ch);
    }
    printf("%s\n", upper->data);
    destroy_string(upper);
}

void print_lowercase(const char *str) {
    String *lower = create_string("");
    for (size_t i = 0; i < strlen(str); i++) {
        char ch = str[i];
        if (ch >= 'A' && ch <= 'Z') {
            ch = ch + ('a' - 'A');
        }
        string_append(lower, &ch);
    }
    printf("%s\n", lower->data);
    destroy_string(lower);
}

void execute_strategy(const char *input, Strategy *strategy) {
    strategy->operation(input);
}

int main() {
    const char *input = "Hello, World!";
    Strategy print_upper = {print_uppercase};
    Strategy print_lower = {print_lowercase};

    printf("Original: %s\n", input);
    printf("Uppercase: ");
    execute_strategy(input, &print_upper);
    printf("Lowercase: ");
    execute_strategy(input, &print_lower);

    return 0;
}