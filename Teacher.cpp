#include "Teacher.h"

Teacher::Teacher() : name("Ne naznachen"), specialization("Ne ukazana") {}

Teacher::Teacher(string n, string spec) : name(n), specialization(spec) {}

string Teacher::getName() const {
    return name;
}

string Teacher::getSpecialization() const {
    return specialization;
}

void Teacher::setName(const string& n) {
    name = n;
}

void Teacher::setSpecialization(const string& spec) {
    specialization = spec;
}

bool Teacher::operator==(const Teacher& other) const {
    return name == other.name;
}