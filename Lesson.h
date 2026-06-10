#ifndef LESSON_H
#define LESSON_H

#include <string>
#include "Teacher.h"

using namespace std;

class Lesson {
private:
    string subject;
    Teacher teacher;
    int duration;

public:
    Lesson();
    Lesson(string subj, Teacher teach);
    Lesson(string subj, Teacher teach, int dur);

    string getSubject() const;
    Teacher getTeacher() const;
    int getDuration() const;

    void setSubject(const string& subj);
    void setTeacher(const Teacher& teach);
    void setDuration(int dur);

    void display() const;
};

#endif#pragma once
