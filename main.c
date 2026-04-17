#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KEY 123   // encryption key

// XOR encryption/decryption
void encryptDecrypt(char *input) {
    for (int i = 0; input[i] != '\0'; i++) {
        input[i] = input[i] ^ KEY;
    }
}

void addPassword() {
    FILE *fp = fopen("passwords.txt", "a");

    char website[50], username[50], password[50];

    printf("Enter Website: ");
    scanf("%s", website);

    printf("Enter Username: ");
    scanf("%s", username);

    printf("Enter Password: ");
    scanf("%s", password);

    encryptDecrypt(password);

    fprintf(fp, "%s %s %s\n", website, username, password);
    fclose(fp);

    printf("✅ Saved successfully!\n");
}

void viewPasswords() {
    FILE *fp = fopen("passwords.txt", "r");

    char website[50], username[50], password[50];

    printf("\nStored Passwords:\n");

    while (fscanf(fp, "%s %s %s", website, username, password) != EOF) {
        encryptDecrypt(password);
        printf("Website: %s | Username: %s | Password: %s\n",
               website, username, password);
        encryptDecrypt(password); // re-encrypt
    }

    fclose(fp);
}

void searchPassword() {
    FILE *fp = fopen("passwords.txt", "r");

    char website[50], username[50], password[50], search[50];
    int found = 0;

    printf("Enter website to search: ");
    scanf("%s", search);

    while (fscanf(fp, "%s %s %s", website, username, password) != EOF) {
        if (strcmp(website, search) == 0) {
            encryptDecrypt(password);
            printf("Found → Username: %s | Password: %s\n", username, password);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("❌ Not found\n");
    }

    fclose(fp);
}

int main() {
    int choice;

    while (1) {
        printf("\n1.Add Password\n2.View Passwords\n3.Search\n4.Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addPassword(); break;
            case 2: viewPasswords(); break;
            case 3: searchPassword(); break;
            case 4: exit(0);
            default: printf("Invalid choice\n");
        }
    }
}
