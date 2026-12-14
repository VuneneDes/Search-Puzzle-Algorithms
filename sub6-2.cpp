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
#include <unordered_set>
#include <unordered_map>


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
        string output="";
        output.reserve(16);
        for(const auto &row: matrix){
            for(const char &cell:row){
                output += cell;
            }
        }

        return output;
    }


    int heuristic(const vector<vector<char>>& currentvect){
        int distance=0;

        for(int i=0;i<4;i++){
        for(int j=0;j<4;j++){

                char tile=currentvect[i][j];
                if(tile != '#'){
                    int target_idx= tile - 'A';
                    int r_goal=target_idx /4;
                    int c_goal=target_idx %4;
                    distance+= abs(i - r_goal) + abs(j- c_goal);
                }

        }
    }
    return distance;
    }



 int CostFunction(const vector<vector<char>>& current_vector, int moves) {

     int result=heuristic(current_vector) + moves;
     return result;
 }


void AStar_dist(string hashstring){

    int hashstringlength=hashstring.length();
    vector<char> puzzlevect;

    for(int c=0;c<hashstringlength;c++){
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

    priority_queue <  pair<int,vector<vector<char>>>,vector< pair<int,vector<vector<char>>>>,greater<pair<int,vector<vector<char>>>>> puzzlequeue;
    unordered_set <string> visited;
    unordered_map <string,int> moves_map;

    visited.insert(vectToString(matrix));
    moves_map.insert(make_pair(vectToString(matrix),0));
    puzzlequeue.push({0,matrix});

    while(!puzzlequeue.empty()){
        auto[costfunc,state]=puzzlequeue.top();
        puzzlequeue.pop();

        if (state==goalvector){
                cout<<(costfunc);
                return;
            }

        vector<vector<vector<char>>> currentneighbours= getneighbours(state);

        for(const auto &neighbor: currentneighbours){
            string currvisit= vectToString(neighbor);

            if (visited.find(currvisit)==visited.end()){
                int current_moves=moves_map[vectToString(state)] + 1;
                visited.insert(currvisit);
                moves_map.insert(make_pair(currvisit,current_moves));
                puzzlequeue.push(make_pair(CostFunction(neighbor,current_moves),neighbor));
            }
        }
    }
    cout<<"Not found"<<endl;
}




int main() {

    string input_string;
   cin>> input_string;
   AStar_dist(input_string);

  return 0;
}
