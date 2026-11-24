#pragma once

#include <string>
#include <utility>

using std::string;

class Person {
private:
    string firstName;
    string middleName;
    string lastName;
    int birthYear = 0;

public:
    Person() = default;

    Person(string firstName, string middleName, string lastName, int birthYear);

    string GetFirstName() const {return firstName;}
    string GetMiddleName() const {return middleName;}
    string GetLastName() const {return lastName;}
    string GetFullName() const {return lastName + " " + firstName + " " + middleName;}
    string GetFIO() const;
    int GetBirthYear() const {return birthYear;}
    int GetAge(int year) const {return year - birthYear;}
};

inline Person::Person(string firstName, string middleName, string lastName, int birthYear) :
    firstName(std::move(firstName)), middleName(std::move(middleName)), 
    lastName(std::move(lastName)), birthYear(birthYear) {}

inline string Person::GetFIO() const {
    string fio = lastName;
    if(!firstName.empty()) fio += " " + firstName.substr(0, 1) + ".";
    if(!middleName.empty()) fio += middleName.substr(0, 1) + ".";
    return fio;
}