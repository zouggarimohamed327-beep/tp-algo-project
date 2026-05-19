#include <stdio.h>
#include <string.h>
#include <stdbool.h>

/*
tp algo project :
zouggari mohamed abdellatif
fadel zakaria
gouasmi abdelraouf 
*/
#define MIN_LENGTH 8

int checkLength(char p[], int min) {
    return strlen(p) >= min;
}


int hasUppercase(char p[]) {
    for (int i = 0; p[i] != '\0'; i++) {
        if (p[i] >= 'A' && p[i] <= 'Z')
            return 1;
    }
    return 0;
}


int hasLowercase(char p[]) {
    for (int i = 0; p[i] != '\0'; i++) {
        if (p[i] >= 'a' && p[i] <= 'z')
            return 1;
    }
    return 0;
}


int hasDigit(char p[]) {
    for (int i = 0; p[i] != '\0'; i++) {
        if (p[i] >= '0' && p[i] <= '9')
            return 1;
    }
    return 0;
}


int hasSpecialChar(char p[]) {
    char specials[] = "!#$%&*+-=?^_";
    
    for (int i = 0; p[i] != '\0'; i++) {
        for (int j = 0; specials[j] != '\0'; j++) {
            if (p[i] == specials[j])
                return 1;
        }
    }
    return 0;
}


int hasNoSpace(char p[]) {
    for (int i = 0; p[i] != '\0'; i++) {
        if (p[i] == ' ' || p[i] == '\t')
            return 0;
    }
    return 1;
}


int calculateStrength(char p[]) {
    int score = 0;

    score += checkLength(p, MIN_LENGTH);
    score += hasUppercase(p);
    score += hasLowercase(p);
    score += hasDigit(p);
    score += hasSpecialChar(p);
    score += hasNoSpace(p);

    return score;
}


void printFeedback(char p[]) {
    int score = calculateStrength(p);

    printf("\nScore: %d/6 ", score);

   
    if (score <= 1)
        printf("\033[31m[!] Very Weak -- do not use this password.\033[0m\n");
    else if (score == 2)
        printf("\033[31m[!] Weak -- significant improvements needed.\033[0m\n");
    else if (score == 3)
        printf("\033[33m[ ] Fair -- getting there, but not safe yet.\033[0m\n");
    else if (score == 4)
        printf("\033[34m[+] Good -- a few tweaks and you are set.\033[0m\n");
    else if (score == 5)
        printf("\033[32m[+] Strong -- almost perfect.\033[0m\n");
    else
        printf("\033[32m[*] Very Strong -- excellent password.\033[0m\n");

    if (score == 6) {
        printf("All requirements satisfied.\n");
        return;
    }

    printf("Missing requirements:\n");

    if (!checkLength(p, MIN_LENGTH))
        printf("- At least 8 characters (current: %lu)\n", strlen(p));

    if (!hasUppercase(p))
        printf("- At least one uppercase letter\n");

    if (!hasLowercase(p))
        printf("- At least one lowercase letter\n");

    if (!hasDigit(p))
        printf("- At least one digit\n");

    if (!hasSpecialChar(p))
        printf("- At least one special character (!#$%%&*+-=?^_)\n");

    if (!hasNoSpace(p))
        printf("- No spaces allowed\n");
}

int main() {
    char password[100];

    while (1) {
        printf("\nEnter password (or 'q' to quit): ");
        fgets(password, sizeof(password), stdin);

       
        password[strcspn(password, "\n")] = '\0';

        if (strcmp(password, "q") == 0)
            break;

        printFeedback(password);
    }

    printf("\nProgram exited.\n");
    return 0;
}