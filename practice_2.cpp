// // // #include<bits/stdc++.h>
// // // using namespace std;

// // // class Literal{
// // //     public:
// // //     string Lit;
// // //     int addr;

// // //     Literal(string lite,int add=-1){
// // //         Lit=lite;
// // //         addr=add;
// // //     }
// // // };


// // // class Pass1{
// // //     private:
// // //     map<string, int> OP_TAB, AD_TAB, DL_TAB, REG_TAB;
// // //     map<string, int> symtab;
// // //     vector<Literal> littab;
// // //     vector<string> intermediateCode;
// // //     int LC = 0;
// // //     public:

// // //     Pass1(){
// // //          OP_TAB = {
// // //             {"STOP", 0}, {"ADD", 1}, {"SUB", 2}, {"MULT", 3},
// // //             {"MOVER", 4}, {"MOVEM", 5}, {"COMP", 6}, {"BC", 7},
// // //             {"DIV", 8}, {"READ", 9}, {"PRINT", 10}
// // //         };

// // //         AD_TAB = {{"START", 1}, {"END", 2}, {"ORIGIN", 3}, {"EQU", 4}, {"LTORG", 5}};
// // //         DL_TAB = {{"DC", 1}, {"DS", 2}};
// // //         REG_TAB = {{"AREG", 1}, {"BREG", 2}, {"CREG", 3}, {"DREG", 4}};
// // //     }

// // //     void runpass(string filename){
// // //         string line;
// // //         ifstream fin(filename);
// // //         while(getline(fin,line)){
// // //             trim(line);
// // //             if(line.empty() || line[0]==';') continue;

// // //             processLine(line);

// // //            // cout<<line<<endl;

// // //         }
// // //         assignliterals();
// // //         writeFiles();
// // //     }

// // //     void trim(string &s){
// // //         while(!s.empty() && isspace(s.front())) s.erase(s.begin());
// // //         while(!s.empty() && isspace(s.back())) s.pop_back();
// // //     }

// // //     bool isMemo(string s){
// // //        if(OP_TAB.find(s)!=OP_TAB.end() || AD_TAB.count(s) || DL_TAB.count(s) || REG_TAB.count(s) ) return true;
// // //        return false;
// // //     }

// // //     void processLine(string  line){
// // //         stringstream ss(line);
// // //         vector<string>tokens;
// // //         string tok;
// // //         while(ss>>tok) tokens.push_back(tok);

// // //         string label="";
// // //         string opcode="";
// // //         string operand="";

// // //         int idx=0;
// // //         if(tokens.size()==0) return;

// // //         if(!isMemo(tokens[idx])){
// // //             label=tokens[idx];
// // //             symtab[tokens[idx]]=LC;
// // //             idx++;
// // //         }

// // //         if(idx>=tokens.size()) return;
// // //         opcode=tokens[idx];
// // //         idx++;

// // //         for(int i=idx;i<tokens.size();i++){
// // //             operand+=tokens[i];
// // //             if(i!=tokens.size()-1) operand+=" ";
// // //         }

// // //         if(AD_TAB.count(opcode)){
// // //             handleAD(opcode,operand);
// // //         }
// // //         else if(DL_TAB.count(opcode)){
// // //             handleDL(opcode,operand,label);
// // //         }
// // //         else if(OP_TAB.count(opcode)){
// // //             handleIS(opcode,operand);
// // //         }
// // //         return;
// // //     }



// // //     void handleAD(string opcode,string operand){
// // //         int code=AD_TAB[opcode];
// // //         if(opcode=="START"){
// // //             int startaddr=stoi(removeQuotes(operand));
// // //             intermediateCode.push_back("(AD,"+to_string(code)+")" "(C,"+to_string(startaddr)+")");
// // //             LC=startaddr;
// // //         }
// // //         else if(opcode=="END"|| opcode=="LTORG"){
// // //             intermediateCode.push_back("(AD,"+ to_string(code)+")");
// // //             assignliterals();
// // //         }
// // //         else if(opcode=="ORIGIN"){
// // //             LC=evaulateexp(operand);
// // //             intermediateCode.push_back("(AD,"+ to_string(code)+")" "(C," + to_string(LC) +")");
// // //         }
// // //         else if(opcode=="EQU"){
// // //             int value=evaulateexp(operand);
// // //             if(!symtab.empty()){
// // //                 auto it=symtab.end();
// // //                 --it;
// // //                 it->second=value;
// // //             }
// // //             intermediateCode.push_back("(AD,"+to_string(code)+")" "(C,"+operand+")");

