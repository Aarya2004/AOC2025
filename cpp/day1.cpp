#include <fstream>
#include <iostream>
#include <string>
#include <vector>

int part1(const std::vector<std::string>& instructions);
int part2(const std::vector<std::string>& instructions);

std::string EXAMPLE_INPUT = "../inputs/examples/day1.txt";
std::string REAL_INPUT = "../inputs/tests/day1.txt";

int main() {
    std::string file_path = REAL_INPUT;
    std::ifstream inputFile(file_path);

    if (!inputFile.is_open()) {
        std::cerr << "Error opening the file!" << std::endl;
        return 1;
    }

    std::string line;
    std::vector<std::string> instructions;
    while (std::getline(inputFile, line)) {
        // std::cout << line << std::endl;
        instructions.push_back(line);
    }
    inputFile.close();

    int ctr = part1(instructions);
    std::cout << ctr << std::endl;
    ctr = part2(instructions);
    std::cout << ctr << std::endl;
    return 0;
}

int part1(const std::vector<std::string>& instructions) {
    int dial = 50;
    int ctr = 0;
    for (const std::string instruction: instructions) {
        char ch = instruction.at(0);
        int change = std::stoi(instruction.substr(1));
        while (change >= 100) {
            change -= 100;
        }
        if (ch == 'L')
            change *= -1;

        dial += change;
        if (dial >= 100) {
            dial -= 100;
        } else if (dial < 0) {
            dial += 100;
        }
        if (dial == 0)
            ctr++;
    }
    return ctr;
}

int part2(const std::vector<std::string>& instructions) {
    int dial = 50;
    int ctr = 0;
    for (const std::string instruction: instructions) {
        char ch = instruction.at(0);
        int change = std::stoi(instruction.substr(1));
        while (change >= 100) {
            change -= 100;
            ctr++;
        }
        if (ch == 'L')
            change *= -1;

        bool accounted = false;
        int prev_dial = dial;
        dial += change;
        if (!(0 <= dial) || !(dial < 100)) {
            dial = dial < 0 ? (dial + 100) % 100 : (dial - 100) % 100;
            if (prev_dial != 0) {
                ctr++;
                accounted = true;
            }
        }
        if (dial == 0 && !accounted)
            ctr++;
    }
    return ctr;
}