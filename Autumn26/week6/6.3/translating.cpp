#include <iostream>
#include <vector>
#include <fstream>
#include <cstdlib>
#include <string>

int main(){
    std::ifstream ad;
    std::ifstream real;
    std::ofstream translate;
    
    std::vector<std::string> adv;
    std::vector<std::string> realv;

    ad.open("ad.txt");
    if (!ad.is_open()){
        std::cout << "error opening file" << std::endl;
        return EXIT_FAILURE;
    }

    real.open("real_meaning.txt");
    if (!real.is_open()){
        std::cout << "error opening file" << std::endl;
        return EXIT_FAILURE;
    }

    translate.open("translate.txt");
    if (!translate.is_open()){
        std::cout << "error opening file" << std::endl;
        return EXIT_FAILURE;
    }

    std::string temp;

    while (ad >> temp){
        adv.push_back(temp);
    }

    while (real >> temp){
        realv.push_back(temp);
    }

    bool found;
    int i=0, j=0;
    for (; i<adv.size(); i++){
        found = false;
        for (; j<realv.size() && found == false; j = j+2){
            if (adv[i] == realv[j]){
                found = true;
                temp = realv[j+1];
            }
        }
        if (found){
            translate << temp << " "; 
        }
        else{
            translate << adv[i] << " ";
        }
        j=0;
    }

    ad.close();
    real.close();
    translate.close();
}