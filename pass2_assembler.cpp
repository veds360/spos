// #include <bits/stdc++.h>
// using namespace std;

// // File names
// const string IC_FILE = "IC.txt";
// const string SYM_FILE = "SYMTAB.txt";
// const string LIT_FILE = "LIT.txt";
// const string OUT_FILE = "machine_code.txt";

// // Helper to extract address column from SYM.txt / LIT.txt
// vector<int> parseAddrColumn(const vector<string>& lines) {
//     vector<int> out;
//     regex numPattern("(-?\\d+)");
//     for (auto& raw : lines) {
//         string line = raw;
//         if (line.empty()) continue;
//         stringstream ss(line);
//         string word;
//         string last;
//         while (ss >> word) last = word; // take last column
//         smatch m;
//         if (regex_search(last, m, numPattern))
//             out.push_back(stoi(m.str(1)));
//         else
//             out.push_back(0);
//     }
//     return out;
// }

// // Helper: find constant (C,value)
// int findConstant(const vector<string>& tokens) {
//     for (auto& t : tokens) {
//         if (t.rfind("C,", 0) == 0)
//             return stoi(t.substr(2));
//         else if (regex_match(t, regex("\\d+")))
//             return stoi(t);
//     }
//     return 0;
// }

// // Helper: extract index number
// int parseIndex(string s) {
//     regex num("(\\d+)");
//     smatch m;
//     if (regex_search(s, m, num)) return stoi(m.str(1));
//     return 0;
// }

// // Get address from table list
// int getAddr(const vector<int>& list, int idx1) {
//     if (idx1 <= 0 || idx1 > (int)list.size()) {
//         cerr << "Warning: reference to index " << idx1
//              << " out of range (size=" << list.size() << "). Using 0.\n";
//         return 0;
//     }
//     return list[idx1 - 1];
// }

// int main() {
//     ios::sync_with_stdio(false);
//     cin.tie(nullptr);

//     ifstream icFile(IC_FILE), symFile(SYM_FILE), litFile(LIT_FILE);
//     if (!icFile || !symFile || !litFile) {
//         cerr << "Error opening input files.\n";
//         return 1;
//     }

//     vector<string> icLines, symLines, litLines;
//     string line;
//     while (getline(icFile, line)) icLines.push_back(line);
//     while (getline(symFile, line)) symLines.push_back(line);
//     while (getline(litFile, line)) litLines.push_back(line);

//     vector<int> symAddrs = parseAddrColumn(symLines);
//     vector<int> litAddrs = parseAddrColumn(litLines);
//     vector<string> output;

//     int LC = 0;
//     regex paren("\\(([^)]+)\\)");
//     regex plusPat("\\+\\s*(\\d+)");

//     for (auto& raw : icLines) {
//         string s = raw;
//         if (s.empty()) continue;

//         smatch m;
//         vector<string> tokens;
//         string::const_iterator searchStart(s.cbegin());
//         while (regex_search(searchStart, s.cend(), m, paren)) {
//             tokens.push_back(m[1]);
//             searchStart = m.suffix().first;
//         }

//         smatch pm;
//         int offset = 0;
//         if (regex_search(s, pm, plusPat))
//             offset = stoi(pm[1]);

//         if (tokens.empty()) continue;

//         string first = tokens[0];
//         string type, code;
//         size_t commaPos = first.find(',');
//         if (commaPos != string::npos) {
//             type = first.substr(0, commaPos);
//             code = first.substr(commaPos + 1);
//         } else type = first;

