#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mysql.h>

#define MAX 100

struct Employee
{
    int id, age, dept_id, salary;
    char name[50];
    char phone[11];
    char email[50];
    char post[30];
    char address[100];
};

/* Provided by the shared program */
extern MYSQL *conn;
void clearInput(void);
void readLine(char str[], int size);

int loadEmployees(struct Employee emp[])
{
    int count = 0;

    if (mysql_query(conn,
        "SELECT id, name, dept_id, address, post, age, salary, phone, email "
        "FROM employee"))
    {
        printf("Load failed: %s\n", mysql_error(conn));
        return 0;
    }

    MYSQL_RES *result = mysql_store_result(conn);
    if (result == NULL)
    {
        printf("Could not read employees: %s\n", mysql_error(conn));
        return 0;
    }

    MYSQL_ROW row;
    while ((row = mysql_fetch_row(result)) != NULL && count < MAX)
    {
        emp[count].id = atoi(row[0]);
        snprintf(emp[count].name, sizeof(emp[count].name), "%s", row[1] ? row[1] : "");
        emp[count].dept_id = atoi(row[2]);
        snprintf(emp[count].address, sizeof(emp[count].address), "%s", row[3] ? row[3] : "");
        snprintf(emp[count].post, sizeof(emp[count].post), "%s", row[4] ? row[4] : "");
        emp[count].age = atoi(row[5]);
        emp[count].salary = atoi(row[6]);
        snprintf(emp[count].phone, sizeof(emp[count].phone), "%s", row[7] ? row[7] : "");
        snprintf(emp[count].email, sizeof(emp[count].email), "%s", row[8] ? row[8] : "");
        count++;
    }

    mysql_free_result(result);
    return count;
}

int linearsearch(struct Employee emp[], int n, int id)
{
    for (int i = 0; i < n; i++)
    {
        if (emp[i].id == id)
            return i;
    }
    return -1;
}

int displayall(struct Employee emp[], int n)
{
    if (n == 0)
    {
        printf("No employee records found.\n");
        return 0;
    }

    printf("%-6s %-18s %-8s %-15s %-12s %-5s %-10s %-11s %-25s\n",
           "ID", "NAME", "DEPT ID", "ADDRESS", "POST",
           "AGE", "SALARY", "PHONE", "EMAIL");

    for (int i = 0; i < n; i++)
    {
        printf("%-6d %-18s %-8d %-15s %-12s %-5d %-10d %-11s %-25s\n",
               emp[i].id, emp[i].name, emp[i].dept_id,
               emp[i].address, emp[i].post, emp[i].age,
               emp[i].salary, emp[i].phone, emp[i].email);
    }

    return 0;
}

int create(struct Employee emp[], int n)
{
    for (int i = 0; i < n; i++)
    {
        printf("\nEmployee %d\n", i + 1);

        printf("Enter employee ID: ");
        scanf("%d", &emp[i].id);
        clearInput();

        printf("Enter employee name: ");
        readLine(emp[i].name, sizeof(emp[i].name));

        printf("Enter employee age: ");
        scanf("%d", &emp[i].age);
        clearInput();

        printf("Enter employee phone: ");
        readLine(emp[i].phone, sizeof(emp[i].phone));
        clearInput();

        printf("Enter employee email: ");
        readLine(emp[i].email, sizeof(emp[i].email));

        printf("Enter employee post: ");
        readLine(emp[i].post, sizeof(emp[i].post));

        printf("Enter employee address: ");
        readLine(emp[i].address, sizeof(emp[i].address));

        printf("Enter employee department ID: ");
        scanf("%d", &emp[i].dept_id);
        clearInput();

        printf("Enter employee salary: ");
        scanf("%d", &emp[i].salary);
        clearInput();

        char query[800];
        snprintf(query, sizeof(query),
            "INSERT INTO employee "
            "(id, name, dept_id, address, post, age, salary, phone, email) "
            "VALUES (%d, '%s', %d, '%s', '%s', %d, %d, '%s', '%s')",
            emp[i].id, emp[i].name, emp[i].dept_id,
            emp[i].address, emp[i].post, emp[i].age,
            emp[i].salary, emp[i].phone, emp[i].email);

        if (mysql_query(conn, query))
        {
            printf("Could not save employee: %s\n", mysql_error(conn));
            return i;
        }
    }

    return n;
}

