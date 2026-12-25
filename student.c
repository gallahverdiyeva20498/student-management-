#include <stdio.h>
#include "student.h"

void displayStudent(struct Student student) 
{

    printf("\n Student Information \n");

    printf("ID: %d\n", student.id);
    printf("First Name: %s\n", student.firstname);
    printf("Last Name: %s\n", student.lastname);
    printf("Age: %d\n", student.age);
    printf("GPA: %.2f\n", student.gpa);
    printf("Email: %s\n", student.email);
    printf("Phone: %s\n", student.phone);
    printf("Major: %s\n", student.major);
    printf("Year: %d\n", student.year);

    printf("Gender: %s\n",
           student.gender == MALE ? "Male" : "Female");

    printf("City: %s\n", student.address.city);
    printf("Street: %s\n", student.address.street);
    printf("Country: %s\n", student.address.country);
}
