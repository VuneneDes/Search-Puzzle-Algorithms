
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <queue>
#include <set>
#include <algorithm>
#include <unordered_set>
#include <sstream>
using namespace std;


vector<vector<char>> goalvector={{'A','B','C','D'},{'E','F','G','H'},{'I','J','K','L'},{'M','N','O','#'}};



vector<int> findhash(const vector<vector<char>>& matrix ){

    int hashrow;int hashcol;

    for (int i=0;i<4;i++){
        for (int j=0;j<4;j++){
                if (matrix[i][j]=='#'){
                    return {i,j};
                }
                }

                }
                return {-1,-1};
    }

vector<string> getmoves(const vector<vector<char>>& currentstate){
    vector<int> currenthash=findhash(currentstate);
    int hashrow=currenthash[0];
    int hashcol=currenthash[1];

    vector<string> moveoptions;

    if (hashrow>0){
        moveoptions.push_back("UP");
    }
    if (hashrow<3){
        moveoptions.push_back("DOWN");
    }
    if (hashcol>0){
        moveoptions.push_back("LEFT");
    }
    if (hashcol<3){
        moveoptions.push_back("RIGHT");
    }
    return moveoptions;
}


vector<vector<vector<char>>> getneighbours(const vector<vector<char>> &state){

    vector<vector <vector<char>>> neighbours;
    vector<string> actions=getmoves(state);
    vector<int> pos=findhash(state);
    int row=pos[0];
    int col=pos[1];

        for(const string &action:actions){
            vector<vector<char>> newState=state;
            if (action=="UP"){swap(newState[row][col],newState[row-1][col]);}
            if (action=="DOWN"){swap(newState[row][col],newState[row+1][col]);}
            if (action=="LEFT"){swap(newState[row][col],newState[row][col-1]);}
            if (action=="RIGHT"){swap(newState[row][col],newState[row][col+1]);}
            neighbours.push_back(newState);
        }
    return neighbours; }


string vectToString(const vector<vector<char>> &matrix){
        //ostringstream output;
        string output="";
        output.reserve(16);
        for(const auto &row: matrix){
            for(const char &cell:row){
                output += cell;
            }
        }

        return output;
    }


void BreadthFirst(string hashstring){

    int hashstringlen=hashstring.length();
    vector<char> puzzlevect;

    if (hashstringlen!=16){
        std::cerr<< "Invalid input" <<endl;
        return;
    }

    for(int c=0;c<hashstringlen;c++){
        char curr_char=hashstring[c];
        puzzlevect.push_back(curr_char);

    }
    vector<vector<char>> matrix(4,vector<char>(4));
    int puzzlecount=0;

    for (int r=0;r<4;r++){
        for (int c=0;c<4;c++){
            matrix[r][c]=puzzlevect[puzzlecount];
            puzzlecount++;
        }}

    int heuristic=8;



    queue <pair<vector<vector<char>>,int>> puzzlequeue;
    unordered_set <string> visited;
    puzzlequeue.push({matrix,0});
    visited.insert(vectToString(matrix));


    while(!puzzlequeue.empty()){
            auto[state,moves]= puzzlequeue.front();
            puzzlequeue.pop();



            vector<vector<vector<char>>> currentneighbours=getneighbours(state);

            for(const auto &neighbor:currentneighbours){
                string currvisit=vectToString(neighbor);

                if (visited.find(currvisit)==visited.end()){

                    if (neighbor==goalvector){
                        cout<<moves +1;
                        return;
                    }
                    visited.insert(currvisit);
                    puzzlequeue.push({move(neighbor),moves+1});
                }
            }
    }
    cout<<"Not found"<<endl;
    }



int main() {

    string input_string;
   std:cin>> input_string;
   BreadthFirst(input_string);

  return 0;
}



