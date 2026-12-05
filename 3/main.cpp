#include <iostream> 
#include <fstream> 
#include <string> 
#include <vector>

int main() {
    // the input will be stored as a 2d array
    std::vector<std::vector<char>> grid = {};
    int squares = 0; 

    // load the program
    std::ifstream data("data.txt"); 
    std::string input; 
    
    std::string line; 

    // determine the length of the input, the input is a square
    std::getline(data, line);
    int length = line.length();
    data.seekg(0); // move back to the front of the file

    // parse the file
    // for every line of the file
    while (std::getline(data, line)) { 
        std::vector<char> chars = {}; 
        // for every character of that line
        for (char character : line) chars.push_back(character);
        grid.push_back(chars); 
    }

    /* 
    iterate every row in the grid, to find any squares
    1. find any # in the given row
    2. find the next # in the given row
    3. calculate the distance between the 1st and 2nd #
    4. the next # will be said distance below the 1st and the 2nd #
    5. if it is found that means there exists a square
    - only check to the left and down of a given # to not repeat counting
    */
    
    // for every row of the grid
    int rowIndex = 0; // what row the loop is on 
    for (auto row : grid) { 
        // for every char in that row
        for (int i = 0; i < grid.size(); i++) { 
            char charAtCurrentIndex = row[i]; 

            // tree at index i
            if (charAtCurrentIndex == '#') { 
                int j = i+1; // the immediate cell after row, i

                // continue looping through all the characters until a tree is found
                std::vector<int> distances = {}; 

                while (j < grid.size()) { 
                    // get the char at position j
                    char charAtJ = row[j]; 
                    // a tree has been found at position j 
                    if (charAtJ == '#') {
                        distances.push_back(j - i); 
                    }
                    
                    j++;
                }

                // for all of the found distances
                for (int distance : distances) { 
                    int j = distance + i; 

                    // check if distance exists 
                    // and the rows with the bottom two trees are in the bounds of the vector
                    // and column j is in the bounds of the grid
                    if (distance && rowIndex + distance < grid.size() && j < grid.size()) { 
                        char pointC = grid[rowIndex + distance][i]; 
                        char pointD = grid[rowIndex + distance][j]; 

                        if (pointC == '#' && pointD == '#') { 
                            squares++; 
                        }
                    }
                }
            } 
        }

        rowIndex++;
    }

    std::cout << squares << std::endl; 
}