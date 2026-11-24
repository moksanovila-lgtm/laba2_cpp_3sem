#include <iostream>
#include <iomanip>
#include <chrono>
#include <random>
#include <fstream>
#include <windows.h>
#include "CsvLoader.hpp"
#include "PersonIndexer.hpp"
#include "ExtractKey.hpp"
#include "ArraySequence.hpp"

int main() {
    SetConsoleOutputCP(65001);   

    try {
        ArraySequence<std::string> paths;
        paths.Append("data/persons_1000.csv");
        paths.Append("data/persons_5000.csv");
        paths.Append("data/persons_10000.csv");

        ArraySequence<std::string> attrs;
        attrs.Append("fullName");
        attrs.Append("birthYear");

        std::cout << "\nРезультаты бенчмарка \n";
        std::cout << std::left
                  << std::setw(10) << "Strategy"
                  << std::setw(25) << "Attribute"
                  << std::setw(10) << "N"
                  << std::setw(15) << "Build (ms)"
                  << std::setw(15) << "Get (us)"
                  << "\n";
        std::cout << std::string(75, '-') << "\n";

        for (int p = 0; p < paths.GetCount(); p++) {
            auto data = CsvLoader::Load(paths.Get(p));
            int n = data.GetCount();
            if (n == 0) continue;

            PersonIndexer indexer;
            auto t0 = std::chrono::high_resolution_clock::now();
            indexer.Build(data, attrs, 2026);
            auto t1 = std::chrono::high_resolution_clock::now();
            double buildMs = std::chrono::duration<double, std::milli>(t1 - t0).count();
            for (int a = 0; a < attrs.GetCount(); ++a) {
                const std::string& attr = attrs.Get(a);
                auto* index = indexer.GetIndex(attr);
                if (!index) continue;
                ArraySequence<std::string> keys;
                for (int i = 0; i < data.GetCount(); i++) {
                    keys.Append(ExtractKey(data.Get(i), attr, 2026));
                }
                std::mt19937 rng(42);
                std::uniform_int_distribution<int> dist(0, keys.GetCount() - 1);
                const int queries = 1000;
                auto t2 = std::chrono::high_resolution_clock::now();
                for (int q = 0; q < queries; ++q) {
                    ArraySequence<int> result = index->Get(keys.Get(dist(rng)));
                    (void)result; 
                }
                auto t3 = std::chrono::high_resolution_clock::now();
                double avgUs = std::chrono::duration<double, std::micro>(t3 - t2).count() / queries;

                std::cout << std::left
                          << std::setw(10) << "bst"
                          << std::setw(25) << attr
                          << std::setw(10) << n
                          << std::setw(15) << std::fixed << std::setprecision(3) << buildMs
                          << std::setw(15) << std::fixed << std::setprecision(3) << avgUs
                          << "\n";
            }
        }
        std::cout << std::string(75, '-') << "\n";
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
    return 0;
}
