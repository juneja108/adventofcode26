#include <iostream>
#include <fstream>
#include <map>
#include <vector> 
#include <algorithm>

typedef std::pair<int, int> frequency; 

// compare which frequency is greaater
int greater(frequency a, frequency b) { 
    return a.second > b.second;
}

int main() {
    // load the data and record how frequently an ID turns up 
    std::map<int, int> frequencies = {};
    
    std::ifstream data("data.txt"); 

    std::string line; 
    while (std::getline(data, line)) { 
        int id = std::stoi(line);
        frequencies[id]++;
    }

    data.close(); 

    // create a list of the frequency values
    std::vector<frequency> sortedFrequencies(frequencies.begin(), frequencies.end()); 
    std::sort(
        sortedFrequencies.begin(),
        sortedFrequencies.end(),
        greater
    ); 
    
    int result = 1; 
    
    // most common frequency
    for (int i = 0; i < 3; i++) {
        result *= sortedFrequencies.at(i).first;
    }

    std::cout << result << std::endl;

    // least common frequency
    result = 1;

    for (int i = 0; i < 3; i++) {
        result *= sortedFrequencies.at(sortedFrequencies.size() - 1 - i).first;
    }

    std::cout << result << std::endl;
}