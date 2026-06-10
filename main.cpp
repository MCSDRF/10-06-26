#include <iostream>
#include <limits>
#include "Schedule.h"

using namespace std;

int main() {
    system("chcp 1251 > nul");

    Schedule schedule;
    int choice;

    cout << "\nDobro pozhalovat v sistemu upravleniya raspisaniem!\n";

    do {
        schedule.showMenu();
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\n[X] Oshibka! Vvedite chislo ot 1 do 5.\n";
            continue;
        }

        switch (choice) {
        case 1:
            schedule.showAllLessons();
            break;
        case 2:
            schedule.addLesson();
            break;
        case 3:
            schedule.removeLesson();
            break;
        case 4:
            schedule.findLessonsByTeacher();
            break;
        case 5:
            cout << "\nSpasibo za ispolzovanie programmy!\n";
            cout << "Horoshego dnya i uspeshnykh zanyatiy!\n\n";
            break;
        default:
            cout << "\n[X] Neverny punkt menyu! Vyberite ot 1 do 5.\n";
        }
    } while (choice != 5);

    return 0;
}