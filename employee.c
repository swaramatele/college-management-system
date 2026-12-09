#include <stdio.h>
#include <string.h>

#define MAX_EMPLOYEES 100

struct Employee
{
    int id;
    char name[101];
    int dept_id;
    char address[256];
    char post[101];
    int age;
    double salary;
    char phone[21];
};

struct Employee employees[MAX_EMPLOYEES];
int employeeCount = 0;

void clearInputBuffer(void)
{
    int character;

    while ((character = getchar()) != '\n' && character != EOF)
    {
    }
}

void readTextLine(char destinationText[], int maximumLength)
{
    int character;

    if (fgets(destinationText, maximumLength, stdin) == NULL)
    {
        destinationText[0] = '\0';
        return;
    }

    if (strchr(destinationText, '\n') == NULL)
    {
        while ((character = getchar()) != '\n' && character != EOF)
        {
        }
    }

    destinationText[strcspn(destinationText, "\n")] = '\0';
}

int inputEmployee(int employeeIndex)
{
    int existingIndex;

    printf("Employee name: ");
    readTextLine(employees[employeeIndex].name,
                 sizeof(employees[employeeIndex].name));

    printf("Employee ID: ");
    if (scanf("%d", &employees[employeeIndex].id) != 1)
    {
        clearInputBuffer();
        printf("Invalid ID.\n");
        return 0;
    }
    clearInputBuffer();

    for (existingIndex = 0; existingIndex < employeeCount; existingIndex++)
    {
        if (employees[existingIndex].id == employees[employeeIndex].id)
        {
            printf("That employee ID is already in use.\n");
            return 0;
        }
    }

    printf("Department ID: ");
    if (scanf("%d", &employees[employeeIndex].dept_id) != 1)
    {
        clearInputBuffer();
        printf("Invalid department ID.\n");
        return 0;
    }
    clearInputBuffer();

    printf("Address: ");
    readTextLine(employees[employeeIndex].address,
                 sizeof(employees[employeeIndex].address));

    printf("Post: ");
    readTextLine(employees[employeeIndex].post,
                 sizeof(employees[employeeIndex].post));

    printf("Age: ");
    if (scanf("%d", &employees[employeeIndex].age) != 1)
    {
        clearInputBuffer();
        printf("Invalid age.\n");
        return 0;
    }
    clearInputBuffer();

    printf("Salary: ");
    if (scanf("%lf", &employees[employeeIndex].salary) != 1)
    {
        clearInputBuffer();
        printf("Invalid salary.\n");
        return 0;
    }
    clearInputBuffer();

    printf("Phone: ");
    readTextLine(employees[employeeIndex].phone,
                 sizeof(employees[employeeIndex].phone));

    return 1;
}

void displayEmployeeRow(int employeeIndex)
{
    printf("%-5d | %-20.20s | %-8d | %-18.18s | %-20.20s | %-5d | %-12.2f | %-15.15s\n",
           employees[employeeIndex].id,
           employees[employeeIndex].name,
           employees[employeeIndex].dept_id,
           employees[employeeIndex].address,
           employees[employeeIndex].post,
           employees[employeeIndex].age,
           employees[employeeIndex].salary,
           employees[employeeIndex].phone);
}

void searchEmployee(void)
{
    int employeeId;
    int employeeIndex;

    printf("Employee ID to search: ");
    if (scanf("%d", &employeeId) != 1)
    {
        clearInputBuffer();
        printf("Invalid ID.\n");
        return;
    }
    clearInputBuffer();

    for (employeeIndex = 0; employeeIndex < employeeCount; employeeIndex++)
    {
        if (employees[employeeIndex].id == employeeId)
        {
            printf("\n%-5s | %-20s | %-8s | %-18s | %-20s | %-5s | %-12s | %-15s\n",
                   "ID", "Name", "Dept ID", "Address",
                   "Post", "Age", "Salary", "Phone");
            displayEmployeeRow(employeeIndex);
            return;
        }
    }

    printf("Employee not found.\n");
}

void viewAllEmployees(void)
{
    int employeeIndex;

    if (employeeCount == 0)
    {
        printf("No employee records available.\n");
        return;
    }

    printf("\n%-5s | %-20s | %-8s | %-18s | %-20s | %-5s | %-12s | %-15s\n",
           "ID", "Name", "Dept ID", "Address",
           "Post", "Age", "Salary", "Phone");

    for (employeeIndex = 0; employeeIndex < employeeCount; employeeIndex++)
    {
        displayEmployeeRow(employeeIndex);
    }
}

