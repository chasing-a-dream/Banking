#pragma once
#include <string>

struct Date {
    int day{1};
    int month{1};
    int year{1970};

    std::string toString() const {
        return (day < 10 ? "0" : "") + std::to_string(day) + "." +
               (month < 10 ? "0" : "") + std::to_string(month) + "." +
               std::to_string(year);
    }
};