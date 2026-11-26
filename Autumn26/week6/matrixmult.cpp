#include <iostream>
#include <vector>
#include <string>
#include <fstream>

//manipulation of strings
#include <sstream>

//set precision when printing
#include <iomanip>

//returns double vector and passes in string by copy
std::vector<double> line_to_vector(std::string s) { 

    //initialise variables
    std::stringstream ss; //manipulation of string
    std::string tmp;
    std::vector<double> out; //vector initialised

    //stringstream is a stream object like std::cout, ifstream, ofstream

    ss << s; //ss stores string s
    while(ss >> tmp){ //tmp stores each value of ss
        //std::stod converts from string to double
        out.push_back(std::stod(tmp)); //vector is incremented with each new value
    }

    return out; //return vector
}


//output is a matrix, a vector within a vector
std::vector<std::vector<double>> read_matrix_from_file(std::string input_file){

    std::ifstream infile; //input file is infile
    infile.open(input_file);//passed by copy

    if(!infile.is_open()){
        std::cout << "ERROR opening file" << input_file << std::endl;
        std::exit(EXIT_FAILURE);
    }

    //intitialise string and matrix output
    std::string line;
    std::vector<std::vector<double>> out;

    //std::getline reads a whole line as a string, only seperator is newline not whitespace
    while(std::getline(infile, line)){
        out.push_back(line_to_vector(line)); //line is new vector row in output matrix
    }

    return out;
}

//multiplication of two matrices
std::vector<std::vector<double>> matrix_mult
(
    const std::vector<std::vector<double>>& m1,
    const std::vector<std::vector<double>>& m2
) //arguments passed into function by const ref
{
    std::vector<std::vector<double>> out; //declare
    

    for(int i = 0; i < m1.size(); i++){ //counter to go down rows in first matrix

        std::vector<double> row; //initialise each row of output matrix
        
        for (int l = 0; l < m2[0].size(); l++){ //counter to go across columns in second matrix

            int k = 0; //initialising moving down the row of second matrix
            int newVal = 0; //initialise new output val every column switch

            for(int j = 0; j < m1[0].size(); j++){ //counter to go across row in first matrix

                newVal = newVal + (m1[i][j] * m2[k][l]); //moving across row of first matrix and down row of second matrix

                k ++; //increment k to move down column
            }

            row.push_back(newVal); //store new rows in row vector
        }

        out.push_back(row); //insert row vector into output matrix
    }

    return out;
}

std::string matrix_to_string(std::vector<std::vector<double>> m){

    std::stringstream out;
    //to set precision when printing
    out << std::fixed << std::setprecision(2); //decimal places
    
    for(int i = 0; i < m.size(); i++){
        for(int j = 0; j < m[0].size(); j++){
            out << (m[i][j]) << "\t"; //tab
        }

        out << "\n"; //newline
    }

    //getting the std::string representation of this std::stringstream object
    return out.str(); //change to string
}

int main(int argc, char* argv[]){ //execute with files as arguements

    if(argc != 3){
        std::cout << "Two arguments needed" << std::endl;
        return EXIT_FAILURE;
    }

    std::vector<std::vector<double>> m1 = read_matrix_from_file(argv[1]);
    std::vector<std::vector<double>> m2 = read_matrix_from_file(argv[2]);

    std::vector<std::vector<double>> m3 = matrix_mult(m1,m2);

    std::cout << matrix_to_string(m1) << std::endl;
    std::cout << "+" << std::endl << std::endl;
    std::cout << matrix_to_string(m2) << std::endl;
    std::cout << "=" << std::endl << std::endl;
    std::cout << matrix_to_string(m3) << std::endl;
}