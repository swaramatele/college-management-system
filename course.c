#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<mysql.h>

#define MAX_COURSES 10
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

struct Course courses[MAX_COURSES] = {0};
int courseCount = 0;

int findCourse(int id);

int findSubject(int courseIndex, int sem, int subject_id)
{
    int i;

    for (i = 0; i < MAX_SUBJECTS; i++)
    {
        if (courses[courseIndex].semesters[sem - 1].subjects[i].subject_id == subject_id)
            return i;
    }

    return -1;
}

void initializedcourses()
{
    MYSQL_RES *res;
    MYSQL_ROW row;

    memset(courses, 0, sizeof(courses));
    courseCount = 0;

    res = selectRows("SELECT id, name, duration_years, fees, hod_id FROM Course ORDER BY id");

    if (res == NULL)
        return;

    while ((row = mysql_fetch_row(res)) != NULL && courseCount < MAX_COURSES)
    {
        struct Course *c = &courses[courseCount++];

        c->course_id = atoi(row[0]);
        snprintf(c->course_name, sizeof(c->course_name), "%s", row[1]);
        c->duration = atoi(row[2]);
        c->fees = atoi(row[3]);
        snprintf(c->hod_id, sizeof(c->hod_id), "%s", row[4] ? row[4] : "");
    }

    mysql_free_result(res);

    res = selectRows("SELECT course_id, semester_no, subject_id, subject_name, faculty_id FROM CourseSubject");

    if (res == NULL)
        return;

    while ((row = mysql_fetch_row(res)) != NULL)
    {
        int index = findCourse(atoi(row[0]));
        int sem = atoi(row[1]);

        if (index == -1 || sem < 1 || sem > MAX_SEMESTERS)
            continue;

        int i;

        for (i = 0; i < MAX_SUBJECTS; i++)
        {
            struct Subject *s = &courses[index].semesters[sem - 1].subjects[i];

            if (s->subject_id == 0)
            {
                s->subject_id = atoi(row[2]);

                snprintf(s->subject_name, sizeof(s->subject_name), "%s",
                         row[3] ? row[3] : "");

                snprintf(s->faculty_name, sizeof(s->faculty_name), "%s",
                         row[4] ? row[4] : "");

                break;
            }
        }
    }

    mysql_free_result(res);
}

int insertCourse(struct Course *c)
{
    char query[800], name[201], hod[51];

    esc(name, c->course_name);
    esc(hod, c->hod_id);

    snprintf(query, sizeof(query),
             "INSERT INTO Course (id, name, duration_years, fees, hod_id) "
             "VALUES (%d, '%s', %d, %d, '%s')",
             c->course_id, name, c->duration, c->fees, hod);

    return runQuery(query);
}

int updateCourseInDB(struct Course *c)
{
    char query[800], name[201], hod[51];

    esc(name, c->course_name);
    esc(hod, c->hod_id);

    snprintf(query, sizeof(query),
             "UPDATE Course SET name = '%s', duration_years = %d, fees = %d, hod_id = '%s' "
             "WHERE id = %d",
             name, c->duration, c->fees, hod, c->course_id);

    return runQuery(query);
}

int deleteCourseFromDB(int id)
{
    char query[100];

    snprintf(query, sizeof(query), "DELETE FROM Course WHERE id = %d", id);

    return runQuery(query);
}

int saveSubjectInDB(int course_id, int sem, int isNew, struct Subject *s)
{
    char query[800], name[201], faculty[201];

    esc(name, s->subject_name);
    esc(faculty, s->faculty_name);

    if (isNew)
        snprintf(query, sizeof(query),
                 "INSERT INTO CourseSubject (course_id, semester_no, subject_id, subject_name, faculty_id) "
                 "VALUES (%d, %d, %d, '%s', '%s')",
                 course_id, sem, s->subject_id, name, faculty);
    else
        snprintf(query, sizeof(query),
                 "UPDATE CourseSubject SET subject_name = '%s', faculty_id = '%s' "
                 "WHERE course_id = %d AND semester_no = %d AND subject_id = %d",
                 name, faculty, course_id, sem, s->subject_id);

    return runQuery(query);
}

