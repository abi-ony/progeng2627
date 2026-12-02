#include <iostream>
#include <vector>
#include <fstream>
#include <cstdlib>
#include <string>

void keepSearchingHoriz (bool &found, int &letterCount, std::string word, int i, int j, const std::vector<std::string> grid, int size) {
    while ((found == true) && (letterCount != word.size()) && (j+letterCount != size)){ //while finding letters and shorter than full word and grid size
                    if(grid[i][j + letterCount] != word[letterCount]){ //if next letters don't match

                        found = false; //break loop
                    }

                    else{
                        letterCount ++; //else increment letter counter
                    }
                }
}

void keepSearchingVert (bool &found, int &letterCount, std::string word, int i, int j, const std::vector<std::string> grid, int size){
    while((found == true) && (letterCount != word.size()) && (i+letterCount != grid.size())){ //while found and less than word length and number of rows
                    if(grid[i + letterCount][j] != word[letterCount]){ //if next letters don't match
                        found = false; //break loop
                    }

                    else{
                        letterCount ++; //else increment letter counter
                    }
                }
}

void solutionSetup (std::vector<std::string> &solution, std::vector<std::string> &notFound, const std::vector<std::string> &grid){

    solution.clear();
    notFound.clear(); //clear output vectors

    //initialise vector string output as all hashtags
    for(int i = 0; i < grid.size(); i++){
        solution.push_back("#"); //start with one hashtag every column

        for(int j = 1; j < grid[0].size(); j ++){ //initialise j as 1 to account for the hashtag already in row
            solution[i] += "#";
        }
    }
}

void testOutputs(const std::vector<std::string> &solution, const std::vector<std::string> &expected, 
                const std::vector<std::string> &notFound, const std::vector<std::string> &expectedNot){
    if( (solution == expected) && (notFound == expectedNot) ){
        std::cout << "test passed" << std::endl;
    }
    else{
        std::cout << "test failed" << std::endl;
    }

    std::cout << "solution:" << std::endl;
    for(int i = 0; i < solution.size(); i++){
        std::cout << solution[i] << std::endl;
    }

    std::cout << "not found:" << std::endl;
    for(int i = 0; i < notFound.size(); i++){
        std::cout << notFound[i] << std::endl;
    }
}

bool horizSearch (const std::vector<std::string>& grid, std::string word, std::vector<std::string>& solution){

    for (int i = 0; i < grid.size(); i ++){ //for every row in the grid
        for (int j = 0; j < grid[0].size(); j++){ //to count columns in grid

            if (grid[i][j] == word[0]){
                bool found = true; //initialise found for while loop
                int letterCount = 1; //to count letters found in grid

                keepSearchingHoriz(found, letterCount, word, i, j, grid, grid[0].size());

                if((found == true) && letterCount == word.size()){ //if found all the letters in the word
                    for (int k = 0; k < word.size(); k++){
                        solution[i][j+k] = word[k]; //change each letter of solution grid
                    }
                    return true; //return found word
                }
            }

        }
    }

    return false; //no word found
}

bool vertSearch (const std::vector<std::string>& grid, std::string word, std::vector<std::string>& solution){
    for (int j = 0; j < grid[0].size(); j++){ //looping columns in grid
        for(int i = 0; i < grid.size(); i ++){ //to go down rows in grid
            if (grid[i][j] == word[0]){ //if current index matches first letter
                bool found = true; //intialise found variable for while loop
                int letterCount = 1; //to count letters

                keepSearchingVert(found, letterCount, word, i, j, grid, grid[0].size());

                if((found == true) && letterCount == word.size()){ //if found all the letters in the word
                    for (int k = 0; k < word.size(); k++){
                        solution[i+k][j] = word[k]; //change each letter of solution grid
                    }
                    return true; //return found word
                }

            }
        }
    }

    return false; //no word found
}


void find_words(const std::vector<std::string>& grid, const std::vector<std::string>& words, std::vector<std::string>& solution, std::vector<std::string>& not_found){
    for (int i = 0; i < words.size(); i++){ //for every word we're trying to find
        if ((!horizSearch(grid, words[i], solution)) && (!vertSearch(grid, words[i], solution))) { //If it can't be found vertically or horizontally
            not_found.push_back(words[i]); //add to not found
        }
    } 
}



int main(){
    std::vector<std::string> grid = {
        "xappleg",
        "dzeazkg",
        "zwazzbx",
        "dxnqzoy",
        "qyueytp",
        "pythtyg"
    };


    std::vector<std::string> words = {"peanut", "bot", "mango", "apple", "cinnamon"};
    std::vector<std::string> solution;
    std::vector<std::string> not_found;
    
    solutionSetup(solution, not_found, grid);

    find_words(grid, words, solution, not_found); //clears solution and not found grids, fills solution with hashtags in correct dimensions

    std::vector<std::string> expected_solution = {
        "#apple#",
        "##e####",
        "##a##b#",
        "##n##o#",
        "##u##t#",
        "##t####"
    };

    std::vector<std::string> expected_not_found = { "mango", "cinnamon"};

    testOutputs(solution, expected_solution, not_found, expected_not_found); //compares and prints test outputs with predictions

    grid = {
        "zapplexyzwxbotyz"
    };

    words = {"bot", "apple"};
    solutionSetup(solution, not_found, grid);

    expected_not_found = {};

    find_words(grid, words, solution, not_found); 

    expected_solution = {
        "#apple#####bot##"
    };

    testOutputs(solution, expected_solution, not_found, expected_not_found);

    grid = {
        "wkdjlkajlad",
        "zvoijfbkidd",
        "ajodjaieiud",
        "ndjodogadde",
        "alkdjoalkef",
        "ovlknviliou",
        "oasjidlodiej"
    };

    words = {"abigail", "kid", "koi", "dude", "fill", "lady"};
    solutionSetup(solution, not_found, grid);

    expected_not_found = {"koi", "fill", "lady"};

    find_words(grid, words, solution, not_found); 

    expected_solution = {
        "######a####",
        "######bkid#",
        "######i##u#",
        "######g##d#",
        "######a##e#",
        "######i####",
        "######l####",

    };

    testOutputs(solution, expected_solution, not_found, expected_not_found);

}

