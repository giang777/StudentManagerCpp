#ifndef NODE_STUDENT_H
#define NODE_STUDENT_H

#include "Student.cpp";

struct node_student
{
    student* data;
    node_student* next;
};

struct size_max
{
    int max_size_name;
    int max_size_age;
    int max_size_mark;
    int max_size_rank;
};

#endif