// // //         }
// // //     }

// // //     void handleDL(string opcode,string operand,string label){
// // //         int code=DL_TAB[opcode];

// // //         if(opcode=="DC"){
// // //             int val=stoi(removeQuotes(operand));
// // //             if(label!="") symtab[label]=LC;
// // //             LC+=1;
// // //             intermediateCode.push_back("(DL,"+to_string(code)+")" "(C,"+to_string(val)+")");
// // //         }
// // //         else if(opcode=="DS"){
// // //             int val=stoi(removeQuotes(operand));
// // //             if(label!="") symtab[label]=LC;
// // //             LC+=val;
// // //             intermediateCode.push_back("(DL,"+to_string(code)+")" "(C,"+to_string(val)+")");
// // //         }
// // //     }

// // //     void handleIS(string opcode,string operand){
// // //         int code=OP_TAB[opcode];
// // //         vector<string>ops;
// // //         string temp=operand;
// // //         replace(temp.begin(),temp.end(),',',' ');
// // //         stringstream ss(temp);
// // //         string ok;
// // //         while(ss>>ok) ops.push_back(ok);

// // //         string ic="(IC,"+to_string(code)+")";
// // //         if(ops.size()==0){
// // //             LC++;
// // //             intermediateCode.push_back(ic);
// // //             return;
// // //         }

// // //         if(REG_TAB.count(ops[0])){
// // //             ic+="(R,"+to_string(REG_TAB[ops[0]])+")";
// // //             if(ops.size()>1){
// // //                 ic+=" "+addressing(ops[1]);
// // //             }
// // //         }
// // //         else{
// // //             ic+=" "+addressing(ops[0]);
// // //         }
// // //         LC++;
// // //         intermediateCode.push_back(ic);
// // //     }



// // //     string addressing(string curr){
// // //         string op=curr;
// // //         if(op.empty()) return "(C,0)";
// // //         if(op[0]=='='){
// // //             int idx=addliteral(op);
// // //             return "(L,"+to_string(idx)+")";
// // //         }
// // //         if(!symtab.count(op))symtab[op]=-1;
// // //         int idx=getSymbol(op);
// // //         return "(S,"+to_string(idx)+")";
// // //     }

// // //     int addliteral(string s){
// // //         for(int i=0;i<littab.size();i++){
// // //             if(littab[i].Lit==s) return i+1;
// // //         }
// // //         littab.push_back(Literal(s));
// // //         return littab.size();

// // //     }

// // //     // void assignliterals(){

// // //     // }

// // //     string removeQuotes(string s) {
// // //         trim(s);
// // //         if (!s.empty() && (s.front() == '\'' || s.front() == '"'))
// // //             s = s.substr(1, s.size() - 2);
// // //         return s;
// // //     }

// // //      int  evaulateexp(string expr) {
// // //         trim(expr);
// // //         size_t plus = expr.find('+');
// // //         size_t minus = expr.find('-');
// // //         if (plus != string::npos)
// // //             return valueOf(expr.substr(0, plus)) + valueOf(expr.substr(plus + 1));
// // //         if (minus != string::npos)
// // //             return valueOf(expr.substr(0, minus)) - valueOf(expr.substr(minus + 1));
// // //         return valueOf(expr);
// // //     }

// // //     void assignliterals() {
// // //     for (auto &lit : littab) {
// // //         if (lit.addr == -1) {
// // //             lit.addr = LC;
// // //             LC++;
// // //         }
// // //     }
// // // }

// // //     int valueOf(string token) {
// // //         trim(token);
// // //         if (isdigit(token[0])) return stoi(token);
// // //         if (symtab.count(token) && symtab[token] != -1) return symtab[token];
// // //         symtab[token] = -1;
// // //         return 0;
// // //     }

// // //     int getSymbol(string s){
// // //         int idx=1;
// // //         for(auto it:symtab){
// // //             if(it.first==s) return idx;
// // //             idx++;
// // //         }
// // //         return idx;
// // //     }

// // //     // int evaulateexp(string s){

// // //     // }


// // //     void writeFiles() {
// // //         ofstream ic("IC.txt"), st("SYMTAB.txt"), lt("LITTAB.txt");

