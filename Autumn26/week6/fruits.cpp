#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <cstdlib>

int searchVector(std::string s, const std::vector<std::string>& vin){
    for (int i = 0; i < vin.size(); i++){
        if (s == vin[i]){
            return i;
        }
    }

    return -1; //if not found return -1
}

void UnionVector(const std::vector<std::string>& vin1, const std::vector<std::string>& vin2, std::vector<std::string>& vout){

    //unite vectors
    for (int i = 0; i < vin1.size(); i++){
        vout.push_back(vin1[i]); //add to union
    }

    for (int i = 0; i < vin2.size(); i++){
        //if element in vector one is not present in vector 2
        if (searchVector(vin2[i], vin1) == -1){
            vout.push_back(vin2[i]); //add to union
        }
    }
}

void intersectionVector(const std::vector<std::string>& vin1, const std::vector<std::string>& vin2, std::vector<std::string>& vout){
    for (int i = 0; i < vin1.size(); i++){
        if (searchVector(vin1[i], vin2) > -1){ //if element in vector one is present in vector 2
            vout.push_back(vin1[i]); //add to intersection
        }
    }
    
}

int main(){
    //delcare input files
    std::ifstream infile1;
    std::ifstream infile2;

    //read text files into program
    infile1.open("warehouse1.txt"); 
    infile2.open("warehouse2.txt");

    //error if files aren't read
    if ((!infile1.is_open()) || (!infile2.is_open())){
        std::cout << "ERROR opening this file" << std::endl;
    }

    //initialise vectors to store elements from text file
    std::vector<std::string> v1;
    std::vector<std::string> v2;
    std::string temp;

    //read text files into vectors
    while (infile1 >> temp){
        v1.push_back(temp);
    }

    while (infile2 >> temp){
        v2.push_back(temp);
    }

    std::vector<std::string> vUnion;
    std::vector<std::string> vInter;

    //get outputs
    UnionVector(v1, v2, vUnion);
    intersectionVector(v1, v2, vInter);

    //store outputs in text files
    std::ofstream outfile1;
    std::ofstream outfile2;

    outfile1.open("union.txt");
    outfile2.open("intersection.txt");


    //check files are open
    if((!outfile1.is_open()) || (!outfile2.is_open())){
        std::cout << "ERROR opening file" << std::endl;
        return EXIT_FAILURE;
    }

    //read vectors to text files
    for (int i = 0; i < vUnion.size(); i++){
        outfile1 << vUnion[i] << std::endl;
    }

    for (int i = 0; i < vInter.size(); i++){
        outfile2 << vInter[i] << std::endl;
    }

    //close files
    outfile1.close();
    outfile2.close();
    
}