int deleteby_id(struct Employee emp[], int n, int id)
{
    int index = linearsearch(emp, n, id);

    if (index == -1)
    {
        printf("Employee with ID %d not found.\n", id);
        return n;
    }

    char query[100];
    snprintf(query, sizeof(query),
             "DELETE FROM employee WHERE id = %d", id);

    if (mysql_query(conn, query))
    {
        printf("Could not delete employee: %s\n", mysql_error(conn));
        return n;
    }

    for (int i = index; i < n - 1; i++)
        emp[i] = emp[i + 1];

    printf("Employee with ID %d deleted successfully.\n", id);
    return n - 1;
}

int update_id(struct Employee emp[], int n, int id)
{
    int choice;
    int index = linearsearch(emp, n, id);

    if (index == -1)
    {
        printf("Employee not found.\n");
        return n;
    }

    printf("What do you want to update?\n");
    printf("1. Name  2. Age  3. Phone  4. Email\n");
    printf("5. Post  6. Address  7. Department ID  8. Salary\n");
    printf("Choose a field: ");

    scanf("%d", &choice);
    clearInput();

    switch (choice)
    {
        case 1:
            printf("Enter new name: ");
            readLine(emp[index].name, sizeof(emp[index].name));
            break;
        case 2:
            printf("Enter new age: ");
            scanf("%d", &emp[index].age);
            clearInput();
            break;
        case 3:
            printf("Enter new phone: ");
            readLine(emp[index].phone, sizeof(emp[index].phone));
            break;
        case 4:
            printf("Enter new email: ");
            readLine(emp[index].email, sizeof(emp[index].email));
            break;
        case 5:
            printf("Enter new post: ");
            readLine(emp[index].post, sizeof(emp[index].post));
            break;
        case 6:
            printf("Enter new address: ");
            readLine(emp[index].address, sizeof(emp[index].address));
            break;
        case 7:
            printf("Enter new department ID: ");
            scanf("%d", &emp[index].dept_id);
            clearInput();
            break;
        case 8:
            printf("Enter new salary: ");
            scanf("%d", &emp[index].salary);
            clearInput();
            break;
        default:
            printf("Invalid choice.\n");
            return n;
    }

    char query[800];
    snprintf(query, sizeof(query),
        "UPDATE employee SET name='%s', dept_id=%d, address='%s', "
        "post='%s', age=%d, salary=%d, phone='%s', email='%s' WHERE id=%d",
        emp[index].name, emp[index].dept_id, emp[index].address,
        emp[index].post, emp[index].age, emp[index].salary,
        emp[index].phone, emp[index].email, emp[index].id);

    if (mysql_query(conn, query))
        printf("Could not update employee: %s\n", mysql_error(conn));
    else
        printf("Employee updated successfully.\n");

    return n;
}

void employeeMenu(struct Employee emp[], int *employeeCount)
{
    int choice;
    int id;

    do
    {
        printf("\n===== EMPLOYEE MENU =====\n");
        printf("1. Add employee\n");
        printf("2. View all employees\n");
        printf("3. Search by employee ID\n");
        printf("4. Delete by employee ID\n");
        printf("5. Update by employee ID\n");
        printf("6. Back to main menu\n");
        printf("Enter your choice: ");

        scanf("%d", &choice);
        clearInput();

        switch (choice)
        {
            case 1:
        {
            int n;

            printf("How many employees do you want to add? ");
            if (scanf("%d", &n) != 1)
            {
                clearInput();
                printf("Invalid number.\n");
                break;
            }
            clearInput();

            if (n <= 0 || *employeeCount + n > MAX)
            {
                printf("Invalid number of employees.\n");
                break;
            }

            int added = create(emp + *employeeCount, n);
            *employeeCount += added;
            printf("%d of %d employees added.\n", added, n);
            break;
        }

            case 2:
                displayall(emp, *employeeCount);
                break;

            case 3:
            {
                printf("Enter employee ID to search: ");
                scanf("%d", &id);
                clearInput();

                int index = linearsearch(emp, *employeeCount, id);
                if (index == -1)
                    printf("Employee not found.\n");
                else
                    displayall(emp + index, 1);
                break;
            }

            case 4:
                printf("Enter employee ID to delete: ");
                scanf("%d", &id);
                clearInput();
                *employeeCount = deleteby_id(emp, *employeeCount, id);
                break;

            case 5:
                printf("Enter employee ID to update: ");
                scanf("%d", &id);
                clearInput();
                update_id(emp, *employeeCount, id);
                break;

            case 6:
                break;

            default:
                printf("Invalid choice. Please choose 1 to 6.\n");
        }
    } while (choice != 6);
}
