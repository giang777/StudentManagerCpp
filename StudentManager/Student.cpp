#ifndef STUDENT_H
#define STUDENT_H

#include <iostream>
#include <string>

class student
{
public:
    student()
    {
    }

    student(const int& id, const std::string& name, const int& age, const float& mark)
    {
        this->id = id;
        this->name = name;
        this->age = age;
        this->mark = mark;
    }

    student(const std::string& name, const int& age, const float& mark)
    {
        this->id = std::time(NULL);
        this->name = name;
        this->age = age;
        this->mark = mark;
    }

    std::string get_name()
    {
        return this->name;
    }

    int get_id()
    {
        return this->id;
    }

    void set_name(const std::string& name)
    {
        this->name = name;
    }

    int get_age()
    {
        return this->age;
    }

    void set_age(const int& age)
    {
        this->age = age;
    }

    float get_mark()
    {
        return this->mark;
    }

    void set_mark(const float& mark)
    {
        this->mark = mark;
    }

    std::string in_line_data()
    {
        return std::to_string(this->id) + ";" + this->name + ";" + std::to_string(this->age) + ";" + std::to_string(this->mark);
    }

    std::string get_rank()
    {
        if (this->mark >= 9)
        {
            return "Vip Pro";
        }

        if (this->mark >= 7 && this->mark < 9)
        {
            return "Good";
        }

        if (this->mark >= 5 && this->mark < 7)
        {
            return "Normal";
        }

        if (this->mark >= 3 && this->mark < 5)
        {
            return "Noob";
        }

        return "Least";
    }

private:
    int id;
    std::string name;
    int age;
    float mark;
};

#endif