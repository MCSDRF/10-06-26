#include "Lesson.h"
#include <iostream>

using namespace std;

Lesson::Lesson() : subject("Bez nazvania"), duration(90) {}

Lesson::Lesson(string subj, Teacher teach) : subject(subj), teacher(teach), duration(90) {}

Lesson::Lesson(string subj, Teacher teach, int dur) : subject(subj), teacher(teach), duration(dur) {}

string Lesson::getSubject() const {
    return subject;
}

Teacher Lesson::getTeacher() const {
    return teacher;
}

int Lesson::getDuration() const {
    return duration;
}

void Lesson::setSubject(const string& subj) {
    subject = subj;
}

void Lesson::setTeacher(const Teacher& teach) {
    teacher = teach;
}

void Lesson::setDuration(int dur) {
    duration = dur;
}

void Lesson::display() const {
    cout << "[*] " << subject << " | Prepodavatel: " << teacher.getName();
    if (duration != 90) {
        cout << " | Dlitelnost: " << duration << " min";
    }
}