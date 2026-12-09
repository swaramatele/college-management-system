#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<mysql.h>


#define MAX_COURSES 5
#define MAX_SEMESTERS 8
#define MAX_SUBJECTS 6

struct Subject 
{
  int subject_id;
  char subject_name[100];
  char faculty_name[100];
};

struct Semester
{
    int semester_no;
    struct Subject subjects[MAX_SUBJECTS]; 
};

struct Course
{
  int course_id;
  char course_name[100];
  int duration;
  int fees;
  char hod_id[25];

  struct Semester semesters[MAX_SEMESTERS];
};
void clearInput() 
{
    int c = getchar();
    while (c != '\n')
        c = getchar();
}

void readLine(char str[], int size) 
{
    fgets(str, size, stdin);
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

    while (1)
    {
        if (fgets(input, sizeof(input), stdin) == NULL)
            return 0;

        if (sscanf(input, " %d %c", &value, &extra) == 1)
            return value;

        printf("Invalid input");
    }
}

struct Course courses[MAX_COURSES] = {0};
int courseCount = 0;

void initializedcourses()
{
     int i;
     courseCount = 5;
    {
        courses[0].course_id = 101;
        strcpy(courses[0].course_name, "COMPUTER ENGINEERING");
        courses[0].duration = 4;
        courses[0].fees = 150000;
        strcpy(courses[0].hod_id, "SCOEHOD1");

        courses[1].course_id = 102;
        strcpy(courses[1].course_name, "INFORMATION TECHNOLOGY");
        courses[1].duration = 4;
        courses[1].fees = 140000;
        strcpy(courses[1].hod_id, "SCOEHOD2");

        courses[2].course_id = 103;
        strcpy(courses[2].course_name, "CSE(AIML)");
        courses[2].duration = 4;
        courses[2].fees = 240000;
        strcpy(courses[2].hod_id, "SCOEHOD3");

        courses[3].course_id = 104;
        strcpy(courses[3].course_name, "CSE(DS)");
        courses[3].duration = 4;
        courses[3].fees = 230000;
        strcpy(courses[3].hod_id, "SCOEHOD4");

        courses[4].course_id = 105;
        strcpy(courses[4].course_name, "CIVIL ENGINEERING");
        courses[4].duration = 4;
        courses[4].fees = 130000;
        strcpy(courses[4].hod_id, "SCOEHOD5");
    };

    for (i = 0; i < MAX_COURSES; i++)
    {
        int j, k;

        for (j = 0; j < MAX_SEMESTERS; j++)
        {
            courses[i].semesters[j].semester_no = j + 1;

            for (k = 0; k < MAX_SUBJECTS; k++)
            {
                courses[i].semesters[j].subjects[k].subject_id = 0;
            }
        }
    }
}

int findCourse(int id)
{
    int i;
    for(i = 0; i < courseCount; i++)
    {
        if (courses[i].course_id == id)
        return i;
    }
    return -1;
}    
     
    void createCourse()
{
    int id;

    if (courseCount == MAX_COURSES)
    {
        printf("\nCOURSE CANNOT BE INSERTED\n");
        return;
    }

    printf("\nEnter Course ID: ");
    id = readInt();

    if (findCourse(id) != -1)
    {
        printf("\nCOURSE ID ALREADY EXIT\n");
        return;
    }

    courses[courseCount].course_id = id;

    printf("Enter Course Name: ");
    readLine(courses[courseCount].course_name, 100);

    printf("Enter Duration (Years): ");
    courses[courseCount].duration = readInt();

    printf("Enter Fees: ");
    courses[courseCount].fees = readInt();

    printf("Enter Head of Department ID: ");
    readLine(courses[courseCount].hod_id, 25);

    courseCount++;

    printf("\nCOURSE CREATED SUCCESSFULLY\n");
}

void viewCourse()
{
    int i;

    printf("\nCOURSE DETAILS\n");

    printf("\n");

    printf("%-12s %-42s %-12s %-12s %-15s\n",
        "Course ID", "Course Name", "Duration", "Fees", "HOD ID");

    for(i = 0; i < courseCount; i++)
    {
      printf("%-12d %-42s %-12d %-12d %-15s\n",
       courses[i].course_id,
       courses[i].course_name,
       courses[i].duration,
       courses[i].fees,
       courses[i].hod_id);
    }
     printf("Total Courses: %d\n", courseCount);
}

void searchCourse()
{
    int id, index;

    printf("\nEnter Course ID to Search: ");
    id = readInt();

    index = findCourse(id);

    if (index == -1)
    {
        printf("\nCOURSE NOT FOUND IN DATA\n");
    }
    else
    {
        printf("\nCourse Found in the Data\n");
        printf("Course ID   : %d\n", courses[index].course_id);
        printf("Course Name : %s\n", courses[index].course_name);
        printf("Duration    : %d Years\n", courses[index].duration);
        printf("Fees        : %d\n", courses[index].fees);
        printf("Teacher ID  : %s\n", courses[index].hod_id);
    }
}

