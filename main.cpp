#include <iostream>
#include <string>
#include <vector>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <algorithm>

#include "Person.h"
#include "Database.h"



int main() {
    Person person{123, 19, "Ines"};
    Person person2{456, 25, "Martin"};

    Database db{"test_db.csv"};
    db.addItem(person);
    db.addItem(person2);

    std::cout << std::endl;

    db.printDatabase();

    db.deleteItem(person);

    db.printDatabase();

    db.addItem(person);
    db.addItem(person2);

    db.deleteDatabse();

    db.printDatabase();


    return 0;
}