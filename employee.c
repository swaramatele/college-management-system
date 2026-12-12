#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX 100

struct Employee
{
    int id, age, dept_id;
    char name[20], contact[15], post[20], email[50], address[100];
};
void clearInput(void);
void readLine(char str[], int size);

int linearsearch(struct Employee emp[], int n, int id) {
for (int i = 0; i < n; i++)
    {
        if (emp[i].id == id) {
        return i;
        }}
return -1;
}

int displayall(struct Employee emp[], int n) {
    if (n == 0)
    {
        printf("No employee records found.\n");
        return 0;
    }

    printf("\n");
    printf("-------------------------------------------------------------------------------------------------------------------------------\n");
    printf("%-8s %-18s %-6s %-15s %-15s %-25s %-20s %-10s\n",
           "ID", "NAME", "AGE", "CONTACT", "POST", "EMAIL", "ADDRESS", "DEPT ID");
    printf("----------------------------------------------------------------------------------------------------------------------------\n");

    for (int i = 0; i < n; i++) {
        printf("%-8d %-18s %-6d %-15s %-15s %-25s %-20s %-10d\n",
               emp[i].id,
               emp[i].name,
               emp[i].age,
               emp[i].contact,
               emp[i].post,
               emp[i].email,
               emp[i].address,
               emp[i].dept_id);
    }
    printf("--------------------------------------------------------------------------------------------------------------------------------\n");
    return 0;
}

int create(struct Employee emp[], int n)
{
    for (int i = 0; i < n; i++) {
        printf("\nEmployee %d\n", i + 1);

        printf("Enter employee ID: ");
        scanf("%d", &emp[i].id);
        clearInput();

        printf("Enter employee name: ");
        readLine(emp[i].name, sizeof(emp[i].name));

        printf("Enter employee age: ");
        scanf("%d", &emp[i].age);
        clearInput();

        printf("Enter employee contact number: ");
        scanf("%14s", emp[i].contact);
        clearInput();

        printf("Enter employee post: ");
        readLine(emp[i].post, sizeof(emp[i].post));

        printf("Enter employee email: ");
        scanf("%49s", emp[i].email);
        clearInput();

        printf("Enter employee address: ");
        readLine(emp[i].address, sizeof(emp[i].address));

        printf("Enter employee department ID: ");
        scanf("%d", &emp[i].dept_id);
        clearInput();
    }

    return 0;
}

int deleteby_id(struct Employee emp[], int n, int id)
{
    int index = linearsearch(emp, n, id);

    if (index == -1) {
        printf("Employee with ID %d not found.\n", id);
        return n;
    }
for (int i = index; i < n - 1; i++)
    {
        emp[i] = emp[i + 1];
    }
printf("Employee with ID %d deleted successfully.\n", id);
return n - 1;
}

int update_id(struct Employee emp[], int n, int id) {
    int choice;
    int index = linearsearch(emp, n, id);
    if (index == -1)
    {
        printf("Employee not found.\n");
        return n;
    }
    printf("What do you want to update?\n");
    printf("1. Name\n2. Age\n3. Contact\n4. Post\n5. Email\n6. Address\n");
    printf("Choose a field: ");

    if (scanf("%d", &choice) != 1) {
        clearInput();
        printf("Invalid choice.\n");
        return n;
    }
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
            printf("Enter new contact number: ");
            scanf("%14s", emp[index].contact);
            clearInput();
            break;

        case 4:
            printf("Enter new post: ");
            readLine(emp[index].post, sizeof(emp[index].post));
            break;

        case 5:
            printf("Enter new email: ");
            scanf("%49s", emp[index].email);
            clearInput();
            break;

        case 6:
            printf("Enter new address: ");
            readLine(emp[index].address, sizeof(emp[index].address));
            break;

        default:
            printf("Invalid choice.\n");
            return n;
    }
printf("Employee updated successfully.\n");
    return n;
}

void employeeMenu(struct Employee emp[], int *employeeCount) {
    int choice;
    int id;

    do
    {
        printf("\n===== EMPLOYEE MENU =====\n");
        printf("1. Create details\n");
        printf("2. Display details\n");
        printf("3. Search by employee ID\n");
        printf("4. Delete by employee ID\n");
        printf("5. Update by employee ID\n");
        printf("6. Back to main menu\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            clearInput();
            printf("Invalid choice.\n");
            continue;
        }
        clearInput();

        switch (choice) {
            case 1:
            {
                int count;

                printf("How many employees do you want to add? ");
                if (scanf("%d", &count) != 1)
                {
                    clearInput();
                    printf("Invalid number.\n");
                    break;
                }
                clearInput();

                if (count <= 0 || *employeeCount + count > MAX) {
                    printf("Invalid number of employees.\n");
                    break;
                }

                create(emp + *employeeCount, count);
                *employeeCount += count;
                break;
            }

            case 2:
                displayall(emp, *employeeCount);
                break;

            case 3:
            {
                printf("Enter the employee ID to search: ");
                if (scanf("%d", &id) != 1) {
                    clearInput();
                    printf("Invalid ID.\n");
                    break;
                }
                clearInput();

                int index = linearsearch(emp, *employeeCount, id);

                if (index == -1)
                {
                    printf("Employee not found.\n");
                }
                else {
                    displayall(emp + index, 1);
                }
                break;
            }

            case 4:
                printf("Enter the employee ID to delete: ");
                if (scanf("%d", &id) != 1)
                {
                    clearInput();
                    printf("Invalid ID.\n");
                    break;
                }
                clearInput();

                *employeeCount = deleteby_id(emp, *employeeCount, id);
                break;

            case 5:
                printf("Enter the employee ID to update: ");
                if (scanf("%d", &id) != 1) {
                    clearInput();
                    printf("Invalid ID.\n");
                    break;
                }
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
