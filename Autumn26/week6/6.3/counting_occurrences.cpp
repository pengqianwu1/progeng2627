#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cstdlib>

int main(){
    std::vector<std::string> wordsv;
    std::vector<std::string> textv;

    std::ifstream text;
    std::ifstream words;
    std::ofstream outfile;

    text.open("text.txt");
    if (!text.is_open()){
        std::cout << "error opening file" << std::endl;
        return EXIT_FAILURE;
    }

    words.open("words.txt");
    if (!words.is_open()){
        std::cout << "error opening file" << std::endl;
        return EXIT_FAILURE;
    }
    
    std::string tmp;

    while(text >> tmp){
        textv.push_back(tmp);
    }

    while(words >> tmp){
        wordsv.push_back(tmp);
    }

    text.close();
    words.close();

    outfile.open("count.txt");
    if (!outfile.is_open()){
        std::cout << "error opening file" << std::endl;
        return EXIT_FAILURE;
    }

    int count=0;

    for(int i=0; i<wordsv.size(); i++){
        for(int j=0; j<textv.size(); j++){
            if (wordsv[i] == textv[j]) {
                count++;
            }
        }
        outfile << wordsv[i] << ": " << count << std::endl;
        count = 0;
    }

    outfile.close();
}