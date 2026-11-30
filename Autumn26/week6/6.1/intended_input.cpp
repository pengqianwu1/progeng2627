#include <iostream>
#include <fstream>
#include <cstdlib>
#include <string>

int main(){
    std::ifstream infile; 
    std::string in;
    std::cin >> in;
    infile.open(in);

    if(!infile.is_open()){
        std::cout << "error opening file" << std::endl;
        return EXIT_FAILURE;
    }
       
    int tmp;

    while(infile >> tmp){
        std::cout << tmp << std::endl;
    }

    infile.close();
}