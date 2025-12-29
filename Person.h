//
// Created by martinegetemeyer on 29.12.25.
//

#ifndef MINI_DATENBANK_PERSON_H
#define MINI_DATENBANK_PERSON_H

#include <string>
#include <iostream>


class Person {
private:
    int ID;
    int age;
    std::string name;

public:
    explicit Person(int ID, int age, std::string name) : ID(ID), age(age), name(std::move(name)){}

    friend std::ostream& operator<<(std::ostream& os, const Person& person);

    std::string getname() const;

    int getage() const;

    int getid() const;

    void setID(int id);
};


#endif //MINI_DATENBANK_PERSON_H