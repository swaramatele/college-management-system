
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void clearInput() {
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


#include "employee.c"
#define clearInput course_clearInput
#define readLine   course_readLine
#define readInt    course_readInt
#define main       course_main      
#include "course.c"
#undef main
#undef clearInput
#undef readLine
#undef readInt
#define clearInput student_clearInput
#define readLine   student_readLine
#define readInt    student_readInt
#define main       student_main    
#include "student2.c"
#undef main
#undef clearInput
#undef readLine
#undef readInt

int main() {
    int choice;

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
            case 1: employeeMenu();  break;
            case 2: course_main();   break;   
            case 3: studentMenu();   break;
            case 0: printf("Bye\n"); break;
            default: printf("Invalid choice\n");
        }
    } while (choice != 0);

    return 0;
}
