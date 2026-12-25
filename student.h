#ifndef STUDENT_H
#define STUDENT_H

#define TEXT_SIZE 64
#define FIELD_COUNT 8

typedef enum { ENGINEERING, IT, ECONOMICS, LAW, OTHER, FACULTY_COUNT } Faculty;

typedef enum { F_ID = 1, F_NAME, F_SURNAME, F_CITY, F_FACULTY, F_COURSE, F_AGE, F_GPA } Field;

typedef struct {
    char first[TEXT_SIZE];
    char last[TEXT_SIZE];
} Name;

typedef struct {
    int id;
    Name name;
    char city[TEXT_SIZE];
    Faculty faculty;
    int course;
    int age;
    double gpa;
} Student;

int parseInt(const char *text, int min, int max, int *result);
int setField(Student *student, Field field, const char *value);
int matchField(const Student *student, Field field, const char *value);
int compareStudents(const Student *a, const Student *b, Field field);
void printStudent(const Student *student);
void printFields(void);
void printFaculties(void);

#endif
