#include <bits/stdc++.h>
using namespace std;

struct Literal {
    string literal;
    int address;
    Literal(string lit, int addr = -1) : literal(lit), address(addr) {}
};

class Pass1Assembler {
private:
    map<string, int> OP_TAB, AD_TAB, DL_TAB, REG_TAB;
    map<string, int> symtab;
    vector<Literal> littab;
    vector<string> intermediateCode;
    int LC = 0;
    bool started = false;

public:
    Pass1Assembler() {
        // Initialize tables
        OP_TAB = {
            {"STOP", 0}, {"ADD", 1}, {"SUB", 2}, {"MULT", 3},
            {"MOVER", 4}, {"MOVEM", 5}, {"COMP", 6}, {"BC", 7},
            {"DIV", 8}, {"READ", 9}, {"PRINT", 10}
        };

        AD_TAB = {{"START", 1}, {"END", 2}, {"ORIGIN", 3}, {"EQU", 4}, {"LTORG", 5}};
        DL_TAB = {{"DC", 1}, {"DS", 2}};
        REG_TAB = {{"AREG", 1}, {"BREG", 2}, {"CREG", 3}, {"DREG", 4}};
    }

    void runPass1(string filename) {
        ifstream fin(filename);
        if (!fin.is_open()) {
            cerr << "Error opening file.\n";
            return;
        }

        string line;
        while (getline(fin, line)) {
            trim(line);
            if (line.empty() || line[0] == ';' || line[0] == '#') continue;
            processLine(line);
        }

        assignLiterals();
        writeFiles();
    }

private:
    // Helper to trim string
    static void trim(string &s) {
        while (!s.empty() && isspace(s.front())) s.erase(s.begin());
        while (!s.empty() && isspace(s.back())) s.pop_back();
    }

    bool isMnemonic(const string &tok) {
        string t = upper(tok);
        return OP_TAB.count(t) || AD_TAB.count(t) || DL_TAB.count(t) || REG_TAB.count(t);
    }

    static string upper(string s) {
        for (auto &ch : s) ch = toupper(ch);
        return s;
    }

    void processLine(const string &line) {
        stringstream ss(line);
        vector<string> tokens;
        string tok;
        while (ss >> tok) tokens.push_back(tok);
        if (tokens.empty()) return;

        string label = "", opcode = "", operandsPart = "";
        int idx = 0;

        // If first token isn't a mnemonic, it's a label
        if (!isMnemonic(tokens[0])) {
            label = tokens[0];
            idx++;
            symtab.insert({label, LC});
        }

        if (idx >= (int)tokens.size()) return;
        opcode = upper(tokens[idx++]);

        // Join remaining tokens as operands
        for (int i = idx; i < (int)tokens.size(); ++i) {
            if (i > idx) operandsPart += " ";
            operandsPart += tokens[i];
        }

        if (AD_TAB.count(opcode)) {
            handleAD(opcode, operandsPart);
        } else if (DL_TAB.count(opcode)) {
            handleDL(opcode, operandsPart, label);
        } else if (OP_TAB.count(opcode)) {
            handleIS(opcode, operandsPart);
        } else {
            cerr << "Unknown opcode: " << opcode << " in line: " << line << endl;
        }
    }

    void handleAD(const string &directive, const string &operands) {
        int code = AD_TAB[directive];
        if (directive == "START") {
            int startAddr = stoi(operands);
            LC = startAddr;
            intermediateCode.push_back("(AD," + to_string(code) + ") (C," + to_string(startAddr) + ")");
        } else if (directive == "END" || directive == "LTORG") {
            intermediateCode.push_back("(AD," + to_string(code) + ")");
            assignLiterals();
        } else if (directive == "ORIGIN") {
            int newLC = evaluateExpression(operands);
            LC = newLC;
            intermediateCode.push_back("(AD," + to_string(code) + ") (C," + to_string(newLC) + ")");
        } else if (directive == "EQU") {
            int value = evaluateExpression(operands);
            // Update last symbol in symtab
            if (!symtab.empty()) {
                auto it = symtab.end(); --it;
                it->second = value;
            }
            intermediateCode.push_back("(AD," + to_string(code) + ") (C," + operands + ")");
        }
    }

