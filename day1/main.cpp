#include <print>
#include <fstream>
#include <map>
#include <utility>
#include <vector>

int main()
{
    std::ifstream dataFile("data.txt");

    std::map<int, int> ids;
    int id;
    while(dataFile >> id) {
        ids[id]++;
    }
    std::vector<std::pair<int, int>> sortableIds;
    for(auto [key, value] : ids) {
        sortableIds.push_back({key, value});
    }
    std::sort(sortableIds.begin(), sortableIds.end(), [](auto a, auto b) {
        return a.second < b.second;
    });

    std::println("first star: {}", sortableIds[sortableIds.size()-1].first * 
                                   sortableIds[sortableIds.size()-2].first * 
                                   sortableIds[sortableIds.size()-3].first);
    std::println("second star: {}", sortableIds[0].first * 
                                    sortableIds[1].first * 
                                    sortableIds[2].first);
}