#include <array>
#include <string>
#include <cassert>
#include <iostream>
class Board { std::array<std::array<char,15>,15> cells{}; public:
int place(int r,int c,const std::string& w){if(r<0||r>=15||c<0||c>=15||w.empty()||w.size()>size_t(15-c))return -1;for(size_t i=0;i<w.size();++i)if(cells[r][c+i]&&cells[r][c+i]!=w[i])return -1;int score=0;for(size_t i=0;i<w.size();++i)if(!cells[r][c+i]){cells[r][c+i]=w[i];++score;}return score;}};
int main(){Board b;assert(b.place(0,0,"HELLO")==5);assert(b.place(0,0,"HELP")==-1);assert(b.place(0,14,"AB")==-1);assert(b.place(0,0,"HELLO")==0);std::cout<<"Board tests passed\n";}