// // //         for (auto &s : intermediateCode) ic << s << "\n";
// // //         int i = 1;
// // //         for (auto &p : symtab)
// // //             st << i++ << "\t" << p.first << "\t" << (p.second == -1 ? "-" : to_string(p.second)) << "\n";
// // //         i = 1;
// // //         for (auto &l : littab)
// // //             lt << i++ << "\t" << l.Lit << "\t" << (l.addr == -1 ? "-" : to_string(l.addr)) << "\n";

// // //         ic.close(); st.close(); lt.close();
// // //     }
// // // };












// // // int main(){
// // //     Pass1 obj;
// // //     obj.runpass("sample.asm");
// // // }































// // #include <bits/stdc++.h>
// // using namespace std;

// // class Literal {
// // public:
// //     string Lit;
// //     int addr;

// //     Literal(string lite, int add = -1) {
// //         Lit = lite;
// //         addr = add;
// //     }
// // };

// // class Pass1 {
// // private:
// //     map<string, int> OP_TAB, AD_TAB, DL_TAB, REG_TAB;
// //     map<string, int> symtab;
// //     vector<string> symOrder; // preserves symbol insertion order
// //     vector<Literal> littab;
// //     vector<string> intermediateCode;
// //     int LC = 0;

// // public:
// //     Pass1() {
// //         OP_TAB = {
// //             {"STOP", 0}, {"ADD", 1}, {"SUB", 2}, {"MULT", 3},
// //             {"MOVER", 4}, {"MOVEM", 5}, {"COMP", 6}, {"BC", 7},
// //             {"DIV", 8}, {"READ", 9}, {"PRINT", 10}
// //         };

// //         AD_TAB = {{"START", 1}, {"END", 2}, {"ORIGIN", 3}, {"EQU", 4}, {"LTORG", 5}};
// //         DL_TAB = {{"DC", 1}, {"DS", 2}};
// //         REG_TAB = {{"AREG", 1}, {"BREG", 2}, {"CREG", 3}, {"DREG", 4}};
// //     }

// //     void runpass(string filename) {
// //         string line;
// //         ifstream fin(filename);
// //         while (getline(fin, line)) {
// //             trim(line);
// //             if (line.empty() || line[0] == ';') continue;
// //             processLine(line);
// //         }
// //         assignliterals();
// //         writeFiles();
// //     }

// //     void trim(string& s) {
// //         while (!s.empty() && isspace(s.front())) s.erase(s.begin());
// //         while (!s.empty() && isspace(s.back())) s.pop_back();
// //     }

// //     bool isMemo(string s) {
// //         return OP_TAB.count(s) || AD_TAB.count(s) || DL_TAB.count(s) || REG_TAB.count(s);
// //     }

// //     void processLine(string line) {
// //         stringstream ss(line);
// //         vector<string> tokens;
// //         string tok;
// //         while (ss >> tok) tokens.push_back(tok);

// //         string label = "";
// //         string opcode = "";
// //         string operand = "";
// //         int idx = 0;
// //         if (tokens.size() == 0) return;

// //         // label
// //         if (!isMemo(tokens[idx])) {
// //             label = tokens[idx];
// //             if (symtab.find(label) == symtab.end()) {
// //                 symtab[label] = LC;
// //                 symOrder.push_back(label);
// //             }
// //             idx++;
// //         }

// //         if (idx >= tokens.size()) return;
// //         opcode = tokens[idx++];
// //         for (int i = idx; i < tokens.size(); i++) {
// //             operand += tokens[i];
// //             if (i != tokens.size() - 1) operand += " ";
// //         }

// //         if (AD_TAB.count(opcode)) handleAD(opcode, operand, label);
// //         else if (DL_TAB.count(opcode)) handleDL(opcode, operand, label);
// //         else if (OP_TAB.count(opcode)) handleIS(opcode, operand);
// //     }

