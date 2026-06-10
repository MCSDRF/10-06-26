#pragma once
#ifndef SCHEDULE_H
#define SCHEDULE_H

#include <map>
#include <vector>
#include <string>
#include "Lesson.h"

using namespace std;

class Schedule {
private:
    map<string, vector<Lesson> > timetable;

    string toLower(const string& str) const;

public:
    void addLesson();
    void removeLesson();
    void showAllLessons() const;
    void findLessonsByTeacher() const;
    void showMenu() const;
};

#endif