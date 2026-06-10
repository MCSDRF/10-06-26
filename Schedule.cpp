#include "Schedule.h"
#include <iostream>
#include <algorithm>
#include <cctype>
#include <limits>

using namespace std;

string Schedule::toLower(const string& str) const {
    string result = str;
    transform(result.begin(), result.end(), result.begin(), ::tolower);
    return result;
}

void Schedule::addLesson() {
    cout << "\n[+] DOBAVLENIE UROKA\n";
    cout << "+---------------------------------+\n";

    string day, subject, teacherName;

    cout << "| Vvedite den nedeli: ";
    cin.ignore();
    getline(cin, day);

    if (day.empty()) {
        cout << "| [X] Den ne mozhet byt pustym!\n";
        cout << "+---------------------------------+\n";
        return;
    }

    cout << "| Vvedite predmet: ";
    getline(cin, subject);

    if (subject.empty()) {
        cout << "| [X] Predmet ne mozhet byt pustym!\n";
        cout << "+---------------------------------+\n";
        return;
    }

    cout << "| Vvedite prepodavatelya: ";
    getline(cin, teacherName);

    if (teacherName.empty()) {
        cout << "| [X] Prepodavatel ne mozhet byt pustym!\n";
        cout << "+---------------------------------+\n";
        return;
    }

    Teacher teacher(teacherName);
    Lesson newLesson(subject, teacher);

    timetable[day].push_back(newLesson);

    cout << "| [V] Urok uspeshno dobavlen!\n";
    cout << "| Data: " << day << "\n";
    cout << "| Predmet: " << subject << "\n";
    cout << "| Prepodavatel: " << teacherName << "\n";
    cout << "+---------------------------------+\n";
}

void Schedule::removeLesson() {
    if (timetable.empty()) {
        cout << "\n[X] Raspisanie pusto. Nichego udalyat.\n";
        return;
    }

    showAllLessons();

    cout << "\n[-] UDALENIE UROKA\n";
    cout << "+---------------------------------+\n";

    string day;
    cout << "| Vvedite den nedeli: ";
    cin.ignore();
    getline(cin, day);

    map<string, vector<Lesson> >::iterator it = timetable.find(day);
    if (it == timetable.end()) {
        cout << "| [X] Den \"" << day << "\" ne nayden v raspisanii.\n";
        cout << "+---------------------------------+\n";
        return;
    }

    if (it->second.empty()) {
        cout << "| [X] V etot den net zanyatiy.\n";
        cout << "+---------------------------------+\n";
        return;
    }

    cout << "|\n| Uroki v " << day << ":\n";
    for (size_t i = 0; i < it->second.size(); ++i) {
        cout << "|   " << i + 1 << ". ";
        it->second[i].display();
        cout << "\n";
    }

    cout << "|\n| Vvedite nomer uroka dlya udaleniya (1-" << it->second.size() << "): ";
    int num;
    cin >> num;

    if (cin.fail() || num < 1 || num > static_cast<int>(it->second.size())) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "| [X] Neverniy nomer!\n";
        cout << "+---------------------------------+\n";
        return;
    }

    string removedSubject = it->second[num - 1].getSubject();
    it->second.erase(it->second.begin() + num - 1);

    cout << "| [V] Urok \"" << removedSubject << "\" udalen!\n";

    if (it->second.empty()) {
        timetable.erase(it);
        cout << "| [i] Den \"" << day << "\" polnostyu ochishchen.\n";
    }

    cout << "+---------------------------------+\n";
}

void Schedule::showAllLessons() const {
    if (timetable.empty()) {
        cout << "\n[i] Raspisanie pusto. Dobavte uroki cherez punkt 2.\n";
        return;
    }

    cout << "\n=========================================\n";
    cout << "         POLNOE RASPISANIE\n";
    cout << "=========================================\n";

    int totalLessons = 0;
    for (map<string, vector<Lesson> >::const_iterator it = timetable.begin(); it != timetable.end(); ++it) {
        string day = it->first;
        const vector<Lesson>& lessons = it->second;

        cout << "\n[Data] " << day << ":\n";
        cout << "   -----------------------------\n";

        for (size_t i = 0; i < lessons.size(); ++i) {
            cout << "   " << i + 1 << ". ";
            lessons[i].display();
            cout << "\n";
            totalLessons++;
        }
    }

    cout << "\n=========================================\n";
    cout << "[i] Itogo: " << totalLessons << " urokov v " << timetable.size() << " dnyakh\n";
    cout << "=========================================\n";
}

void Schedule::findLessonsByTeacher() const {
    cout << "\n[?] POISK PO PREPODAVATELYu\n";
    cout << "+---------------------------------+\n";

    string teacherName;
    cout << "| Vvedite imya prepodavatelya: ";
    cin.ignore();
    getline(cin, teacherName);

    if (teacherName.empty()) {
        cout << "| [X] Imya prepodavatelya ne mozhet byt pustym!\n";
        cout << "+---------------------------------+\n";
        return;
    }

    bool found = false;
    cout << "|\n| Rezultaty poiska dlya \"" << teacherName << "\":\n";
    cout << "|\n";

    for (map<string, vector<Lesson> >::const_iterator it = timetable.begin(); it != timetable.end(); ++it) {
        string day = it->first;
        const vector<Lesson>& lessons = it->second;
        vector<string> teacherLessons;

        for (size_t i = 0; i < lessons.size(); ++i) {
            if (toLower(lessons[i].getTeacher().getName()) == toLower(teacherName)) {
                teacherLessons.push_back(lessons[i].getSubject());
            }
        }

        if (!teacherLessons.empty()) {
            cout << "|   [Data] " << day << ":\n";
            for (size_t j = 0; j < teacherLessons.size(); ++j) {
                cout << "|      * " << teacherLessons[j] << "\n";
            }
            found = true;
        }
    }

    if (!found) {
        cout << "|   [X] Prepodavatel \"" << teacherName << "\" ne nayden.\n";
    }

    cout << "+---------------------------------+\n";
}

void Schedule::showMenu() const {
    cout << "\n=======================================\n";
    cout << "|               RASPISANIE           |\n";
    cout << "=======================================\n";
    cout << "|  1. Pokazat vse raspisanie           |\n";
    cout << "|  2. Dobavit uroki                    |\n";
    cout << "|  3. Udalit uroki                     |\n";
    cout << "|  4. Nayti po prepodavatelyu          |\n";
    cout << "|  5. Vykhod                           |\n";
    cout << "+=======================================+\n";
    cout << "Vash vybor: ";
}