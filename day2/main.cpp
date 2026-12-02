#include <print>
#include <fstream>
#include <vector>
#include <algorithm>
#include <map>


int calculateDistance(const std::vector<char> & program, const std::string &pattern) {
    int position = 0;
    for(auto step : program) {
        while(step != pattern[(position+1) % pattern.length()]) {
            position++;
        }
        position++;
    }
    return position;
}

int main()
{
    std::ifstream dataFile("data.txt");

    std::vector<char> program;
    char step;
    while(dataFile >> step) {
        program.push_back(step);
    }

    std::string pattern = "roygbv";
    std::println("part 1: {}", calculateDistance(program, pattern));

    std::map<char, int> steps;
    steps['r'] = 0;
    steps['o'] = 5;
    steps['y'] = 4;
    steps['g'] = 3;
    steps['b'] = 2;
    steps['v'] = 1;
    std::sort(program.begin(), program.end(), [&steps](char a, char b){
        return steps[a] < steps[b];
    });

    std::println("part 2: {}", calculateDistance(program, pattern));
}