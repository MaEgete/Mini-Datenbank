//
// Created by martinegetemeyer on 29.12.25.
//

#ifndef MINI_DATENBANK_DATABASE_H
#define MINI_DATENBANK_DATABASE_H

#include "Person.h"

#include <vector>
#include <filesystem>
#include <iostream>


class Database {

private:

    std::filesystem::path path;
    std::vector<Person> table_person;

public:

    explicit Database(const std::filesystem::path& path) : path(std::filesystem::absolute(path)){
        if (std::filesystem::exists(path)) {
            std::cout << "Die Datei existiert!" << std::endl;
            loadDatabase();
        }
        else {
            std::cout << "Die Datei existiert noch nicht!" << std::endl;
        }
    }

    void loadDatabase();

    void printDatabase();

    void addItem(const Person& person);

    void deleteItem(const Person& person);

    void saveToFile();


    bool searchItem(const Person& person) const;

    void deleteDatabse();

};


#endif //MINI_DATENBANK_DATABASE_H