//         if (type == "AD") {
//             if (code == "01") {
//                 // START
//                 LC = findConstant(tokens);
//             } else if (code == "03") {
//                 // ORIGIN
//                 if (tokens.size() >= 2 && tokens[1].rfind("S,", 0) == 0) {
//                     int idx = parseIndex(tokens[1].substr(2));
//                     int symAddr = getAddr(symAddrs, idx);
//                     LC = symAddr + offset;
//                 }
//             }
//             // END (AD,02) — no-op
//         }
//         else if (type == "DL") {
//             if (code == "01") {
//                 // DC
//                 int val = findConstant(tokens);
//                 output.push_back(
//                     to_string(LC) + " : 00 0 " + to_string(val));
//                 LC++;
//             } else if (code == "02") {
//                 // DS
//                 int n = findConstant(tokens);
//                 for (int i = 0; i < n; i++) {
//                     output.push_back(to_string(LC) + " : 00 0 000");
//                     LC++;
//                 }
//             }
//         }
//         else if (type == "IS") {
//             int reg = 0, addr = 0;
//             string operand;
//             // find register
//             for (auto& t : tokens)
//                 if (regex_match(t, regex("\\d+")))
//                     reg = stoi(t);
//             // find operand
//             for (auto& t : tokens)
//                 if (t.rfind("S,", 0) == 0 || t.rfind("L,", 0) == 0 || t.rfind("C,", 0) == 0)
//                     operand = t;

//             if (!operand.empty()) {
//                 if (operand.rfind("S,", 0) == 0)
//                     addr = getAddr(symAddrs, parseIndex(operand.substr(2)));
//                 else if (operand.rfind("L,", 0) == 0)
//                     addr = getAddr(litAddrs, parseIndex(operand.substr(2)));
//                 else if (operand.rfind("C,", 0) == 0)
//                     addr = stoi(operand.substr(2));
//             }

//             int opNum = stoi(code);
//             if (code == "00") { reg = 0; addr = 0; } // STOP
//             output.push_back(
//                 to_string(LC) + " : " + code + " " + to_string(reg) + " " + to_string(addr));
//             LC++;
//         }
//     }

//     ofstream outFile(OUT_FILE);
//     for (auto& x : output) outFile << x << "\n";
//     outFile.close();

//     cout << "Generated " << OUT_FILE << " (" << output.size() << " lines)." << endl;
//     for (int i = 0; i < min(20, (int)output.size()); i++)
//         cout << output[i] << endl;

//     return 0;
// }




// #include <bits/stdc++.h>
// using namespace std;

// int main() {
//     ifstream ic("IC.txt");
//     ifstream sym("SYMTAB.txt");
//     ifstream lit("LITTAB.txt");
//     ofstream out("machine_code.txt");

//     if (!ic || !sym || !lit) {
//         cerr << "Error opening input files\n";
//         return 1;
//     }

//     // Symbol and literal tables
//     map<int, int> symAddr, litAddr;
//     string line, symb; int idx, addr;

//     while (getline(sym, line)) {
//         stringstream ss(line);
//         ss >> idx >> symb >> addr;
        
//         symAddr[idx] = addr;
        
//     }

//     while (getline(lit, line)) {
//         stringstream ss(line);
//         ss >> idx >> symb >> addr;
//         litAddr[idx] = addr;
//        // cout<<litAddr[2]<<" ";
//     }

//     int LC = 201;

//     while (getline(ic, line)) {
//         // if (line.empty()) continue;

//         // // START
//         // // if (line.find("(AD,1)") != string::npos) {
//         // //     size_t pos = line.find("(C,");
//         // //     if (pos != string::npos)
//         // //         LC = stoi(line.substr(pos + 3, line.find(")") - pos - 3));
//         // //     continue;
//         // // }

//         // // END, LTORG, etc. — skip
//         // if (line.find("(AD") != string::npos) continue;

//         // // DC - Define Constant
//         // if (line.find("(DL,1)") != string::npos) {
//         //     size_t pos = line.find("(C,");
//         //     int val = stoi(line.substr(pos + 3, line.find(")") - pos - 3));
//         //     out << LC << " : 00 0 " << val << "\n";
//         //     LC++;
//         //     continue;
//         // }

