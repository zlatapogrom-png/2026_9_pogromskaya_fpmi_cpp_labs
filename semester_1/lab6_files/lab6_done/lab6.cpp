#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <cctype>

std::time_t Now() {
    auto now = std::chrono::system_clock::now();
    return std::chrono::system_clock::to_time_t(now);
}

auto FormatTime(std::time_t time, bool is_utc_format) {
    return is_utc_format
        ? std::put_time(std::gmtime(&time), "%d.%m.%Y %H:%M:%S")
        : std::put_time(std::localtime(&time), "%d.%m.%Y %H:%M:%S");
}

bool isValid(const std::string& s) {
    if (s.length() != 19) {
        return false;
    }
    if (s[0] != '+' || s[1] != '3' || s[2] != '7' || s[3] != '5' || s[4] != ' ') {
        return false;
    }
    if (s[5] != '(' || s[8] != ')' || s[9] != ' ') {
        return false;
    }
    if (s[13] != '-' || s[16] != '-') {
        return false;
    }
    std::string code = s.substr(6, 2);
    if ((code != "25") && (code != "29") && (code != "33") && (code != "44")) {
        return false;
    }
    int digitIndices[] = { 10, 11, 12, 14, 15, 17, 18 };
    for (int idx : digitIndices) {
        if (!std::isdigit(s[idx])) {
            return false;
        }
    }

    return true;
}

int main() {
    std::ofstream logFile("log.txt");

    if (!logFile.is_open()) {
        std::cout << "error: could not open log.txt\n";
        return 1;
    }

    logFile << FormatTime(Now(), false) << " | program has started\n";

    logFile << FormatTime(Now(), false) << " | opening file \"input.txt\"\n";
    std::ifstream inputFile("input.txt");
    if (!inputFile.is_open()) {
        std::cout << "error: could not open input.txt\n";
        logFile << FormatTime(Now(), false) << " | error: could not open input.txt\n";
        logFile << FormatTime(Now(), false) << " | program has ended with code 1\n";
        logFile.close();
        return 1;
    }

    logFile << FormatTime(Now(), false) << " | file \"input.txt\" has been opened successfully\n";

    logFile << FormatTime(Now(), false) << " | opening file \"output.txt\"\n";
    std::ofstream outputFile("output.txt");
    if (!outputFile.is_open()) {
        std::cout << "error: could not open output.txt\n";
        logFile << FormatTime(Now(), false) << " | error: could not open output.txt\n";
        inputFile.close();
        logFile << FormatTime(Now(), false) << " | file \"input.txt\" has been closed\n";
        logFile << FormatTime(Now(), false) << " | program has ended with code 1\n";
        logFile.close();
        return 1;
    }

    logFile << FormatTime(Now(), false) << " | file \"output.txt\" has been opened successfully\n";
    logFile << FormatTime(Now(), false) << " | reading lines from \"input.txt\"\n";

    std::string line;
    while (std::getline(inputFile, line)) {
        logFile << FormatTime(Now(), false) << " | got line: \"" << line << "\"" << '\n';

        std::stringstream ss(line);
        std::string number;
        std::string validLineResult = "";
        int validCount = 0;

        while (std::getline(ss, number, ';')) {
            if (isValid(number)) {
                if (validCount > 0) {
                    validLineResult += "; ";
                }
                validLineResult += number;
                validCount++;
            }
        }

        if (validCount > 0) {
            logFile << FormatTime(Now(), false) << " | valid numbers found: " << validLineResult << '\n';
            logFile << FormatTime(Now(), false) << " | writing numbers to \"output.txt\"\n";
            outputFile << validLineResult << "\n";
        }
        else {
            logFile << FormatTime(Now(), false) << " | no valid numbers found\n";
            outputFile << "no valid numbers\n";
        }
    }

    inputFile.close();
    logFile << FormatTime(Now(), false) << " | file \"input.txt\" has been closed\n";

    outputFile.close();
    logFile << FormatTime(Now(), false) << " | file \"output.txt\" has been closed\n";

    std::cout << "processing complete. check output.txt\n";

    logFile << FormatTime(Now(), false) << " | program has ended with code 0\n";
    logFile.close();

    return 0;
}