// //     void handleAD(string opcode, string operand, string label = "") {
// //         int code = AD_TAB[opcode];
// //         if (opcode == "START") {
// //             int startaddr = stoi(removeQuotes(operand));
// //             intermediateCode.push_back("(AD," + to_string(code) + ")(C," + to_string(startaddr) + ")");
// //             LC = startaddr;
// //         } else if (opcode == "END" || opcode == "LTORG") {
// //             intermediateCode.push_back("(AD," + to_string(code) + ")");
// //             assignliterals();
// //         } else if (opcode == "ORIGIN") {
// //             LC = evaluateExp(operand);
// //             intermediateCode.push_back("(AD," + to_string(code) + ")(C," + to_string(LC) + ")");
// //         } else if (opcode == "EQU") {
// //             if (!label.empty()) {
// //                 int val = evaluateExp(operand);
// //                 symtab[label] = val;
// //             }
// //             intermediateCode.push_back("(AD," + to_string(code) + ")(C," + operand + ")");
// //         }
// //     }

// //     void handleDL(string opcode, string operand, string label = "") {
// //         int code = DL_TAB[opcode];
// //         int val = stoi(removeQuotes(operand));
// //         if (label != "" && symtab.find(label) == symtab.end()) {
// //             symtab[label] = LC;
// //             symOrder.push_back(label);
// //         }

// //         if (opcode == "DC") {
// //             LC += 1;
// //             intermediateCode.push_back("(DL," + to_string(code) + ")(C," + to_string(val) + ")");
// //         } else if (opcode == "DS") {
// //             LC += val;
// //             intermediateCode.push_back("(DL," + to_string(code) + ")(C," + to_string(val) + ")");
// //         }
// //     }

// //     void handleIS(string opcode, string operand) {
// //         int code = OP_TAB[opcode];
// //         vector<string> ops;
// //         string temp = operand;
// //         replace(temp.begin(), temp.end(), ',', ' ');
// //         stringstream ss(temp);
// //         string ok;
// //         while (ss >> ok) ops.push_back(ok);

// //         string ic = "(IC," + to_string(code) + ")";
// //         if (ops.size() == 0) {
// //             LC++;
// //             intermediateCode.push_back(ic);
// //             return;
// //         }

// //         if (REG_TAB.count(ops[0])) {
// //             ic += "(R," + to_string(REG_TAB[ops[0]]) + ")";
// //             if (ops.size() > 1) ic += " " + addressing(ops[1]);
// //         } else {
// //             ic += " " + addressing(ops[0]);
// //         }

// //         LC++;
// //         intermediateCode.push_back(ic);
// //     }

// //     string addressing(string curr) {
// //         string op = curr;
// //         if (op.empty()) return "(C,0)";
// //         if (op[0] == '=') {
// //             int idx = addLiteral(op);
// //             return "(L," + to_string(idx) + ")";
// //         }
// //         if (!symtab.count(op)) {
// //             symtab[op] = -1;
// //             symOrder.push_back(op);
// //         }
// //         int idx = getSymbol(op);
// //         return "(S," + to_string(idx) + ")";
// //     }

// //     int addLiteral(string s) {
// //         for (int i = 0; i < littab.size(); i++)
// //             if (littab[i].Lit == s) return i + 1;
// //         littab.push_back(Literal(s));
// //         return littab.size();
// //     }

// //     string removeQuotes(string s) {
// //         trim(s);
// //         if (!s.empty() && (s.front() == '\'' || s.front() == '"'))
// //             s = s.substr(1, s.size() - 2);
// //         return s;
// //     }

// //     int evaluateExp(string expr) {
// //         trim(expr);
// //         size_t plus = expr.find('+');
// //         size_t minus = expr.find('-');
// //         if (plus != string::npos)
// //             return valueOf(expr.substr(0, plus)) + valueOf(expr.substr(plus + 1));
// //         if (minus != string::npos)
// //             return valueOf(expr.substr(0, minus)) - valueOf(expr.substr(minus + 1));
// //         return valueOf(expr);
// //     }

// //     void assignliterals() {
// //         for (auto &lit : littab) {
// //             if (lit.addr == -1) {
// //                 lit.addr = LC;
// //                 LC++;
// //             }
// //         }
// //     }

// //     int valueOf(string token) {
// //         trim(token);
// //         if (isdigit(token[0])) return stoi(token);
// //         if (symtab.count(token) && symtab[token] != -1) return symtab[token];
// //         return 0;
// //     }

// //     int getSymbol(string s) {
// //         for (int i = 0; i < symOrder.size(); i++)
// //             if (symOrder[i] == s) return i + 1;
// //         return symOrder.size() + 1; // if not found
// //     }

// //     void writeFiles() {
// //         ofstream ic("IC.txt"), st("SYMTAB.txt"), lt("LITTAB.txt");

