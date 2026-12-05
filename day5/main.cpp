#include <print>
#include <fstream>
#include <vector>
#include <unordered_set>
#include <sstream>
#include <numeric>

int processOperation(int currentResult, const std::string &button) {
    if(std::isdigit(button[0])) {
        if(button.length() == 1) {
            return std::stoi(std::to_string(currentResult) + button);
        }
        auto currResStr = std::to_string(currentResult);
        for(auto& letter : currResStr) {
            if (letter == button[0]) {
                letter = button.back();
            }
        }
        return std::stoi(currResStr);
    }
    if(button == "bksp") {
        auto currResStr = std::to_string(currentResult);
        currResStr.erase(currResStr.end()-1);
        if(currResStr.empty())
            currResStr = "0";
        return std::stoi(currResStr);
    }
    if(button == "oct") {
        std::stringstream octalRep;
        octalRep << std::oct << currentResult;
        return std::stoi(octalRep.str());
    }
    if(button[0] == '/') {
        return currentResult / std::stoi(button.substr(1, button.length()-1));
    }
    if(button[0] == '*') {
        return currentResult * std::stoi(button.substr(1, button.length()-1));
    }
    return -1;
}

std::unordered_set<int>* generateCombinations(const std::vector<std::string> &ops,
                                            std::unordered_set<int>* results = nullptr) {
    if(!results) {
        results = new std::unordered_set<int>();
    }

    if(results->empty()) {
        for(auto ch : ops) {
            auto newCurrent = processOperation(0, ch);
            if(newCurrent > 9999) {
                continue;
            }
            results->insert(newCurrent);
        }
    }

    for(auto result : *results) {
        for(auto ch : ops) {
            auto newCurrent = processOperation(result, ch);
            if(newCurrent > 9999) {
                continue;
            }
            results->insert(newCurrent);
        }
    }
    return results;
}

int main()
{
    std::ifstream dataFile("data.txt");

    std::vector<std::string> buttons;
    std::string button;
    while(dataFile >> button) {
        button.erase(button.begin());
        button.erase(button.end()-1);
        buttons.push_back(button);
    }

    std::unordered_set<int> uniqueResults;
    uniqueResults.insert(0);

    buttons.push_back("*1");
    for(int i = 0; i < buttons.size(); i++) {
        for(int j = 0; j < buttons.size(); j++) {
            for(int k = 0; k < buttons.size(); k++) {
                int res = 0;
                res = processOperation(res, buttons[i]);
                res = processOperation(res, buttons[j]);
                res = processOperation(res, buttons[k]);
                uniqueResults.insert(res);
            }
        }
    }
    buttons.pop_back();
    long result = std::accumulate(uniqueResults.begin(), uniqueResults.end(), 0);
    std::println("first star: {}", result);

    uniqueResults.clear();
    int size = 1;
    while(true) {
        int uResOldSize = uniqueResults.size();
        generateCombinations(buttons, &uniqueResults);
        if(uResOldSize == uniqueResults.size()) {
            break;
        }
        size++;
    }

    result = std::accumulate(uniqueResults.begin(), uniqueResults.end(), 0);
    std::println("second star: {}", result);
}