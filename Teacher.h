#pragma once
#ifndef TEACHER_H
#define TEACHER_H

#include <string>

using namespace std;

class Teacher {
private:
    string name;
    string specialization;

public:
    Teacher();
    Teacher(string n, string spec = "");

    string getName() const;
    string getSpecialization() const;

    void setName(const string& n);
    void setSpecialization(const string& spec);

    bool operator==(const Teacher& other) const;
};

#endif