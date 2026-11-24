#pragma once

#include <string>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include "Person.hpp"
#include "ArraySequence.hpp"

class CsvLoader {
private:
    static ArraySequence<std::string> ParseLine(const std::string& line);

public:
    static ArraySequence<Person> Load(const std::string& path);
    static void Save(const std::string& path, const ArraySequence<Person>& data);
};


inline ArraySequence<std::string> CsvLoader::ParseLine(const std::string& line) {
    ArraySequence<std::string> result;
    std::stringstream ss(line);
    std::string item;
    while (std::getline(ss, item, ',')) {
        result.Append(item);
    }
    if (!line.empty() && line.back() == ',') {
        result.Append("");
    }
    return result;
}

inline ArraySequence<Person> CsvLoader::Load(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        throw std::runtime_error("CsvLoader: cannot open file: " + path);
    }
    ArraySequence<Person> data;
    std::string line;
    if (!std::getline(file, line)) {
        return data;
    }

    int lineNum = 1;
    while (std::getline(file, line)) {
        lineNum++;
        if (line.empty()) continue;
        ArraySequence<std::string> fields = ParseLine(line);
        if (fields.GetCount() != 4) {
            throw std::runtime_error(
                "CsvLoader: expected 4 fields at line " +
                std::to_string(lineNum) + " in " + path);
        }
        try {
            int year = std::stoi(fields.Get(3));
            Person p(fields.Get(0), fields.Get(1), fields.Get(2), year);
            data.Append(p);
        } catch (const std::exception&) {
            throw std::runtime_error(
                "CsvLoader: invalid birthYear at line " +
                std::to_string(lineNum) + " in " + path);
        }
    }
    return data;
}

inline void CsvLoader::Save(const std::string& path,
                            const ArraySequence<Person>& data) {
    std::ofstream file(path);
    if (!file.is_open()) {
        throw std::runtime_error(
            "CsvLoader: cannot open file for writing: " + path);
    }
    file << "firstName,middleName,lastName,birthYear\n";
    for (int i = 0; i < data.GetCount(); i++) {
        const Person& p = data.Get(i);
        file << p.GetFirstName() << ","
             << p.GetMiddleName() << ","
             << p.GetLastName() << ","
             << p.GetBirthYear() << "\n";
    }
}