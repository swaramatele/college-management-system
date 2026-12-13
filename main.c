#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mysql.h>

MYSQL *conn;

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
void esc(char *to, const char *from) 
{
    mysql_real_escape_string(conn, to, from, strlen(from));
}

int runQuery(const char *query) 
{
    if (mysql_query(conn, query))
    {
        printf("\nDatabase error: %s\n", mysql_error(conn));
        return 0;
    }
    return 1;
}

MYSQL_RES *selectRows(const char *query)
{   if (!runQuery(query))
        return NULL;
    MYSQL_RES *res = mysql_store_result(conn);
    if (res == NULL)
        printf("\nCould not read result: %s\n", mysql_error(conn));
    return res;
}
void connectDB(void) {
    conn = mysql_init(NULL);
    if (conn == NULL) {
        printf("mysql_init failed\n");
        exit(1);
    }
    if (mysql_real_connect(conn, "127.0.0.1", "empuser", "emp123", "college", 3306, NULL, 0) == NULL) {
        printf("Connection failed: %s\n", mysql_error(conn));
        exit(1);
    }
}
#include "employee.c"
#include "course.c"
#include "student.c"

int main() {
    int choice;
    static struct Employee employees[MAX];   
    int employeeCount = 0;               

    connectDB();

    employeeCount = loadEmployees(employees);
    initializedcourses();
    studentCount = loadStudents(students);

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
     mysql_close(conn);
      return 0;
}
