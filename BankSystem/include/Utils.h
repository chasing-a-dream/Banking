#pragma once
#include <string>

namespace Utils {
    std::string nowDateTimeString();
    bool readInt(const std::string& prompt, int& out);
    bool readDouble(const std::string& prompt, double& out);
    std::string readLine(const std::string& prompt);
}