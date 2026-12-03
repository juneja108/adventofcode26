#include <iostream>
#include <fstream>
#include <string>
#include <map> 
#include <string> 

int main() { 
    // load the program
    std::ifstream data("data.txt"); 
    std::string input; 
    std::getline(data, input); 
    data.close(); 

    // array representing the colours of the way points
    char wayPoints[] = {'v', 'b', 'g', 'y', 'o', 'r'};

    // move all the rs to the front, and then move vs, then bs
    // i.e. move colour 1 to the front, then move colour n, colour n-1, ... colour 2 while keeping them together

    std::map<char, int> frequency = {}; // how many rs, how many os, ect
    for (char colour : input) frequency[colour]++; 

    std::string resultString = ""; 

    // for every way point char
    for (char wayPoint : wayPoints) { 
        // special exeption for red way points: move them to the front
        if (wayPoint == 'r' && frequency.contains('r')) {   
            for (int i = 0; i < frequency.at('r'); i++) {
                resultString = "r" + resultString; 
            }
        } else { 
            // move onto next way point char if it isnt contained in the frequency
            if (!frequency.contains(wayPoint)) continue; 

            // append colour instructions to the string
            for (int i = 0; i < frequency.at(wayPoint); i++) { 
                resultString += std::string(1, wayPoint); 
            }
        }
    }

    // output the rearranged string
    std::cout << resultString << std::endl; 
    // input the outputted string into the first part program to get the answer
}