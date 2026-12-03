#include <iostream>
#include <fstream>
#include <string>

int main() { 
    // load the program
    std::ifstream data("data.txt"); 
    std::string input; 
    std::getline(data, input); 
    data.close(); 

    // array representing the colours of the way points
    char wayPoints[] = {'r', 'o', 'y', 'g', 'b', 'v'}; 

    int distanceTraveled = 0; 

    // like a clock, loop over every item of the array starting at the last index to get to 'r' using a modulo
    int index = 0; 
    for (char colour : input) {
        // skip the current roygbv if already at that way point - needs to go to the NEXT way point
        if (wayPoints[index] == colour) { 
            index = (index + 6) % 6; 
            distanceTraveled += 6; // increment by 6 because we skipped 6 indexes
        }
        
        // keep going to the next way point until the way point equals the current colour
        while (wayPoints[index] != colour) { 
            index = (index + 1) % 6; 
            distanceTraveled++; // increment distance because we traveled one
        }
    }

    std::cout << distanceTraveled << std::endl; 
}