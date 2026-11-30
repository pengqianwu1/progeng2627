#include <iostream>
#include <fstream>

int main(){
    std::ifstream infile; 
    infile.open("input.txt");
    int sum = 0;

    if(infile.is_open()){ 
        int tmp;
        while(infile >> tmp){
            sum += tmp;
        }
        std::cout << "the sum is: " << sum << std::endl;
        infile.close(); 

    }
    else{
        std::cout << "error opening file" << std::endl;
    }
}