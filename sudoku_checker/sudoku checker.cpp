#include <iostream>
#include <string>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <vector>

int twod_to_oned(int row, int col, int rowlen){
    return row*rowlen+col;
}

// function mfind
// takes in input:
// - a vector of integers v
// - an integer n
// returns:
// the index of the element n in v, if n is in v
// -1 if n is not in v
// for instance:
// v: 3 2 5; n: 2 | return: 1
// v: 3 1 2; n: -6 | return: -1
// v: 1 1 -12 1 5; n: 5 | return: 4

int mfind(int n, const std::vector<int>& v){
    for(int i=0; i<v.size(); i++){
    if(v[i]==n)
    return i;}
    return -1;
}


bool check_sequence(const std::vector<int>& v){
    for(int i=1; i<=v.size(); i++){
    if(mfind(i, v)==-1)
    return false;}
    return true;
}


void get_row(int r, const std::vector<int>& in, std::vector<int>& out){
    for(int i=0; i<std::sqrt(in.size()); i++)
    out.push_back(in[twod_to_oned(r, i, sqrt(in.size()))]);
    

}


void get_col(int c, const std::vector<int>& in, std::vector<int>& out){
    for(int i=0; i<std::sqrt(in.size()); i++)
    out.push_back(in[twod_to_oned(i, c, sqrt(in.size()))]);
}

// function get_subsq
// like the two functions above but for subsquares
// we consider subsquares to be indexed from left to right
// and then from top to bottom 
// for example:
// subs: 0; in: 1 2 3 4 4 1 2 76 4 4 4 1 9 4 1 -7 | out: 1 2 4 1
// subs: 1; in: 1 2 3 4 4 1 2 76 4 4 4 1 9 4 1 -7 | out: 3 4 2 76
// subs: 2; in: 1 2 3 4 4 1 2 76 4 4 4 1 9 4 1 -7 | out: 4 4 9 4
// subs: 3; in: 1 2 3 4 4 1 2 76 4 4 4 1 9 4 1 -7 | out: 4 1 1 -7
// note that this function must (meaningfully) use function twod_to_oned
void get_subsq(int subs, const std::vector<int>& in, std::vector<int>& out){
      int length=std::sqrt(std::sqrt(in.size()));
     int start_r=((subs)/length)*length;
     int start_c=((subs)%length)*length;
     for(int i=start_r; i<start_r+length; i++){
        for(int j=start_c; j<start_c+length; j++)
        out.push_back(in[twod_to_oned(i, j, sqrt(in.size()))]);
     }
     
}

// function valid_sudoku 
// takes in input:
// - a one dimensional vector representing a sudoku
// returns:
// - a boolean which is true if the sudoku is valid and false if it isn't valid

// write your code where indicated
// i.e. within the two remaining incomplete 'for' loops
// do not alter anything else

bool valid_sudoku(const std::vector<int>& g){
    int side = std::sqrt(g.size()); 
    std::vector<int> seq;

    for(int i = 0; i < side; i++){
        seq.clear();
        get_row(i, g, seq);

        if(!check_sequence(seq)){ 
            return false;
        }
    }

    
    for(int i = 0; i < side; i++){
       seq.clear();
       get_col(i, g, seq);
       if(!check_sequence(seq)){
        return false;
       }
    }

    // for each subsquare...
   for(int i = 0; i < side; i++){
        seq.clear();
       get_subsq(i, g, seq);
       if(!check_sequence(seq)){
        return false;
       }
    }


    return true;
}

int main(int argc, char* argv[]){

    if(argc != 2){
        std::cout << "one argument needed" << std::endl;
        return EXIT_FAILURE;
    }

    std::vector<int> s;

  

    std::ifstream infile;
    infile.open(argv[1]);

    if(!infile.is_open()){
        std::cout << "error, can't open input file" << std::endl;
        return EXIT_FAILURE;
    }

    int tmp;

    while(infile >> tmp){
        s.push_back(tmp);
    }


    int side = std::sqrt(s.size());
    

    for(int i = 0; i < side; i++){
        for(int j = 0; j < side; j++){
            std::cout << s[twod_to_oned(i, j, side)] << " ";
        }
        std::cout << std::endl;
    }


    bool valid = valid_sudoku(s);

    if(valid){
        std::cout << "valid" << std::endl;
    }
    else{
        std::cout << "not valid" << std::endl; 
    }

}