// //         for (auto &s : intermediateCode) ic << s << "\n";

// //         for (int i = 0; i < symOrder.size(); i++) {
// //             string sym = symOrder[i];
// //             st << i + 1 << "\t" << sym << "\t" << (symtab[sym] == -1 ? "-" : to_string(symtab[sym])) << "\n";
// //         }

// //         for (int i = 0; i < littab.size(); i++) {
// //             lt << i + 1 << "\t" << littab[i].Lit << "\t" << (littab[i].addr == -1 ? "-" : to_string(littab[i].addr)) << "\n";
// //         }

// //         ic.close(); st.close(); lt.close();
// //     }
// // };

// // int main() {
// //     Pass1 obj;
// //     obj.runpass("sample_2.asm");
// // }




































// #include <bits/stdc++.h>
// using namespace std;

// class Literal {
// public:
//     string Lit;
//     int addr;

//     Literal(string lite, int add = -1) {
//         Lit = lite;
//         addr = add;
//     }
// };

// class Pass1 {
// private:
//     map<string, int> OP_TAB, AD_TAB, DL_TAB, REG_TAB;
//     map<string, int> symtab;
//     vector<string> symOrder; // preserve symbol insertion order
//     vector<Literal> littab;
//     vector<string> intermediateCode;
//     int LC = 0;

//     // Condition codes for BC
//     set<string> COND_CODES = {"LT", "LE", "GT", "GE", "EQ", "NE"};

// public:
//     Pass1() {
//         OP_TAB = {
//             {"STOP", 0}, {"ADD", 1}, {"SUB", 2}, {"MULT", 3},
//             {"MOVER", 4}, {"MOVEM", 5}, {"COMP", 6}, {"BC", 7},
//             {"DIV", 8}, {"READ", 9}, {"PRINT", 10}
//         };

//         AD_TAB = {{"START", 1}, {"END", 2}, {"ORIGIN", 3}, {"EQU", 4}, {"LTORG", 5}};
//         DL_TAB = {{"DC", 1}, {"DS", 2}};
//         REG_TAB = {{"AREG", 1}, {"BREG", 2}, {"CREG", 3}, {"DREG", 4}};
//     }

//     void runpass(string filename) {
//         string line;
//         ifstream fin(filename);
//         while (getline(fin, line)) {
//             trim(line);
//             if (line.empty() || line[0] == ';') continue;
//             processLine(line);
//         }
//         assignliterals();
//         writeFiles();
//     }

//     void trim(string& s) {
//         while (!s.empty() && isspace(s.front())) s.erase(s.begin());
//         while (!s.empty() && isspace(s.back())) s.pop_back();
//     }

//     bool isMemo(string s) {
//         return OP_TAB.count(s) || AD_TAB.count(s) || DL_TAB.count(s) || REG_TAB.count(s);
//     }

//     void processLine(string line) {
//         stringstream ss(line);
//         vector<string> tokens;
//         string tok;
//         while (ss >> tok) tokens.push_back(tok);

//         string label = "", opcode = "", operand = "";
//         int idx = 0;
//         if (tokens.size() == 0) return;

//         // Label
//         if (!isMemo(tokens[idx])) {
//             label = tokens[idx];
//             if (symtab.find(label) == symtab.end()) {
//                 symtab[label] = LC;
//                 symOrder.push_back(label);
//             } else if (symtab[label] == -1) { // previously forward reference
//                 symtab[label] = LC;
//             }
//             idx++;
//         }

//         if (idx >= tokens.size()) return;
//         opcode = tokens[idx++];
//         for (int i = idx; i < tokens.size(); i++) {
//             operand += tokens[i];
//             if (i != tokens.size() - 1) operand += " ";
//         }

//         if (AD_TAB.count(opcode)) handleAD(opcode, operand, label);
//         else if (DL_TAB.count(opcode)) handleDL(opcode, operand, label);
//         else if (OP_TAB.count(opcode)) handleIS(opcode, operand);
//     }

