#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>

int main(int argc, char* argv[]) {
    std::string filename;
    filename = argv[1];

    std::ifstream infile;
    infile.open(filename);
    if (!infile.is_open()){
        std::cout << "error opening file" << std::endl;
        return EXIT_FAILURE;
    }
    std::string temp;
    while(infile >> temp){
        std::cout << temp << std::endl;
    }
    infile.close();
}