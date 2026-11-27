#include <iostream>
#include <string>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <vector>


//takes row and col and length to find one dimensional index
int twod_to_oned(int row, int col, int rowlen){
    return row*rowlen + col; //index in one dimensional vector
}

int mfind(int n, const std::vector<int>& v){ //input is an integer and vector of intengers
    int out = -1; //initialise output

    for(int i = 0; i < v.size(); i ++){
        if (v[i] == n){
            out = i; //if number is found out index is assigned to putpu
        }
    }

    return out;
}

bool check_sequence(const std::vector<int>& v){

    bool out = true; //intialise output as true unless proven otherwise
    for (int i = 0; i < v.size(); i ++){

        if (mfind(i+1, v) == -1){ //if current index + 1 is not in sudoku
            out = false;
        }
    }

    return out;
}

void get_row(int r, const std::vector<int>& in, std::vector<int>& out){
    int index = 0;
    index = twod_to_oned(r, 0, std::sqrt(in.size())); //index is first value in row

    for (int i = 0; i < std::sqrt(in.size()); i++){
        out.push_back(in[index]); // increment out vector
        index ++;
    }
    
}

void get_col(int c, const std::vector<int>& in, std::vector<int>& out){
    int index = 0;
    index = twod_to_oned(0, c, std::sqrt(in.size())); //index is column in first row

    for(int i = 0; i < std::sqrt(in.size()); i ++){
        out.push_back(in[index]); //increment out vector
        index = index + std::sqrt(in.size()); //go to next column
    }

}

void get_subsq(int subs, const std::vector<int>& in, std::vector<int>& out){
    int row, column = 0;
    int cellSize = std::sqrt(std::sqrt(in.size()));

    row = subs / cellSize; //subsquare row will be the quotient when divided by the square root of vector length
    row = row * cellSize; //first horizontal index of subsquare will be subsquare row * cell size

    column = (subs % cellSize) * cellSize; //first vertical index of subsquare will be the remainder of subsquare number divided / cell size

    for(int i = row; i < row + cellSize; i++){ //counter to go down colums
        
        for(int j = column; j < column + cellSize; j ++){ //counter to go across row

            out.push_back(in[twod_to_oned(i,j, std::sqrt(in.size()))]); //increment out with bidemensional indexing
        }
    }
}

bool valid_sudoku(const std::vector<int>& g){ 
    int side = std::sqrt(g.size()); //initialise side as sqrt of vector length
    std::vector<int> seq;

    //checking if every number is in sudoku row
    for(int i = 0; i < side; i++){
        seq.clear();
        get_row(i, g, seq);

        if(!check_sequence(seq)){
            return false;
        }
    }

    //checking each column
    for(int i = 0; i < side; i++){
        seq.clear();
        get_col(i, g, seq);
        if(!check_sequence(seq)){
            return false;
        }
    }

    //checking each subsquare
    for(int i = 0; i < side; i++){
        seq.clear();
        get_subsq(i, g, seq);

        if(!check_sequence(seq)){
            return false;
        }
    }

    return true; //sudoku is valid
}

int main(int argc, char * argv[]){

    if(argc !=2){
        std::cout << "One argument needed" << std::endl;
        return EXIT_FAILURE;
    }

    std::vector<int> s;

    //reading sudoku from text file

    std::ifstream infile;
    infile.open(argv[1]);

    if(!infile.is_open()){
        std::cout << "Error, can't open input file" << std::endl;
        return EXIT_FAILURE;
    }

    int temp;

    while (infile >> temp){
        s.push_back(temp);
    } //content of sudoku in vector s

    int side = std::sqrt(s.size()); //assuming valid square grid

    for(int i = 0; i < side; i++){
        for(int j = 0; j < side; j++){
            std::cout << s[twod_to_oned(i, j, side)] << " ";
        }
        std::cout << std::endl;
    }

    //checking validity
    bool valid = valid_sudoku(s);

    if(valid){
        std::cout << "Valid" << std::endl;
    }
    else{
        std::cout << "Not Valid" << std::endl;
    }
}
