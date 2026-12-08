#include "auth.h"

#include <argon2.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <termios.h>
#include <unistd.h>

#define MAX_PASSWORD 256

static void secure_clear(void *ptr, size_t len)
{
    volatile unsigned char *p = ptr;

    while (len--) {
        *p++ = 0;
    }
}

int authenticate(void)
{
    char password[MAX_PASSWORD];
    char stored_hash[512];

    struct termios oldt;
    struct termios newt;

    const char *hash_path = getenv("CONVERTER_HASH_FILE");

    if (!hash_path) {
        hash_path = "/run/secrets/converter_password_hash";
    }

    FILE *file = fopen(hash_path, "r");

    if (!file) {
        fprintf(stderr, "Authentication configuration unavailable.\n");
        return 0;
    }

    if (!fgets(stored_hash, sizeof(stored_hash), file)) {
        fclose(file);
        return 0;
    }

    fclose(file);

    stored_hash[strcspn(stored_hash, "\r\n")] = '\0';

    if (!isatty(STDIN_FILENO)) {
        fprintf(stderr, "Interactive terminal required.\n");
        return 0;
    }

    if (tcgetattr(STDIN_FILENO, &oldt) != 0) {
        return 0;
    }

    newt = oldt;
    newt.c_lflag &= ~ECHO;

    printf("Enter password: ");
    fflush(stdout);

    if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &newt) != 0) {
        return 0;
    }

    if (!fgets(password, sizeof(password), stdin)) {
        tcsetattr(STDIN_FILENO, TCSAFLUSH, &oldt);
        secure_clear(password, sizeof(password));
        return 0;
    }

    tcsetattr(STDIN_FILENO, TCSAFLUSH, &oldt);
    printf("\n");

    password[strcspn(password, "\n")] = '\0';

    int result = argon2id_verify(
        stored_hash,
        password,
        strlen(password)
    );

    secure_clear(password, sizeof(password));

    return result == ARGON2_OK;
}