    void handleDL(const string &directive, const string &operands, const string &label) {
        int code = DL_TAB[directive];
        if (directive == "DC") {
            int val = stoi(removeQuotes(operands));
            if (!label.empty()) symtab[label] = LC;
            intermediateCode.push_back("(DL," + to_string(code) + ") (C," + to_string(val) + ")");
            LC += 1;
        } else if (directive == "DS") {
            int size = stoi(removeQuotes(operands));
            if (!label.empty()) symtab[label] = LC;
            intermediateCode.push_back("(DL," + to_string(code) + ") (C," + to_string(size) + ")");
            LC += size;
        }
    }

    void handleIS(const string &opcode, const string &operandsPart) {
        int code = OP_TAB[opcode];
        vector<string> ops;
        string opStr = operandsPart;
        replace(opStr.begin(), opStr.end(), ',', ' ');
        stringstream ss(opStr);
        string t;
        while (ss >> t) ops.push_back(t);

        string ic = "(IS," + to_string(code) + ")";
        if (ops.empty()) {
            intermediateCode.push_back(ic);
            LC++;
            return;
        }

        // First operand could be a register
        if (REG_TAB.count(upper(ops[0]))) {
            ic += " (R," + to_string(REG_TAB[upper(ops[0])]) + ")";
            if (ops.size() > 1)
                ic += " " + addressing(ops[1]);
        } else {
            ic += " " + addressing(ops[0]);
        }
        intermediateCode.push_back(ic);
        LC++;
    }

    string addressing(const string &operand) {
        string op = operand;
        if (op.empty()) return "(C,0)";
        if (op[0] == '=') {
            int idx = addLiteral(op);
            return "(L," + to_string(idx) + ")";
        }
        if (isdigit(op[0])) return "(C," + op + ")";
        if (!symtab.count(op)) symtab[op] = -1; // forward reference
        int idx = getSymbolIndex(op);
        return "(S," + to_string(idx) + ")";
    }

    int addLiteral(const string &lit) {
        for (size_t i = 0; i < littab.size(); i++)
            if (littab[i].literal == lit) return i + 1;
        littab.push_back(Literal(lit));
        return littab.size();
    }

    // void assignLiterals() {
    //     for (auto &lit : littab) {
    //         if (lit.address == -1) {
    //             lit.address = LC++;
    //         }
    //     }
    // }
    void assignLiterals() {
    for (auto &lit : littab) {
        if (lit.address == -1) {
            lit.address = LC;
            LC++;
        }
    }
}


    int getSymbolIndex(const string &sym) {
        int idx = 1;
        for (auto &p : symtab) {
            if (p.first == sym) return idx;
            idx++;
        }
        return idx;
    }

    static string removeQuotes(string s) {
        trim(s);
        if (!s.empty() && (s.front() == '\'' || s.front() == '"'))
            s = s.substr(1, s.size() - 2);
        return s;
    }

    int evaluateExpression(string expr) {
        trim(expr);
        size_t plus = expr.find('+');
        size_t minus = expr.find('-');
        if (plus != string::npos)
            return valueOf(expr.substr(0, plus)) + valueOf(expr.substr(plus + 1));
        if (minus != string::npos)
            return valueOf(expr.substr(0, minus)) - valueOf(expr.substr(minus + 1));
        return valueOf(expr);
    }

    int valueOf(string token) {
        trim(token);
        if (isdigit(token[0])) return stoi(token);
        if (symtab.count(token) && symtab[token] != -1) return symtab[token];
        symtab[token] = -1;
        return 0;
    }

    void writeFiles() {
        ofstream ic("IC.txt"), st("SYMTAB.txt"), lt("LITTAB.txt");

        for (auto &s : intermediateCode) ic << s << "\n";
        int i = 1;
        for (auto &p : symtab)
            st << i++ << "\t" << p.first << "\t" << (p.second == -1 ? "-" : to_string(p.second)) << "\n";
        i = 1;
        for (auto &l : littab)
            lt << i++ << "\t" << l.literal << "\t" << (l.address == -1 ? "-" : to_string(l.address)) << "\n";

        ic.close(); st.close(); lt.close();
    }
};

int main(int argc, char* argv[]) {
    string file = (argc > 1) ? argv[1] : "sample.asm";
    Pass1Assembler asm1;
    asm1.runPass1(file);
    cout << "Pass-1 completed. Outputs generated: IC.txt, SYMTAB.txt, LITTAB.txt\n";
    return 0;
}
