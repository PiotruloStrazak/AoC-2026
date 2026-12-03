#include <print>
#include <fstream>
#include <vector>


int main()
{
    std::ifstream dataFile("data.txt");

    std::vector<std::string> map;
    std::string line;
    while(dataFile >> line) {
        map.push_back(line);
    }

    int squares = 0;
    for(int y = 0; y < map.size(); y++) {
        for(int x = 0; x < map[y].length(); x++) {
            if(map[y][x] == '.') {
                continue;
            }
            for(int i = 1; i + y < map.size() && i + x < map[y].length(); i++) {
                if(map[y+i][x] == '#' && map[y][x+i] == '#' && map[y+i][x+i] == '#') {
                    squares++;
                }
            }
        }
    }
    std::println("star 1: {}", squares);

    squares = 0;
    for(int squareSize = 1; squareSize < map.size(); squareSize++) {
        for(int y = 0; y < map.size()-squareSize; y++) {
            for(int x = 0; x < map[y].length()-squareSize; x++) {
                for(int offset = 0; offset < squareSize; offset++) {
                    if(map[y][x+offset] == '#' && 
                       map[y+squareSize][x+squareSize-offset] == '#' && 
                       map[y+offset][x+squareSize] == '#' &&
                       map[y+squareSize-offset][x] == '#') {
                        squares++;
                    }
                }
            }
        }
    }
    std::println("star 2: {}", squares);
}