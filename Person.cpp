//
// Created by martinegetemeyer on 29.12.25.
//

#include "Person.h"


std::ostream& operator<<(std::ostream& os, const Person& person) {
    return os << person.ID << ";" << person.age << ";" << person.name;
}

std::string Person::getname() const {
    return this->name;
}

int Person::getage() const {
    return this->age;
}

int Person::getid() const {
    return this->ID;
}

void Person::setID(int id) {
    this->ID = id;
}