//         // // DS - Define Storage
//         // if (line.find("(DL,2)") != string::npos) {
//         //     size_t pos = line.find("(C,");
//         //     int n = 1;
//         //     if (pos != string::npos)
//         //         n = stoi(line.substr(pos + 3, line.find(")") - pos - 3));
//         //     for (int i = 0; i < n; i++) {
//         //         out << LC << " : 00 0 000\n";
//         //         LC++;
//         //     }
//         //     continue;
//         // }

//         // // IC - Imperative statement
//         // if (line.find("(IC") != string::npos) {
//         //     int opcode = 0, reg = 0, mem = 0;
//         //     size_t pos = line.find("(IC,");
//         //     opcode = stoi(line.substr(pos + 4, line.find(")") - pos - 4));

//         //     // find register
//         //     if (line.find("(R,") != string::npos)
//         //         reg = stoi(line.substr(line.find("(R,") + 3, 1));

//         //     // find symbol/literal address
//         //     if (line.find("(S,") != string::npos) {
//         //         int id = stoi(line.substr(line.find("(S,") + 3, 1));
//         //         mem = symAddr[id];
//         //     }
//         //     else if (line.find("(L,") != string::npos) {
//         //         int id = stoi(line.substr(line.find("(L,") + 3, 1));
//         //         mem = litAddr[id];
//         //     }

//         //     out << LC << " : " 
//         //         << setw(2) << setfill('0') << opcode << " "
//         //         << reg << " "
//         //         << setw(3) << setfill('0') << mem << "\n";
//         //     LC++;
//         // }
//         if (line.empty()) continue;

//     // 1️⃣ Skip all assembler directives (AD)
//     if (line.find("(AD") != string::npos) continue;

//     // 2️⃣ Declarative statements (DL)
//     if (line.find("(DL,1)") != string::npos) { // DC
//         size_t pos = line.find("(C,");
//         int val = stoi(line.substr(pos + 3, line.find(")") - pos - 3));
//         out << LC << " : 00 0 " << val << "\n"; // format: LC : 00 0 value
//         LC++; // move to next memory location
//         continue;
//     }

//     if (line.find("(DL,2)") != string::npos) { // DS
//         size_t pos = line.find("(C,");
//         int n = 1;
//         if (pos != string::npos)
//             n = stoi(line.substr(pos + 3, line.find(")") - pos - 3));
//         for (int i = 0; i < n; i++) {
//             out << LC << " : 00 0 000\n"; // reserve memory with 000
//             LC++;
//         }
//         continue;
//     }

//     // 3️⃣ Imperative statements (IC)
//     if (line.find("(IC") != string::npos) {
//         int opcode = 0, reg = 0, mem = 0;

//         // Extract opcode
//         size_t pos = line.find("(IC,");
//         opcode = stoi(line.substr(pos + 4, line.find(")") - pos - 4));

//         // Extract register (if present)
//         if (line.find("(R,") != string::npos)
//             reg = stoi(line.substr(line.find("(R,") + 3, 1));

//         // Extract memory reference (symbol or literal)
//         if (line.find("(S,") != string::npos) {
//             int id = stoi(line.substr(line.find("(S,") + 3, 1));
//             mem = symAddr[id]; // get address from symbol table
//         } else if (line.find("(L,") != string::npos) {
//             int id = stoi(line.substr(line.find("(L,") + 3, 1));
//             mem = litAddr[id]; // get address from literal table
//         }

//         // Write the machine code line
//         out << LC << " : "
//             << setw(2) << setfill('0') << opcode << " "
//             << reg << " "
//             << setw(3) << setfill('0') << mem << "\n";

//         LC++; // move to next memory location
//     }
//     }

//     cout << "✅ Machine code written to machine_code.txt\n";
//     return 0;
// }













// #include <bits/stdc++.h>
// using namespace std;

// // Helper to extract integer from a token like "(C,201)" or "(S,12)"
// int extractValue(const string& token) {
//     size_t comma = token.find(',');
//     size_t close = token.find(')', comma);
//     return stoi(token.substr(comma + 1, close - comma - 1));
// }