//     void handleAD(string opcode, string operand, string label = "") {
//         int code = AD_TAB[opcode];
//         if (opcode == "START") {
//             int startaddr = stoi(removeQuotes(operand));
//             intermediateCode.push_back("(AD," + to_string(code) + ")(C," + to_string(startaddr) + ")");
//             LC = startaddr;
//         } else if (opcode == "END" || opcode == "LTORG") {
//             intermediateCode.push_back("(AD," + to_string(code) + ")");
//             assignliterals();
//         } else if (opcode == "ORIGIN") {
//             LC = evaluateExp(operand);
//             intermediateCode.push_back("(AD," + to_string(code) + ")(C," + to_string(LC) + ")");
//         } else if (opcode == "EQU") {
//             if (!label.empty()) {
//                 int val = evaluateExp(operand);
//                 symtab[label] = val;
//             }
//             intermediateCode.push_back("(AD," + to_string(code) + ")(C," + operand + ")");
//         }
//     }

//     void handleDL(string opcode, string operand, string label = "") {
//         int code = DL_TAB[opcode];
//         int val = stoi(removeQuotes(operand));
//         if (label != "") {
//             if (symtab.find(label) == symtab.end()) {
//                 symtab[label] = LC;
//                 symOrder.push_back(label);
//             } else if (symtab[label] == -1) {
//                 symtab[label] = LC;
//             }
//         }

//         if (opcode == "DC") {
//             LC += 1;
//             intermediateCode.push_back("(DL," + to_string(code) + ")(C," + to_string(val) + ")");
//         } else if (opcode == "DS") {
//             LC += val;
//             intermediateCode.push_back("(DL," + to_string(code) + ")(C," + to_string(val) + ")");
//         }
//     }

//     void handleIS(string opcode, string operand) {
//         int code = OP_TAB[opcode];
//         vector<string> ops;
//         string temp = operand;
//         replace(temp.begin(), temp.end(), ',', ' ');
//         stringstream ss(temp);
//         string ok;
//         while (ss >> ok) ops.push_back(ok);

//         string ic = "(IC," + to_string(code) + ")";
//         if (ops.size() == 0) {
//             LC++;
//             intermediateCode.push_back(ic);
//             return;
//         }

//         if (REG_TAB.count(ops[0])) {
//             ic += "(R," + to_string(REG_TAB[ops[0]]) + ")";
//             if (ops.size() > 1) ic += " " + addressing(ops[1]);
//         } else {
//             ic += " " + addressing(ops[0]);
//         }

//         LC++;
//         intermediateCode.push_back(ic);
//     }

//     string addressing(string curr) {
//         string op = curr;
//         if (op.empty()) return "(C,0)";
//         if (op[0] == '=') {
//             int idx = addLiteral(op);
//             return "(L," + to_string(idx) + ")";
//         }
//         // Do not treat condition codes as symbols
//         if (COND_CODES.count(op)) return "(C,0)";
//         // Add forward reference if needed
//         if (!symtab.count(op)) {
//             symtab[op] = -1;
//             symOrder.push_back(op);
//         }
//         int idx = getSymbol(op);
//         return "(S," + to_string(idx) + ")";
//     }

//     int addLiteral(string s) {
//         for (int i = 0; i < littab.size(); i++)
//             if (littab[i].Lit == s) return i + 1;
//         littab.push_back(Literal(s));
//         return littab.size();
//     }

//     string removeQuotes(string s) {
//         trim(s);
//         if (!s.empty() && (s.front() == '\'' || s.front() == '"'))
//             s = s.substr(1, s.size() - 2);
//         return s;
//     }

//     int evaluateExp(string expr) {
//         trim(expr);
//         size_t plus = expr.find('+');
//         size_t minus = expr.find('-');
//         if (plus != string::npos)
//             return valueOf(expr.substr(0, plus)) + valueOf(expr.substr(plus + 1));
//         if (minus != string::npos)
//             return valueOf(expr.substr(0, minus)) - valueOf(expr.substr(minus + 1));
//         return valueOf(expr);
//     }

//     void assignliterals() {
//         for (auto &lit : littab) {
//             if (lit.addr == -1) {
//                 lit.addr = LC;
//                 LC++;
//             }
//         }
//     }

//     int valueOf(string token) {
//         trim(token);
//         if (isdigit(token[0])) return stoi(token);
//         if (symtab.count(token) && symtab[token] != -1) return symtab[token];
//         return 0;
//     }

//     int getSymbol(string s) {
//         for (int i = 0; i < symOrder.size(); i++)
//             if (symOrder[i] == s) return i + 1;
//         return symOrder.size() + 1; // if not found
//     }

//     void writeFiles() {
//         ofstream ic("IC.txt"), st("SYMTAB.txt"), lt("LITTAB.txt");