void updateEmployee(void)
{
    int employeeId;
    int employeeIndex;
    int fieldChoice;
    int newIntegerValue;
    int otherIndex;
    double newSalary;

    printf("Employee ID to update: ");
    if (scanf("%d", &employeeId) != 1)
    {
        clearInputBuffer();
        printf("Invalid ID.\n");
        return;
    }
    clearInputBuffer();

    for (employeeIndex = 0; employeeIndex < employeeCount; employeeIndex++)
    {
        if (employees[employeeIndex].id == employeeId)
        {
            break;
        }
    }

    if (employeeIndex == employeeCount)
    {
        printf("Employee not found.\n");
        return;
    }

    printf("Field to update:\n");
    printf("1. Name  2. Department ID  3. Address  4. Post\n");
    printf("5. Age   6. Salary         7. Phone    8. Employee ID\n");
    printf("Choose a field: ");

    if (scanf("%d", &fieldChoice) != 1)
    {
        clearInputBuffer();
        printf("Invalid choice.\n");
        return;
    }
    clearInputBuffer();

    switch (fieldChoice)
    {
        case 1:
            printf("New name: ");
            readTextLine(employees[employeeIndex].name,
                         sizeof(employees[employeeIndex].name));
            break;

        case 2:
            printf("New department ID: ");
            if (scanf("%d", &newIntegerValue) != 1)
            {
                clearInputBuffer();
                printf("Invalid department ID.\n");
                return;
            }
            clearInputBuffer();
            employees[employeeIndex].dept_id = newIntegerValue;
            break;

        case 3:
            printf("New address: ");
            readTextLine(employees[employeeIndex].address,
                         sizeof(employees[employeeIndex].address));
            break;

        case 4:
            printf("New post: ");
            readTextLine(employees[employeeIndex].post,
                         sizeof(employees[employeeIndex].post));
            break;

        case 5:
            printf("New age: ");
            if (scanf("%d", &newIntegerValue) != 1)
            {
                clearInputBuffer();
                printf("Invalid age.\n");
                return;
            }
            clearInputBuffer();
            employees[employeeIndex].age = newIntegerValue;
            break;

        case 6:
            printf("New salary: ");
            if (scanf("%lf", &newSalary) != 1)
            {
                clearInputBuffer();
                printf("Invalid salary.\n");
                return;
            }
            clearInputBuffer();
            employees[employeeIndex].salary = newSalary;
            break;

        case 7:
            printf("New phone: ");
            readTextLine(employees[employeeIndex].phone,
                         sizeof(employees[employeeIndex].phone));
            break;

        case 8:
            printf("New employee ID: ");
            if (scanf("%d", &newIntegerValue) != 1)
            {
                clearInputBuffer();
                printf("Invalid ID.\n");
                return;
            }
            clearInputBuffer();

            for (otherIndex = 0; otherIndex < employeeCount; otherIndex++)
            {
                if (otherIndex != employeeIndex &&
                    employees[otherIndex].id == newIntegerValue)
                {
                    printf("That employee ID is already in use.\n");
                    return;
                }
            }
            employees[employeeIndex].id = newIntegerValue;
            break;

        default:
            printf("Choose a field from 1 to 8.\n");
            return;
    }

    printf("Employee updated.\n");
}

void deleteEmployee(void)
{
    int employeeId;
    int employeeIndex;
    int nextIndex;

    printf("Employee ID to delete: ");
    if (scanf("%d", &employeeId) != 1)
    {
        clearInputBuffer();
        printf("Invalid ID.\n");
        return;
    }
    clearInputBuffer();

    for (employeeIndex = 0; employeeIndex < employeeCount; employeeIndex++)
    {
        if (employees[employeeIndex].id == employeeId)
        {
            break;
        }
    }

    if (employeeIndex == employeeCount)
    {
        printf("Employee not found.\n");
        return;
    }

    for (nextIndex = employeeIndex; nextIndex < employeeCount - 1; nextIndex++)
    {
        employees[nextIndex] = employees[nextIndex + 1];
    }

    employeeCount--;
    printf("Employee deleted.\n");
}

void employeeMenu(void)
{
    int menuChoice;

    printf("Enter details for Employee 1:\n");

    while (!inputEmployee(employeeCount))
    {
        printf("Please enter Employee 1's details again.\n");
    }
    employeeCount++;

    while (1)
    {
        printf("\nEMPLOYEE MENU\n");
        printf("1. Add employee\n");
        printf("2. View all employees\n");
        printf("3. Search by ID\n");
        printf("4. Update one field\n");
        printf("5. Delete employee\n");
        printf("6. Back\n");
        printf("Choose an option: ");

        if (scanf("%d", &menuChoice) != 1)
        {
            clearInputBuffer();
            printf("Invalid choice.\n");
            continue;
        }
        clearInputBuffer();

        switch (menuChoice)
        {
            case 1:
                if (employeeCount == MAX_EMPLOYEES)
                {
                    printf("The limit of 100 employees has been reached.\n");
                }
                else
                {
                    printf("Enter details for Employee %d:\n", employeeCount + 1);

                    if (inputEmployee(employeeCount))
                    {
                        employeeCount++;
                        printf("Employee added.\n");
                    }
                    else
                    {
                        printf("Employee was not added. Choose Add to try again.\n");
                    }
                }
                break;

            case 2:
                viewAllEmployees();
                break;

            case 3:
                searchEmployee();
                break;

            case 4:
                updateEmployee();
                break;

            case 5:
                deleteEmployee();
                break;

            case 6:
                return;

            default:
                printf("Choose a number from 1 to 6.\n");
        }
    }
}