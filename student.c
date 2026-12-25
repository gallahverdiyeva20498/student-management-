#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "student.h"

static const char *facultyNames[FACULTY_COUNT] = {"Engineering", "IT", "Economics", "Law", "Other"};

static int containsText(const char *text, const char *part)
{
    size_t i, j;
    for (i = 0; text[i] != '\0'; i++) {
        for (j = 0; part[j] != '\0'; j++) {
            if (tolower((unsigned char)text[i + j]) != tolower((unsigned char)part[j]))
                break;
        }
        if (part[j] == '\0')
            return 1;
    }
    return 0;
}

int parseInt(const char *text, int min, int max, int *result)
{
    char *end;
    long value = strtol(text, &end, 10);
    if (end == text || *end != '\0' || value < min || value > max)
        return 0;
    *result = (int)value;
    return 1;
}

static int parseGpa(const char *text, double *result)
{
    char *end;
    double value = strtod(text, &end);
    if (end == text || *end != '\0' || !(value >= 0 && value <= 100))
        return 0;
    *result = value;
    return 1;
}

static int parseFaculty(const char *text, Faculty *result)
{
    int i, number;
    if (parseInt(text, 1, FACULTY_COUNT, &number)) {
        *result = (Faculty)(number - 1);
        return 1;
    }
    for (i = 0; i < FACULTY_COUNT; i++) {
        if (strlen(text) == strlen(facultyNames[i]) && containsText(facultyNames[i], text)) {
            *result = (Faculty)i;
            return 1;
        }
    }
    return 0;
}

static int setText(char *target, const char *value)
{
    if (value[0] == '\0' || strlen(value) >= TEXT_SIZE || strpbrk(value, "|\r\n") != NULL)
        return 0;
    strcpy(target, value);
    return 1;
}

int setField(Student *student, Field field, const char *value)
{
    switch (field) {
    case F_ID:      return parseInt(value, 1, 1000000, &student->id);
    case F_NAME:    return setText(student->name.first, value);
    case F_SURNAME: return setText(student->name.last, value);
    case F_CITY:    return setText(student->city, value);
    case F_FACULTY: return parseFaculty(value, &student->faculty);
    case F_COURSE:  return parseInt(value, 1, 6, &student->course);
    case F_AGE:     return parseInt(value, 15, 100, &student->age);
    case F_GPA:     return parseGpa(value, &student->gpa);
    }
    return 0;
}

int matchField(const Student *student, Field field, const char *value)
{
    Student wanted = *student;

    if (field == F_NAME)
        return containsText(student->name.first, value);
    if (field == F_SURNAME)
        return containsText(student->name.last, value);
    if (field == F_CITY)
        return containsText(student->city, value);

    if (!setField(&wanted, field, value))
        return 0;
    return compareStudents(student, &wanted, field) == 0;
}

int compareStudents(const Student *a, const Student *b, Field field)
{
    switch (field) {
    case F_ID:      return a->id - b->id;
    case F_NAME:    return strcmp(a->name.first, b->name.first);
    case F_SURNAME: return strcmp(a->name.last, b->name.last);
    case F_CITY:    return strcmp(a->city, b->city);
    case F_FACULTY: return (int)a->faculty - (int)b->faculty;
    case F_COURSE:  return a->course - b->course;
    case F_AGE:     return a->age - b->age;
    case F_GPA:     return (a->gpa > b->gpa) - (a->gpa < b->gpa);
    }
    return 0;
}

void printStudent(const Student *student)
{
    printf("ID: %d | %s %s | %s | %s | course %d | age %d | GPA %.2f\n",
           student->id, student->name.first, student->name.last, student->city,
           facultyNames[student->faculty], student->course, student->age, student->gpa);
}

void printFields(void)
{
    printf("1.ID 2.Name 3.Surname 4.City 5.Faculty 6.Course 7.Age 8.GPA\n");
}

void printFaculties(void)
{
    int i;
    for (i = 0; i < FACULTY_COUNT; i++)
        printf("%d.%s ", i + 1, facultyNames[i]);
    printf("\n");
}
