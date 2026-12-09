
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<mysql.h>

#define MAX_STUDENTS 100

struct Student
{
    int student_id;
    char name[100];
    int age;
    char gender[15];
    int course_id;
    char contact[20];
    char email[50];
    char address[100];
};

struct Student students[MAX_STUDENTS] = {0};
int studentCount = 0;

void clearInput()
{
    int c = getchar();

    while(c != '\n' && c != EOF)
        c = getchar();
}

void readLine(char str[], int size)
{
    if(fgets(str, size, stdin) == NULL)
    {
        str[0] = '\0';
        return;
    }

    int i = 0;

    while(str[i] != '\0' && str[i] != '\n')
        i++;

    if(str[i] == '\n')
        str[i] = '\0';
    else
        clearInput();
}

int readInt()
{
    char input[100];
    int value;
    char extra;

    while(1)
    {
        if(fgets(input, sizeof(input), stdin) == NULL)
            return 0;

        if(sscanf(input, " %d %c", &value, &extra) == 1)
            return value;

        printf("Invalid input. Enter a number: ");
    }
}

int findStudent(int id)
{
    int i;

    for(i = 0; i < studentCount; i++)
    {
        if(students[i].student_id == id)
            return i;
    }

    return -1;
}

void createStudent()
{
    int id;

    if(studentCount >= MAX_STUDENTS)
    {
        printf("\nStudent limit reached!");
        return;
    }

    printf("\nEnter Student ID: ");
    id = readInt();

    if(id <= 0)
    {
        printf("\nInvalid Student ID!");
        return;
    }

    if(findStudent(id) != -1)
    {
        printf("\nStudent ID already exists!");
        return;
    }

    students[studentCount].student_id = id;

    printf("Enter Student Name: ");
    readLine(students[studentCount].name, 100);

    printf("Enter Age: ");
    students[studentCount].age = readInt();

    if(students[studentCount].age <= 0)
    {
        printf("\nInvalid Age!");
        return;
    }

    printf("Enter Gender: ");
    readLine(students[studentCount].gender, 15);

    printf("Enter Course ID: ");
    students[studentCount].course_id = readInt();

    if(students[studentCount].course_id <= 0)
    {
        printf("\nInvalid Course ID!");
        return;
    }

    printf("Enter Contact Number: ");
    readLine(students[studentCount].contact, 20);

    printf("Enter Email: ");
    readLine(students[studentCount].email, 50);

    printf("Enter Address: ");
    readLine(students[studentCount].address, 100);

    studentCount++;

    printf("\nStudent added successfully!");
}

void viewStudent()
{
    int i;

    if(studentCount == 0)
    {
        printf("\nNo student records found!");
        return;
    }

    printf("\n");
    printf("\n%-8s %-20s %-5s %-10s %-10s %-15s %-25s %-20s",
           "ID", "NAME", "AGE", "GENDER", "COURSE ID", "CONTACT", "EMAIL", "ADDRESS");

    printf("\n");

    for(i = 0; i < studentCount; i++)
    {
        printf("\n%-8d %-20s %-5d %-10s %-10d %-15s %-25s %-20s",
               students[i].student_id,
               students[i].name,
               students[i].age,
               students[i].gender,
               students[i].course_id,
               students[i].contact,
               students[i].email,
               students[i].address);
    }

    printf("\n");
}

void searchStudent()
{
    int id, index;

    printf("\nEnter Student ID to search: ");
    id = readInt();

    index = findStudent(id);

    if(index == -1)
    {
        printf("\nStudent not found!");
        return;
    }

    printf("\nStudent ID: %d", students[index].student_id);
    printf("\nName: %s", students[index].name);
    printf("\nAge: %d", students[index].age);
    printf("\nGender: %s", students[index].gender);
    printf("\nCourse ID: %d", students[index].course_id);
    printf("\nContact: %s", students[index].contact);
    printf("\nEmail: %s", students[index].email);
    printf("\nAddress: %s", students[index].address);
}

void updateStudent()
{
    int id, index, age, course;

    printf("\nEnter Student ID to update: ");
    id = readInt();

    index = findStudent(id);

    if(index == -1)
    {
        printf("\nStudent not found!");
        return;
    }

    printf("\nEnter New Name: ");
    readLine(students[index].name, 100);

    printf("Enter New Age: ");
    age = readInt();

    if(age <= 0)
    {
        printf("\nInvalid Age!");
        return;
    }

    students[index].age = age;

    printf("Enter New Gender: ");
    readLine(students[index].gender, 15);

    printf("Enter New Course ID: ");
    course = readInt();

    if(course <= 0)
    {
        printf("\nInvalid Course ID!");
        return;
    }

    students[index].course_id = course;

    printf("Enter New Contact Number: ");
    readLine(students[index].contact, 20);

    printf("Enter New Email: ");
    readLine(students[index].email, 50);

    printf("Enter New Address: ");
    readLine(students[index].address, 100);

    printf("\nStudent updated successfully!");
}

void deleteStudent()
{
    int id, index, i;

    printf("\nEnter Student ID to delete: ");
    id = readInt();

    index = findStudent(id);

    if(index == -1)
    {
        printf("\nStudent not found!");
        return;
    }

    for(i = index; i < studentCount - 1; i++)
    {
        students[i] = students[i + 1];
    }

    studentCount--;

    printf("\nStudent deleted successfully!");
}

int main()
{
    int choice;

    while(1)
    {
        printf("\n\n===== STUDENT MANAGEMENT SYSTEM =====");
        printf("\n1. Add Student");
        printf("\n2. View Students");
        printf("\n3. Search Student");
        printf("\n4. Update Student");
        printf("\n5. Delete Student");
        printf("\n6. Exit");

        printf("\n\nEnter your choice: ");
        choice = readInt();

        switch(choice)
        {
            case 1:
                createStudent();
                break;

            case 2:
                viewStudent();
                break;

            case 3:
                searchStudent();
                break;

            case 4:
                updateStudent();
                break;

            case 5:
                deleteStudent();
                break;

            case 6:
                printf("\nExiting Student Management System...");
                exit(0);

            default:
                printf("\nInvalid choice!");
        }
    }

    return 0;
}