// // Helper to extract index number from S/L tokens like "(S,12)"
// int extractIndex(const string& token) {
//     return extractValue(token);
// }

// int main() {
//     ifstream ic("IC.txt"), sym("SYMTAB.txt"), lit("LITTAB.txt");
//     ofstream out("machine_code.txt");

//     if (!ic || !sym || !lit) {
//         cerr << "Error opening input files\n";
//         return 1;
//     }

//     map<int,int> symAddr, litAddr;
//     string line, symb; int idx, addr;

//     // Read symbol table
//     while (getline(sym, line)) {
//         stringstream ss(line);
//         ss >> idx >> symb >> addr;
//         symAddr[idx] = addr;
//     }

//     // Read literal table
//     while (getline(lit, line)) {
//         stringstream ss(line);
//         ss >> idx >> symb >> addr;
//         litAddr[idx] = addr;
//     }

//     int LC = 201; // known starting location

//     while (getline(ic, line)) {
//         if (line.empty()) continue;

//         // Skip all assembler directives (AD)
//         if (line.find("(AD") != string::npos) continue;

//         // DS / DC - Declarative
//         if (line.find("(DL") != string::npos) {
//             if (line.find("(DL,1)") != string::npos) { // DC
//                 size_t cPos = line.find("(C,");
//                 if (cPos != string::npos) {
//                     string token = line.substr(cPos, line.find(")", cPos) - cPos + 1);
//                     int val = extractValue(token);
//                     out << LC << " : 00 0 " << val << "\n";
//                     LC++;
//                 }
//             } else if (line.find("(DL,2)") != string::npos) { // DS
//                 size_t cPos = line.find("(C,");
//                 int n = 1; // default reserve 1 word
//                 if (cPos != string::npos) {
//                     string token = line.substr(cPos, line.find(")", cPos) - cPos + 1);
//                     n = extractValue(token);
//                 }
//                 for (int i = 0; i < n; i++) {
//                     out << LC << " : 00 0 000\n";
//                     LC++;
//                 }
//             }
//             continue;
//         }

//         // IC - Imperative statement
//         if (line.find("(IC") != string::npos) {
//             int opcode = 0, reg = 0, mem = 0;

//             // Extract opcode
//             size_t icPos = line.find("(IC,");
//             string tokenIC = line.substr(icPos, line.find(")", icPos) - icPos + 1);
//             opcode = extractValue(tokenIC);

//             // Extract register
//             size_t rPos = line.find("(R,");
//             if (rPos != string::npos) {
//                 string tokenR = line.substr(rPos, line.find(")", rPos) - rPos + 1);
//                 reg = extractValue(tokenR);
//             }

//             // Extract memory reference: S/L/C
//             size_t sPos = line.find("(S,");
//             size_t lPos = line.find("(L,");
//             size_t cPos = line.find("(C,");
            
//             if (sPos != string::npos) {
//                 string tokenS = line.substr(sPos, line.find(")", sPos) - sPos + 1);
//                 int idx = extractIndex(tokenS);
//                 mem = symAddr[idx];

//                 // Check for offset e.g., "(S,1)+3"
//                 size_t plusPos = line.find('+', sPos);
//                 if (plusPos != string::npos) {
//                     int offset = stoi(line.substr(plusPos + 1));
//                     mem += offset;
//                 }

//             } else if (lPos != string::npos) {
//                 string tokenL = line.substr(lPos, line.find(")", lPos) - lPos + 1);
//                 int idx = extractIndex(tokenL);
//                 mem = litAddr[idx];
//             } else if (cPos != string::npos) {
//                 string tokenC = line.substr(cPos, line.find(")", cPos) - cPos + 1);
//                 mem = extractValue(tokenC);
//             }

//             out << LC << " : "
//                 << setw(2) << setfill('0') << opcode << " "
//                 << reg << " "
//                 << setw(3) << setfill('0') << mem << "\n";

