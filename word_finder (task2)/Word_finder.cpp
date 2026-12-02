#include <iostream>
#include <string>
#include <vector>

bool horizontal_match(const std::vector<std::string>& grid, const std::string& word, int row, int col){
    if(col+word.size()>grid[0].size())
    return false;
    int k=0;
    while(k<word.size()){
        if(grid[row][col+k]!=word[k])
        return false;
        k++;
        }
        return true;
        
}
bool vertical_match(const std::vector<std::string>& grid, const std::string& word, int row, int col){
    if(row+word.size()>grid.size())
    return false;
    int k=0;
    while(k<word.size()){
        if(grid[row+k][col]!=word[k])
        return false;
        k++;
        }
        return true;
        
}
void write_horizontal(std::vector<std::string>& solution,const std::string& word, int row, int col){
    for(int i=0; i<word.size(); i++)
    solution[row][col+i]=word[i];
}
void write_vertical(std::vector<std::string>& solution,const std::string& word, int row, int col){
    for(int i=0; i<word.size(); i++)
    solution[row+i][col]=word[i];
}
bool place_word(const std::vector<std::string>& grid, const std::string& word, std::vector<std::string>& solution){
    bool found=false;
    int row=0;
    while(row<grid.size() && !found){
        int col=0;
        while(col<grid[row].size() && !found){
            if(horizontal_match(grid, word, row, col)){
                write_horizontal(solution, word, row, col);
                found=true;}
            if(vertical_match(grid, word, row, col)){
                 write_vertical(solution, word, row, col);
                 found=true;}
            col++;
        }
        row++;
    }
    return found;

}

void find_words( const std::vector<std::string>& grid, 
    const std::vector<std::string>& words,
    std::vector<std::string>& solution,
    std::vector<std::string>& not_found ){
    for(int i=0; i<grid.size(); i++){
        std::string x="";
        for(int j=0; j<grid[0].size(); j++){
        x+='#';
        }
        solution.push_back(x);
    }
    for (int i = 0; i < words.size(); i++) {
        bool found = place_word(grid, words[i], solution);
        if (!found) {
            not_found.push_back(words[i]);
        }
    }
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