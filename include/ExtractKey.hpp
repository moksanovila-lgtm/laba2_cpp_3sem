#pragma once

#include <string>
#include <stdexcept>
#include "Person.hpp"

inline std::string ExtractKey(const Person& p, const std::string& attribute){
    if(attribute == "firstName") return p.GetFirstName();
    if(attribute == "middleName") return p.GetMiddleName();
    if(attribute == "lastName") return p.GetLastName();
    if(attribute == "fullName") return p.GetFullName();
    if(attribute == "fio") return p.GetFIO();
    if(attribute == "birthYear") return std::to_string(p.GetBirthYear());
    if(attribute == "(lastName,birthYear,firstName)") {return p.GetLastName() + "#" + std::to_string(p.GetBirthYear()) + "#" +
    p.GetFirstName();}
    throw std::invalid_argument("ExtractKey: unknown attribute: " + attribute);
}   

inline std::string ExtractKey(const Person& p, const std::string& attribute, int year) {
    if (attribute == "(fullName,age)") {
        return p.GetFullName() + "#" + std::to_string(p.GetAge(year));
    }
    return ExtractKey(p, attribute);
}