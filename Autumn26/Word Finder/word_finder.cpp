#include <iostream>
#include <vector>
#include <string>

void set_initial_grid (const std::vector<std::string>& grid, std::vector<std::string>& new_grid){
    int row_num = grid.size();
    int column_num = grid[0].size();

    std::string row;

    for(int i = 0; i< column_num ;i++){
        row += "#";
    }

    for(int i = 0; i < row_num; i++){
        new_grid.push_back(row);
    }
}

std::string get_column(const int& index, const std::vector<std::string>& grid){
    std::string column = "";
    for (int i=0; i<grid.size(); i++){
        column += grid[i][index];
    }
    return column;
}

std::string get_row(const int& index, const std::vector<std::string>& grid){
    return grid[index];
}


int position(const std::string& word, const std::string& grid_string){
    if (word.size() > grid_string.size()) {
        return -1;
    }

    for(int i=0; i <= grid_string.size()-word.size(); i++){
        std::string this_string = "";
        for(int j=i; j< (word.size()+i); j++){
            this_string += grid_string[j];
        }
        if (word == this_string){
            return i;
        }
    }
    return -1;
}

void write_word_row(const std::string& word, std::vector<std::string>& new_grid, int row_index, int column_index){
    for(int i = 0; i < word.size() ; i++){
        if (new_grid[row_index][column_index + i] == '#'){
            new_grid[row_index][column_index + i] = word[i];
        }
    }
}

void write_word_column(const std::string& word, std::vector<std::string>& new_grid, int row_index, int column_index){
    for(int i = 0; i < word.size() ; i++){
        if (new_grid[row_index + i][column_index] == '#'){
            new_grid[row_index + i][column_index] = word[i];
        }
    }
}


void find_words(
    const std::vector<std::string>& grid, 
    const std::vector<std::string>& words,
    std::vector<std::string>& solution,
    std::vector<std::string>& not_found
){

    std::vector<std::string> new_grid;
    set_initial_grid(grid, new_grid);

    for (int word_index=0; word_index < words.size() ; word_index++){

        std::string thisword = words[word_index];
        bool found_word = false;

        for (int row_index = 0; ( row_index < grid.size() && !found_word ) ; row_index++){
            std::string thisrow = get_row(row_index, grid);
            int column_index = position(thisword, thisrow);
            if (column_index != -1){
                found_word = true;
                write_word_row(thisword, new_grid, row_index, column_index);
            }
        }

        for (int column_index = 0; ( column_index < grid[0].size() && !found_word ) ; column_index++){
            std::string thiscolumn = get_column(column_index, grid);
            int row_index = position(thisword, thiscolumn);
            if (row_index != -1){
                found_word = true;
                write_word_column(thisword, new_grid, row_index, column_index);
            }
        }

        if(!found_word){
            not_found.push_back(thisword);
        }
    }

    solution = new_grid;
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

    find_words(grid, words, solution, not_found); 

    std::vector<std::string> expected_solution = {
        "#apple#",
        "##e####",
        "##a##b#",
        "##n##o#",
        "##u##t#",
        "##t####"
    };

    std::vector<std::string> expected_not_found = {"mango", "cinnamon"};

    if( (solution == expected_solution) && (not_found == expected_not_found) ){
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
    for(int i = 0; i < not_found.size(); i++){
        std::cout << not_found[i] << std::endl;
    }

}