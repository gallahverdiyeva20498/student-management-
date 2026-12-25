#ifndef STUDENT_H
#define STUDENT_H

enum Gender { MALE = 1, FEMALE };

struct Address {
    char city[30];
    char street[50];
    char country[30];
};

struct Student {
    int id;
    char firstname[30];
    char lastname[30];
    int age;
    float gpa;
    char email[50];
    char phone[20];
    char major[30];
    int year;
    enum Gender gender;
    struct Address address;
};

void displayStudent(struct Student student);

#endif
