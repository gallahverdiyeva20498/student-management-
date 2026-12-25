#ifndef STUDENT_H
#define STUDENT_H

struct Address {
    char city[50];
    char street[100];
    char country[50];
};

enum Gender {
    MALE,
    FEMALE
};

struct Student {
    int id;
    char firstname[50];
    char lastname[50];
    int age;
    float gpa;
    char email[100];
    char phone[20];
    char major[50];
    int year;
    enum Gender gender;
    struct Address address;
};

#endif