//             LC++;
//         }
//     }

//     cout << "✅ Machine code written to machine_code.txt\n";
//     return 0;
// }


















#include <bits/stdc++.h>
using namespace std;

// Helper to extract integer from a token like "(C,201)" or "(S,2)"
int extractValue(const string &token) {
    size_t comma = token.find(',');
    size_t close = token.find(')');
    return stoi(token.substr(comma + 1, close - comma - 1));
}

int main() {
    ifstream icFile("IC.txt");
    ifstream symFile("SYMTAB.txt");
    ifstream litFile("LITTAB.txt");
    ofstream out("machine_code.txt");

    if (!icFile || !symFile || !litFile) {
        cerr << "Error opening files\n";
        return 1;
    }

    // Read symbol table: idx -> addr
    map<int,int> symAddr;
    string line, name;
    int idx, addr;
    while (getline(symFile, line)) {
        stringstream ss(line);
        ss >> idx >> name >> addr;
        symAddr[idx] = addr;
    }

    // Read literal table: idx -> addr
    map<int,int> litAddr;
    while (getline(litFile, line)) {
        stringstream ss(line);
        ss >> idx >> name >> addr;
        litAddr[idx] = addr;
    }

    int LC = 201;

    while (getline(icFile, line)) {
        if (line.empty()) continue;

        // START -> initialize LC
        // if (line.find("(AD,1)") != string::npos) {
        //     size_t pos = line.find("(C,");
        //     LC = extractValue(line.substr(pos, line.find(")", pos) - pos + 1));
        //     continue;
        // }

        // Skip other AD lines
        if (line.find("(AD") != string::npos) continue;

        // DL lines
        if (line.find("(DL,") != string::npos) {
            if (line.find("(DL,1)") != string::npos) { // DC
                size_t pos = line.find("(C,");
                int val = extractValue(line.substr(pos, line.find(")", pos) - pos + 1));
                out << LC << " : 00 0 " << val << "\n";
                LC++;
            } else if (line.find("(DL,2)") != string::npos) { // DS
                size_t pos = line.find("(C,");
                int n = 1;
                if (pos != string::npos)
                    n = extractValue(line.substr(pos, line.find(")", pos) - pos + 1));
                for (int i = 0; i < n; i++) {
                    out << LC << " : 00 0 000\n";
                    LC++;
                }
            }
            continue;
        }

        // IC lines
        if (line.find("(IC") != string::npos) {
            int opcode = 0, reg = 0, mem = 0;

            // Extract opcode
            size_t icPos = line.find("(IC,");
            opcode = extractValue(line.substr(icPos, line.find(")", icPos) - icPos + 1));

            // Extract register if present
            size_t rPos = line.find("(R,");
            if (rPos != string::npos)
                reg = extractValue(line.substr(rPos, line.find(")", rPos) - rPos + 1));

            // Extract memory reference if present
            size_t sPos = line.find("(S,");
            size_t lPos = line.find("(L,");
            size_t cPos = line.find("(C,");

            if (sPos != string::npos) {
                int idx = extractValue(line.substr(sPos, line.find(")", sPos) - sPos + 1));
                mem = symAddr[idx];

                // Handle offset like (S,1)+3
                size_t plusPos = line.find('+', sPos);
                if (plusPos != string::npos)
                    mem += stoi(line.substr(plusPos + 1));

            } else if (lPos != string::npos) {
                int idx = extractValue(line.substr(lPos, line.find(")", lPos) - lPos + 1));
                mem = litAddr[idx];
            } else if (cPos != string::npos) {
                mem = extractValue(line.substr(cPos, line.find(")", cPos) - cPos + 1));
            }

            out << LC << " : "
                << setw(2) << setfill('0') << opcode << " "
                << reg << " "
                << setw(3) << setfill('0') << mem << "\n";

            LC++;
        }
    }

    cout << "✅ Machine code generated in machine_code.txt\n";
    return 0;
}
