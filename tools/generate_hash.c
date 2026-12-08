#include <argon2.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <termios.h>
#include <sys/random.h>

#define PASSWORD_SIZE 256
#define SALT_SIZE 16
#define HASH_SIZE 32
#define ENCODED_SIZE 256

int main(void)
{
    char password[PASSWORD_SIZE];
    unsigned char salt[SALT_SIZE];
    char encoded[ENCODED_SIZE];

    struct termios oldt, newt;

    if (!isatty(STDIN_FILENO) ||
        tcgetattr(STDIN_FILENO, &oldt) != 0) {
        return 1;
    }

    newt = oldt;
    newt.c_lflag &= ~ECHO;

    printf("Choose a password: ");
    fflush(stdout);

    if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &newt) != 0) {
        return 1;
    }

    if (!fgets(password, sizeof(password), stdin)) {
        tcsetattr(STDIN_FILENO, TCSAFLUSH, &oldt);
        return 1;
    }

    tcsetattr(STDIN_FILENO, TCSAFLUSH, &oldt);
    printf("\n");

    password[strcspn(password, "\n")] = '\0';

    if (getrandom(salt, sizeof(salt), 0) != sizeof(salt)) {
        fprintf(stderr, "Could not generate salt.\n");
        return 1;
    }

    int result = argon2id_hash_encoded(
        3,
        65536,
        1,
        password,
        strlen(password),
        salt,
        sizeof(salt),
        HASH_SIZE,
        encoded,
        sizeof(encoded)
    );

    if (result != ARGON2_OK) {
        fprintf(stderr, "Hash generation failed.\n");
        return 1;
    }

    printf("%s\n", encoded);

    return 0;
}