//         for (auto &s : intermediateCode) ic << s << "\n";

//         for (int i = 0; i < symOrder.size(); i++) {
//             string sym = symOrder[i];
//             st << i + 1 << "\t" << sym << "\t" << (symtab[sym] == -1 ? "-" : to_string(symtab[sym])) << "\n";
//         }

//         for (int i = 0; i < littab.size(); i++) {
//             lt << i + 1 << "\t" << littab[i].Lit << "\t" << (littab[i].addr == -1 ? "-" : to_string(littab[i].addr)) << "\n";
//         }

//         ic.close(); st.close(); lt.close();
//     }
// };

// int main() {
//     Pass1 obj;
//     obj.runpass("sample_3.asm");
// }
































#include <bits/stdc++.h>
using namespace std;

class Literal {
public:
    string Lit;
    int addr;
    Literal(string lite, int add = -1) {
        Lit = lite;
        addr = add;
    }
};

class Pass1 {
private:
    map<string, int> OP_TAB, AD_TAB, DL_TAB, REG_TAB;
    map<string, int> symtab;
    vector<string> symOrder; // preserve symbol insertion order
    vector<Literal> littab;
    vector<string> intermediateCode;
    int LC = 0;

    set<string> COND_CODES = {"LT","LE","GT","GE","EQ","NE"};

public:
    Pass1() {
        OP_TAB = {{"STOP",0},{"ADD",1},{"SUB",2},{"MULT",3},
                  {"MOVER",4},{"MOVEM",5},{"COMP",6},{"BC",7},
                  {"DIV",8},{"READ",9},{"PRINT",10}};
        AD_TAB = {{"START",1},{"END",2},{"ORIGIN",3},{"EQU",4},{"LTORG",5}};
        DL_TAB = {{"DC",1},{"DS",2}};
        REG_TAB = {{"AREG",1},{"BREG",2},{"CREG",3},{"DREG",4}};
    }

    void runpass(string filename) {
        string line;
        ifstream fin(filename);
        while(getline(fin,line)) {
            trim(line);
            if(line.empty() || line[0]==';') continue;
            processLine(line);
        }
        assignliterals(); // final literals at END
        writeFiles();
    }

    void trim(string &s) {
        while(!s.empty() && isspace(s.front())) s.erase(s.begin());
        while(!s.empty() && isspace(s.back())) s.pop_back();
    }

    bool isMemo(string s) {
        return OP_TAB.count(s) || AD_TAB.count(s) || DL_TAB.count(s) || REG_TAB.count(s);
    }

    void processLine(string line) {
        stringstream ss(line);
        vector<string> tokens;
        string tok;
        while(ss >> tok) tokens.push_back(tok);

        string label="", opcode="", operand="";
        int idx = 0;
        if(tokens.empty()) return;

        // label
        if(!isMemo(tokens[idx])) {
            label = tokens[idx];
            if(symtab.find(label)==symtab.end()) {
                symtab[label]=LC;
                symOrder.push_back(label);
            } else if(symtab[label]==-1) symtab[label]=LC; // forward ref
            idx++;
        }

        if(idx >= tokens.size()) return;
        opcode = tokens[idx++];
        for(int i=idx;i<tokens.size();i++) {
            operand += tokens[i];
            if(i!=tokens.size()-1) operand+=" ";
        }

        if(AD_TAB.count(opcode)) handleAD(opcode,operand,label);
        else if(DL_TAB.count(opcode)) handleDL(opcode,operand,label);
        else if(OP_TAB.count(opcode)) handleIS(opcode,operand);
    }

    void handleAD(string opcode,string operand,string label="") {
        int code = AD_TAB[opcode];
        if(opcode=="START") {
            int startaddr = stoi(removeQuotes(operand));
            intermediateCode.push_back("(AD,"+to_string(code)+")(C,"+to_string(startaddr)+")");
            LC = startaddr;
        } else if(opcode=="END" || opcode=="LTORG") {
            intermediateCode.push_back("(AD,"+to_string(code)+")");
            assignliterals(); // assign literals and add IC for them
        } else if(opcode=="ORIGIN") {
            LC = evaluateExp(operand);
            intermediateCode.push_back("(AD,"+to_string(code)+")(C,"+to_string(LC)+")");
        } else if(opcode=="EQU") {
            if(!label.empty()) {
                int val = evaluateExp(operand);
                symtab[label]=val;
            }
            intermediateCode.push_back("(AD,"+to_string(code)+")(C,"+to_string(evaluateExp(operand))+")");
        }
    }