void addSubjectDetails()
{
    char id;
    int index, sem, sub;

    printf("\nEnter Course ID: ");
    id = readInt();

    index = findCourse(id);

    if (index == -1)
    {
        printf("\nCOURSE FOUND IN THE DATA\n");
        return;
    }

    printf("Enter Semester Number (1 to 8): ");
    sem = readInt();

    if (sem < 1 || sem > MAX_SEMESTERS)
    {
        printf("\nINVALID SEMESTER NUMBER\n");
        return;
    }

    printf("Enter Subject Number (1 to 6): ");
    sub = readInt();

    if (sub < 1 || sub > MAX_SUBJECTS)
    {
        printf("\nINVALID SUBJECT NUMBER\n");
        return;
    }

    printf("Enter Subject ID: ");
    courses[index].semesters[sem - 1].subjects[sub - 1].subject_id =
        readInt();

    printf("Enter Subject Name: ");
    readLine(courses[index].semesters[sem - 1].subjects[sub - 1].subject_name,
        100);

    printf("Enter Faculty Name: ");
    readLine(courses[index].semesters[sem - 1].subjects[sub - 1].faculty_name,
        100);

    printf("\nSUBJECT DETAILS SAVED SUCCESSFULLY IN DATA\n");
}

void viewCoursesubjectDetails()
{
    int id, index, i, j;

    printf("\nEnter Course ID: ");
    id = readInt();

    index = findCourse(id);

    if (index == -1)
    {
        printf("\nCOURSE NOT FOUND IN DATA\n");
        return;
    }
    printf("\nCourse Name: %s\n", courses[index].course_name);

    for (i = 0; i < MAX_SEMESTERS; i++)
    {
        printf("\n SEMESTER %d \n", i + 1);

        printf("%-35s %-35s %-35s\n",
               "Subject ID", "Subject Name", "Faculty Name");

        for (j = 0; j < MAX_SUBJECTS; j++)
        {
            struct Subject *s =
                &courses[index].semesters[i].subjects[j];

            if (s->subject_id != 0)
            {
                printf("%-35d %-35s %-35s\n",
                       s->subject_id,
                       s->subject_name,
                       s->faculty_name);
            }
        }
    }
}
void updateCourse()
{
    int id, index, choice;

    printf("\nEnter Course ID to Update: ");
    id = readInt();

    index = findCourse(id);

    if (index == -1)
    {
        printf("\nCOURSE NOT FOUND\n");
        return;
    }

    printf("\n1. Update Course Name");
    printf("\n2. Update Duration");
    printf("\n3. Update Fees");
    printf("\n4. Update Teacher ID");
    printf("\nEnter Choice: ");

    choice = readInt();

    switch (choice)
    {
        case 1:
            printf("Enter New Course Name: ");
            readLine(courses[index].course_name, 100);
            break;

        case 2:
            printf("Enter New Duration: ");
            courses[index].duration = readInt();
            break;

        case 3:
            printf("Enter New Fees: ");
            courses[index].fees = readInt();
            break;

        case 4:
            printf("Enter New HOD ID: ");
            readLine(courses[index].hod_id, 25);
            break;

        default:
            printf("\nInvalid choice!\n");
            return;
    }

    printf("\nCOURSE UPDATED SUCCESSFULLY IN THE DATA\n");
}
void deleteCourse()
{
    int id, index, i;

    printf("\nEnter Course ID to Delete: ");
    id = readInt();

    index = findCourse(id);

    if (index == -1)
    {
        printf("\nCourse not found!\n");
        return;
    }

    for (i = index; i < courseCount - 1; i++)
    {
        courses[i] = courses[i + 1];
    }

    courseCount--;

    printf("\nCOURSE DELETED SUCCESSFULLY\n");
}

int main()
{
    int choice;

    initializedcourses();

    do
    {

        printf("\nCOURSE MANAGEMENT SYSTEM\n");
        printf("\n");

        printf("\n1. Create Course");
        printf("\n2. View All Courses");
        printf("\n3. Search Course");
        printf("\n4. Update Course");
        printf("\n5. Delete Course");
        printf("\n6. Add/Update Subject and Lab");
        printf("\n7. View Course and Subject Details");
        printf("\n8. Exit");

        printf("\n\nEnter Your Choice: ");
        choice = readInt();

        switch (choice)
        {
            case 1:
                createCourse();
                break;

            case 2:
                viewCourse();
                break;

            case 3:
                searchCourse();
                break;

            case 4:
                updateCourse();
                break;

            case 5:
                deleteCourse();
                break;

            case 6:
                addSubjectDetails();
                break;

            case 7:
                viewCoursesubjectDetails();
                break;

            case 8:
                exit(0);
                break;

            default:
                printf("\nINVALID CHOICE\n");
        }

    } while (choice != 8);

    return 0;
}