#include <print>
#include <fstream>
#include <set>
#include <vector>


std::vector<std::string>* generateCombinations(const std::set<char> &set, int size, std::string current, std::vector<std::string>* result = nullptr) {
    if(!result) {
        result = new std::vector<std::string>();
    }

    if(current.size() == size) {
        result->push_back(current);
        return result;
    }

    for(auto ch : set) {
        generateCombinations(set, size, current + ch, result);
    }
    return result;
}

bool madeOfPattern(const std::string &line, const std::string &pattern) {
    for(int i = 0; i < line.length(); i++) {
        if(line[i] == '?') {
            continue;
        }
        if(line[i] != pattern[i%pattern.length()]) {
            return false;
        }
    }
    return true;
}

bool fits(std::string &code, char c, int patternSize, int position) {
    for(int i = position; i < code.length(); i += patternSize) {
        if(code[i] != '?' && code[i] != c) {
            return false;
        }
    }
    return true;
}

int main()
{
    std::ifstream dataFile("data.txt");

    std::string line;
    std::string bigBarcode;
    int sum = 0;
    while(dataFile >> line) {
        bigBarcode += line;
        std::set<char> symbols;
        for(auto letter : line) {
            if(letter == '?') {
                continue;
            }
            symbols.insert(letter);
        }
        if (symbols.empty() || symbols.size() == 1) {
            sum++;
            continue;
        }
        bool found = false;
        for(int size = symbols.size(); size <= line.length(); size++) {
            auto result = generateCombinations(symbols, size, "");
            for(auto res : *result) {
                if(madeOfPattern(line, res)) {
                    sum += res.length();
                    found = true;
                    break;
                }
            }
            delete result;
            if(found) {
                break;
            }
        }
    }
    std::println("first star: {}", sum);

    std::string answer = "";
    std::string codes = "roygbv";

    for(int patternSize = 1; patternSize < bigBarcode.length(); patternSize++) {
        int score = 0;
        for(int pos = 0; pos < patternSize; pos++) {
            for(auto code : codes) {
                if(fits(bigBarcode, code, patternSize, pos)) {
                    score++;
                    break;
                }
            }
        }
        if(score == patternSize) {
            std::println("second star: {}", patternSize);
            break;
        }
    }
}