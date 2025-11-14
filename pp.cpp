#include<bits/stdc++.h>
using namespace std;

int extractval(string s){
    int p1=s.find(',');
    int p2=s.find(')');
    return stoi(s.substr(p1+1,p2-p1-1));
}

int main(){
    ifstream f1("SYMTAB.txt");
    ifstream f2("LITTAB.txt");
    ifstream f3("IC.txt");
    ofstream o1("machine_2.txt");
    string name,line;
    int addr,idx;

    map<int,int>sym;
    map<int,int>litt;

    while(getline(f1,line)){
        stringstream ss(line);
        ss>>idx>>name>>addr;
        sym[idx]=addr;
    }

    while(getline(f2,line)){
        stringstream ss(line);
        ss>>idx>>name>>addr;
        litt[idx]=addr;
    }

    while(getline(f3,line)){

        if(line.find("(AD")!=string::npos) continue;

        if(line.find("(DL")!=string::npos){
            int pos1=line.find("(C,");
            int val=extractval(line.substr(pos1,line.find(')',pos1)-pos1+1));
            o1<<"00 0"<<val<<endl;
        }

        else if(line.find("(IC")!=string::npos){
            int op=0;
            int reg=0;
            int mem=0;

            int p1=line.find("(IC");
            op=extractval(line.substr(p1,line.find(')',p1)-p1+1));

            int p2=line.find("(R,");
            if(p2!=string::npos){
                reg=extractval(line.substr(p2,line.find(')',p2)-p2+1));
            }

            int spos,lpos,cpos;
            spos=line.find("(S,");
            if(spos!=string::npos){
                mem=sym[extractval(line.substr(spos,line.find(')',spos)-spos+1))];
            }

            lpos=line.find("(L,");
            if(lpos!=string::npos){
                mem=litt[extractval(line.substr(lpos,line.find(')',lpos)-lpos+1))];
            }
            cpos=line.find("(C,");
            if(cpos!=string::npos){
                mem=extractval(line.substr(cpos,line.find(')',cpos)-cpos+1));
            }

            o1<<op<<" "<<reg<<mem<<endl;
        }
    }
}