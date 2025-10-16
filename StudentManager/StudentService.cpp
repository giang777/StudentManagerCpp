#ifndef STUDENT_SERVICE_H
#define STUDENT_SERVICE_H

#include <iostream>
#include <string>
#include <fstream>
#include <iomanip>
#include <math.h>
#include <ctime>
#include "Student.cpp";
#include "NodeStudent.cpp";

class student_service
{
private:
    node_student* node_head;
    node_student* create_student(student* data);
    student* split_data(const std::string& data, char delimiter);
    int size_node = 0;
    float total_student_mark = 0;
    int quantity_vip_pro_rank = 0;
    int quantity_good_rank = 0;
    int quantity_normal_rank = 0;
    int quantity_noob_rank = 0;
    int quantity_least_rank = 0;
    void new_student(student* data);
    void backup_data();
    void sort(int choie);
public:
    student_service();
    ~student_service();
    void menu();
    void load_data();
    void nextOrther();
    void add_student();
    void read_student();
    void remove_student();
    void update_student();
    void search_student();
    void sort_student();
    void statistical();
};

#endif