    void handleDL(string opcode,string operand,string label="") {
        int code = DL_TAB[opcode];
        int val = stoi(removeQuotes(operand));
        if(label!="") {
            if(symtab.find(label)==symtab.end()) {
                symtab[label]=LC;
                symOrder.push_back(label);
            } else if(symtab[label]==-1) symtab[label]=LC;
        }

        if(opcode=="DC") {
            intermediateCode.push_back("(DL,"+to_string(code)+")(C,"+to_string(val)+")");
            LC++;
        } else if(opcode=="DS") {
            intermediateCode.push_back("(DL,"+to_string(code)+")(C,"+to_string(val)+")");
            LC+=val;
        }
    }

    void handleIS(string opcode,string operand) {
        int code = OP_TAB[opcode];
        vector<string> ops;
        string temp = operand;
        replace(temp.begin(),temp.end(),',',' ');
        stringstream ss(temp);
        string ok;
        while(ss>>ok) ops.push_back(ok);

        string ic="(IC,"+to_string(code)+")";

        if(opcode=="BC" && ops.size()==2) {
            // BC instruction: ops[0]=condition, ops[1]=symbol
            ic += "(CC,"+to_string(0)+") "+addressing(ops[1]);
        } else {
            if(!ops.empty() && REG_TAB.count(ops[0])) {
                ic+="(R,"+to_string(REG_TAB[ops[0]])+")";
                if(ops.size()>1) ic+=" "+addressing(ops[1]);
            } else if(!ops.empty()) ic+=" "+addressing(ops[0]);
        }
        intermediateCode.push_back(ic);
        LC++;
    }

    string addressing(string curr) {
        string op = curr;
        if(op.empty()) return "(C,0)";
        if(op[0]=='=') {
            int idx = addLiteral(op);
            return "(L,"+to_string(idx)+")";
        }
        if(COND_CODES.count(op)) return "(C,0)";
        if(!symtab.count(op)) { symtab[op]=-1; symOrder.push_back(op); }
        int idx = getSymbol(op);
        return "(S,"+to_string(idx)+")";
    }

    int addLiteral(string s) {
        for(int i=0;i<littab.size();i++)
            if(littab[i].Lit==s) return i+1;
        littab.push_back(Literal(s));
        return littab.size();
    }

    int evaluateExp(string expr) {
        trim(expr);
        size_t plus = expr.find('+'), minus = expr.find('-');
        if(plus!=string::npos) return valueOf(expr.substr(0,plus))+valueOf(expr.substr(plus+1));
        if(minus!=string::npos) return valueOf(expr.substr(0,minus))-valueOf(expr.substr(minus+1));
        return valueOf(expr);
    }

    void assignliterals() {
        for(auto &lit:littab) {
            if(lit.addr==-1) {
                lit.addr=LC;
                intermediateCode.push_back("(DL,01)(C,"+to_string(LC)+")");
                LC++;
            }
        }
    }

    int valueOf(string token) {
        trim(token);
        if(isdigit(token[0])) return stoi(token);
        if(symtab.count(token) && symtab[token]!=-1) return symtab[token];
        return 0;
    }

    int getSymbol(string s) {
        for(int i=0;i<symOrder.size();i++)
            if(symOrder[i]==s) return i+1;
        return symOrder.size()+1;
    }

    string removeQuotes(string s) { trim(s); if(!s.empty() && (s.front()=='\'' || s.front()=='"')) s=s.substr(1,s.size()-2); return s; }

    void writeFiles() {
        ofstream ic("IC.txt"), st("SYMTAB.txt"), lt("LITTAB.txt");
        for(auto &s:intermediateCode) ic << s << "\n";
        for(int i=0;i<symOrder.size();i++)
            st << i+1 << "\t" << symOrder[i] << "\t" << (symtab[symOrder[i]]==-1?"-":to_string(symtab[symOrder[i]])) << "\n";
        for(int i=0;i<littab.size();i++)
            lt << i+1 << "\t" << littab[i].Lit << "\t" << (littab[i].addr==-1?"-":to_string(littab[i].addr)) << "\n";
    }
};

int main() {
    Pass1 obj;
    obj.runpass("sample_3.asm");
}