int findCourse(int id)
{
    int i;

    for (i = 0; i < courseCount; i++)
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

    memset(&courses[courseCount], 0, sizeof(courses[courseCount]));
    courses[courseCount].course_id = id;

    printf("Enter Course Name: ");
    readLine(courses[courseCount].course_name, 100);

    printf("Enter Duration (Years): ");
    courses[courseCount].duration = readInt();

    printf("Enter Fees: ");
    courses[courseCount].fees = readInt();

    printf("Enter Head of Department ID: ");
    readLine(courses[courseCount].hod_id, 25);

    if (!insertCourse(&courses[courseCount]))
        return;

    courseCount++;

    printf("\nCOURSE CREATED SUCCESSFULLY\n");
}

void viewCourse()
{
    int i;

    printf("================================================================================\n");
    printf("\nCOURSE DETAILS\n");
    printf("================================================================================\n");

    printf("\n");

    printf("%-12s %-42s %-12s %-12s %-15s\n",
           "Course ID", "Course Name", "Duration", "Fees", "HOD ID");

    printf("--------------------------------------------------------------------------------\n");

    for (i = 0; i < courseCount; i++)
    {
        printf("%-12d %-42s %-12d %-12d %-15s\n",
               courses[i].course_id,
               courses[i].course_name,
               courses[i].duration,
               courses[i].fees,
               courses[i].hod_id);
    }

    printf("================================================================================\n");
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
        printf("HOD ID      : %s\n", courses[index].hod_id);
    }
}

void addSubjectDetails()
{
    int id;
    int index, sem, sub, subject_id;
    int isNew = 0;

    printf("\nEnter Course ID: ");
    id = readInt();

    index = findCourse(id);

    if (index == -1)
    {
        printf("\nCOURSE NOT FOUND IN THE DATA\n");
        return;
    }

    printf("Enter Semester Number (1 to 8): ");
    sem = readInt();

    if (sem < 1 || sem > MAX_SEMESTERS)
    {
        printf("\nINVALID SEMESTER NUMBER\n");
        return;
    }

    printf("Enter Subject ID: ");
    subject_id = readInt();

    sub = findSubject(index, sem, subject_id);

    if (sub == -1)
    {
        for (sub = 0; sub < MAX_SUBJECTS; sub++)
        {
            if (courses[index].semesters[sem - 1].subjects[sub].subject_id == 0)
                break;
        }

        if (sub == MAX_SUBJECTS)
        {
            printf("\nMAXIMUM SUBJECTS REACHED\n");
            return;
        }

        isNew = 1;
    }

    struct Subject entry = {0};

    entry.subject_id = subject_id;

    printf("Enter Subject Name: ");
    readLine(entry.subject_name, 100);

    printf("Enter Faculty Name: ");
    readLine(entry.faculty_name, 100);

    if (!saveSubjectInDB(id, sem, isNew, &entry))
        return;

    courses[index].semesters[sem - 1].subjects[sub] = entry;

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
        printf("================================================================================\n");
        printf("\n SEMESTER %d \n", i + 1);
        printf("================================================================================\n");

        printf("%-35s %-35s %-35s\n",
               "Subject ID", "Subject Name", "Faculty Name");

        printf("--------------------------------------------------------------------------------\n");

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

        printf("================================================================================\n");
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
    printf("\n4. Update HOD ID");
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

    if (!updateCourseInDB(&courses[index]))
    {
        initializedcourses();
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

    if (!deleteCourseFromDB(id))
        return;

    for (i = index; i < courseCount - 1; i++)
    {
        courses[i] = courses[i + 1];
    }

    courseCount--;

    printf("\nCOURSE DELETED SUCCESSFULLY\n");
}

void courseMenu(void)
{
    int choice;

    do
    {
        printf("\n================================");
        printf("\nCOURSE MANAGEMENT SYSTEM\n");
        printf("\n================================");
        printf("\n");

        printf("\n1. Create Course");
        printf("\n2. View All Courses");
        printf("\n3. Search Course");
        printf("\n4. Update Course");
        printf("\n5. Delete Course");
        printf("\n6. Add/Update Subject");
        printf("\n7. View Course and Subject Details");
        printf("\n8. Back");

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
                return;

            default:
                printf("\nINVALID CHOICE\n");
        }

    } while (1);
}
