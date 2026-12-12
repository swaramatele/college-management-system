#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void clearInput(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void readLine(char str[], int size) {
    fgets(str, size, stdin);
    int len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

int readInt()
{
    char input[100];
    int value;
    char extra;

    while (1)
    {
        if (fgets(input, sizeof(input), stdin) == NULL)
            return 0;

        if (sscanf(input, " %d %c", &value, &extra) == 1)
            return value;

        printf("Invalid input. Enter a number: ");
    }
}

#include "employee.c"
#include "course.c"
#include "student.c"

int main() {
    int choice;
    static struct Employee employees[MAX];   
    int employeeCount = 0;               

    do {
        printf("\n===== ADMINISTRATION =====\n");
        printf("1. Employee services\n");
        printf("2. Course services\n");
        printf("3. Student services\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        clearInput();

        switch (choice) {
            case 1: employeeMenu(employees, &employeeCount); 
             break;   
            case 2: courseMenu(); 
             break;
            case 3: studentMenu(); 
             break;
            case 0: printf("Bye\n");
             break;
            default: printf("Invalid choice\n");
        }
    } while (choice != 0);

    return 0;
}
