#include<stdio.h>
#include<stdlib.h>
#include<string.h>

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


MYSQL *conn;

// copies every row of the Student table into the array and returns how many it copied
int loadStudents(struct Student s[]) {
    int count = 0;
    if (mysql_query(conn, "SELECT student_id, name, age, gender, course_id, contact, email, address "
                          "FROM Student ORDER BY student_id")) {
        printf("Load failed: %s\n", mysql_error(conn));
        return 0;
    }
    MYSQL_RES *res = mysql_store_result(conn);
    MYSQL_ROW row;
    while ((row = mysql_fetch_row(res)) != NULL && count < MAX) {
        s[count].student_id = atoi(row[0]);
        snprintf(s[count].name, sizeof(s[count].name), "%s", row[1] ? row[1] : "");
        s[count].age = row[2] ? atoi(row[2]) : 0;
        snprintf(s[count].gender, sizeof(s[count].gender), "%s", row[3] ? row[3] : "");
        s[count].course_id = row[4] ? atoi(row[4]) : 0;
        snprintf(s[count].contact, sizeof(s[count].contact), "%s", row[5] ? row[5] : "");
        snprintf(s[count].email, sizeof(s[count].email), "%s", row[6] ? row[6] : "");
        snprintf(s[count].address, sizeof(s[count].address), "%s", row[7] ? row[7] : "");
        count++;
    }
    mysql_free_result(res);
    return count;
}

int courseExists(int id) {
    char query[100];
    snprintf(query, sizeof(query), "SELECT 1 FROM Course WHERE id = %d", id);
    if (mysql_query(conn, query)) {
        printf("Could not check course: %s\n", mysql_error(conn));
        return 0;
    }
    MYSQL_RES *res = mysql_store_result(conn);
    if (res == NULL) {
        printf("Could not read result: %s\n", mysql_error(conn));
        return 0;
    }
    int found = (mysql_num_rows(res) > 0);
    mysql_free_result(res);
    return found;
}



// saves one student in the MySQL table; returns 1 if it worked, 0 if not
int insertStudent(struct Student *s) {
    char query[1200], name[201], gender[31], contact[41], email[101], address[201];
    esc(name, s->name);
    esc(gender, s->gender);
    esc(contact, s->contact);
    esc(email, s->email);
    esc(address, s->address);
    snprintf(query, sizeof(query),
             "INSERT INTO Student (student_id, name, age, gender, course_id, contact, email, address) "
             "VALUES (%d, '%s', %d, '%s', %d, '%s', '%s', '%s')",
             s->student_id, name, s->age, gender, s->course_id, contact, email, address);

    if (mysql_query(conn, query)) {
        printf("Could not save to MySQL: %s\n", mysql_error(conn));
        return 0;
    }
    return 1;
}

// saves all the fields of one student in MySQL; returns 1 if it worked, 0 if not
int updateStudentInDB(struct Student *s) {
    char query[1200], name[201], gender[31], contact[41], email[101], address[201];
    esc(name, s->name);
    esc(gender, s->gender);
    esc(contact, s->contact);
    esc(email, s->email);
    esc(address, s->address);
    snprintf(query, sizeof(query),
             "UPDATE Student SET name = '%s', age = %d, gender = '%s', course_id = %d, "
             "contact = '%s', email = '%s', address = '%s' WHERE student_id = %d",
             name, s->age, gender, s->course_id, contact, email, address, s->student_id);

    if (mysql_query(conn, query)) {
        printf("Could not update in MySQL: %s\n", mysql_error(conn));
        return 0;
    }
    return 1;
}


// removes one student from the MySQL table; returns 1 if it worked, 0 if not
int deleteStudentFromDB(int id) {
    char query[100];
    snprintf(query, sizeof(query), "DELETE FROM Student WHERE student_id = %d", id);

    if (mysql_query(conn, query)) {
        printf("Could not delete from MySQL: %s\n", mysql_error(conn));
        return 0;
    }
    return 1;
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
    printf("\n%-8s %-20s %-5s %-10s %-10s %-15s %-20s %-25s",
           "ID", "NAME", "AGE", "GENDER", "COURSE ID", "CONTACT", "EMAIL", "ADDRESS");
    for(i = 0; i < studentCount; i++)
    {
        printf("\n%-8d %-20s %-5d %-10s %-10d %-15s %-20s %-25s",
               students[i].student_id,
               students[i].name,
               students[i].age,
               students[i].gender,
               students[i].course_id,
               students[i].contact,
               students[i].email,
               students[i].address);
    }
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

void studentMenu(void)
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
                break;

            default:
                printf("\nInvalid choice!");
        }
    }
}
