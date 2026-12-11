
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mysql.h>

MYSQL *conn;   
void connectDB() {
    conn = mysql_init(NULL);
    if (conn == NULL) {
        printf("mysql_init failed\n");
        exit(1);
    }
    if (mysql_real_connect(conn, "127.0.0.1", "collegeuser", "college123",
                           "college", 3306, NULL, 0) == NULL) {
        printf("Database connection failed: %s\n", mysql_error(conn));
        exit(1);
    }
    printf("Connected to MySQL.\n");
}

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
#include "course.c"     
#include "student2.c"    

int main() {
    int choice;

    connectDB();
    loadEmployees();
    loadCourses();
    loadStudents();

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
            case 1: employeeMenu(); break;
            case 2: courseMenu();   break;
            case 3: studentMenu();  break;
            case 0: mysql_close(conn); printf("Bye\n"); break;
            default: printf("Invalid choice\n");
        }
    } while (choice != 0);

    return 0;
}
