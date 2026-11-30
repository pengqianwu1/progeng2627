#include <iostream>
#include <fstream>
#include <cstdlib>
#include <vector>
#include <string>

int search_vector(std::string s, const std::vector<std::string>& vin){
    for(int i=0; i < vin.size(); i++){
        if (vin[i] == s){
            return i;
        }
    }
    return -1;
}

void intersection_vector(const std::vector<std::string>& vin1, const std::vector<std::string>& vin2, std::vector<std::string>& vout){
    for (int i=0; i<vin1.size(); i++){
        if (search_vector(vin1[i], vin2)!=-1){
            vout.push_back(vin1[i]);
        }
    }
}

void union_vector(const std::vector<std::string>& vin1, const std::vector<std::string>& vin2, std::vector<std::string>& vout){
    for (int i=0; i<vin1.size(); i++){
        if (search_vector(vin1[i], vout)==-1){
            vout.push_back(vin1[i]);
        }
    }
    for (int i=0; i<vin2.size(); i++){
        if (search_vector(vin2[i], vout)==-1){
            vout.push_back(vin2[i]);
        }
    }
}

int main(){
    std::string ifile1, ifile2;

    std::ifstream infile1;
    std::ifstream infile2;

    std::ofstream unionfile;
    std::ofstream intersection;

    std::cout << "enter the two input files" << std::endl;
    std::cin >> ifile1 >> ifile2;

    
    infile1.open(ifile1);
    infile2.open(ifile2);
    unionfile.open("union.txt");
    intersection.open("intersection.txt");
    if(!infile1.is_open()){ 
        std::cout << "error opening file" << std::endl;
        return EXIT_FAILURE;
    }
    if(!infile2.is_open()){ 
        std::cout << "error opening file" << std::endl;
        return EXIT_FAILURE;
    }
    if(!unionfile.is_open()){ 
        std::cout << "error opening file" << std::endl;
        return EXIT_FAILURE;
    }
    if(!intersection.is_open()){ 
        std::cout << "error opening file" << std::endl;
        return EXIT_FAILURE;
    }

    std::string tmp;

    std::vector<std::string> f1;
    std::vector<std::string> f2;
    std::vector<std::string> u;
    std::vector<std::string> i;

    while (infile1 >> tmp){
        f1.push_back(tmp);
    }
    while (infile2 >> tmp){
        f2.push_back(tmp);
    }

    union_vector(f1, f2, u);
    intersection_vector(f1, f2, i);

    for (int j=0; j<u.size() ;j++){
        unionfile << u[j] << std::endl;
    }
    for (int j=0; j<i.size() ;j++){
        intersection << i[j] << std::endl;
    }

    infile1.close();
    infile2.close();
    unionfile.close();
    intersection.close();
}