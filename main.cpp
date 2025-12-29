#include <iostream>
#include <string>
#include <vector>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <algorithm>

class Person {
private:
    int ID;
    int age;
    std::string name;

public:
    explicit Person(int ID, int age, std::string name) : ID(ID), age(age), name(std::move(name)){}

    friend std::ostream& operator<<(std::ostream& os, const Person& person) {
        return os << person.ID << ";" << person.age << ";" << person.name;
    }

    std::string getname() const {
        return this->name;
    }

    int getage() const {
        return this->age;
    }

    int getid() const {
        return this->ID;
    }

    void setID(int id) {
        this->ID = id;
    }
};



class Database {

private:

    std::filesystem::path path;
    std::vector<Person> table_person;
    int idCounter = 0;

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

    void loadDatabase() {
        table_person.clear();

        std::ifstream infile(this->path);

        if (!infile.is_open()) {
            std::cerr << "Datei konnte nicht geöffnet werden!" << std::endl;
        }

        std::string line;

        while (std::getline(infile, line)) {
#
            if (line.empty()) continue;

            std::stringstream ss(line);
            std::string name;
            std::string ageStr;
            std::string idStr;

            if (std::getline(ss, idStr, ';') && std::getline(ss, ageStr, ';') && std::getline(ss, name)) {
                try {
                    int id = std::stoi(idStr);
                    int age = std::stoi(ageStr);
                    table_person.emplace_back(id, age, name);
                } catch (...) {
                    std::cerr << "Fehler beim Konvertieren von " << line << std::endl;
                }
            }
        }
        std::cout << table_person.size() << " Einträge aus Datenbank geladen!" << std::endl;

        infile.close();
    }

    void printDatabase() {
        std::cout << "TABLE - PERSON" << std::endl;
        for (const Person& person : table_person) {
            std::cout << "ID: " << person.getid() << ", Name: " << person.getname() << ", Age: " << person.getage() << std::endl;
        }
    }

    void addItem(const Person& person) {


        if (searchItem(person)) {
            std::cout << "Person mit der ID " << person.getid() << " existiert bereits!" << std::endl;
            return;
        }

        std::ofstream ofstream(path, std::ios::app);

        if (ofstream.is_open()) {
            table_person.push_back(person);
            ofstream << person << "\n";
            std::cout << "Person wurde hinzugefügt!" << std::endl;
        }
        else {
            std::cout << "Filestream konnte nicht geöffnet werden!" << std::endl;
        }

        ofstream.close();
    }

    void deleteItem(const Person& person) {
        int idToDelete = person.getid();
        auto it = std::remove_if(table_person.begin(), table_person.end(),
            [idToDelete](const Person& p){return p.getid() == idToDelete;});

        if (it != table_person.end()) {
            table_person.erase(it, table_person.end());
            saveToFile();
            idCounter--;
        }
        else {
            std::cout << "ID nicht gefunden!" << std::endl;
        }
    }

    void saveToFile() {
        std::ofstream ofstream(path, std::ios::trunc);

        if (ofstream.is_open()) {
            for (const auto& var : table_person) {
                ofstream << var << '\n';
            }
            std::cout << "Tabelle wurde überschrieben" << std::endl;
        }
        ofstream.close();
    }


    bool searchItem(const Person& person) {
        for (const auto& var : table_person) {
            if (var.getid() == person.getid()) {
                std::cout << "Person mit der ID " << person.getid() << " wurde gefunden" << std::endl;
                return true;
            }
        }
        return false;
    }



};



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


    return 0;
}