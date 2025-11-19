#include <stdio.h>
#include <string.h>

int login()
{
    char username[30], password[30];
    int attempts = 0;

    while (attempts < 3)
    {
        printf("Enter username: ");
        scanf("%s", username);
        printf("Enter password: ");
        scanf("%s", password);

        if (strcmp(username, "admin") == 0 && strcmp(password, "admin123") == 0)
        {
            printf("Login successful!\n");
            return 1;
        }
        attempts++;
        printf("Invalid credentials. Attempts left: %d\n", 3 - attempts);
    }
    printf("Maximum attempts reached. Exiting...\n");
    return 0;
}