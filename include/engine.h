#ifndef ENGINE_H
#define ENGINE_H

typedef struct {
    char hostname[256];
    char username[256];
} ThreadArgs;

// Now returns 1 if user exists, 0 if 404/Not Found
int check_user_exists(const char *hostname, const char *username);

#endif