#include <bits/stdc++.h>
using namespace std;

// --- Your Data Structures (Unchanged) ---
struct MNTEntry {
    string name;
    int pp, kp, mdtp, kpdptr, pntabptr;
};

vector<MNTEntry> MNT;
vector<string> MDT;
vector<pair<string,string>> KPDTAB;
vector<string> PNTAB;



// --- Your loadTables Function (Unchanged, it's correct) ---
void loadTables() {
    // Load MNT
    ifstream f1("mnt.txt");
    string header; getline(f1, header);
    string name; int pp, kp, mdtp, kpdptr, pntabptr;
    while(f1 >> name >> pp >> kp >> mdtp >> kpdptr >> pntabptr) {
        MNT.push_back({name, pp, kp, mdtp, kpdptr, pntabptr});
    }
    f1.close();

    string line;

    // Load PNTAB
    ifstream f2("pntab.txt");
    int idx; string param;
    getline(f2 , line);
    while(f2 >> idx >> param) {
        PNTAB.push_back(param);
    }
    f2.close();

    // Load KPDTAB
    ifstream f3("kpdtab.txt");
    string defval;
    getline(f3,line);
    while(f3 >> idx >> param >> defval) {
        KPDTAB.push_back({param, defval});
    }
    f3.close();
    
    // Load MDT
    ifstream f4("mdt.txt");
    // Skip header line from file (if any)
    while(getline(f4, line)) {
        MDT.push_back(line);
    }
    f4.close();
}

// --- Your findMacro Function (Unchanged, it's correct) ---
int findMacro(string name) {
    for(int i = 0; i < (int)MNT.size(); i++) {
        if(MNT[i].name == name) return i;
    }
    return -1;
}



// --- Your expandMacro Function (Modified to write to file) ---
// This is your excellent core logic, just changed cout to fout
void expandMacro(int mntIdx, vector<string>& callArgs, ofstream& fout) {
    MNTEntry& entry = MNT[mntIdx];
    
    // Build APTAB (Actual Parameter Table)
    map<string, string> APTAB;

    // 1. Fill default keyword parameters
    for(int i = 0; i < entry.kp; i++) {
        string paramName = KPDTAB[entry.kpdptr - 1 + i].first;
        string paramVal  = KPDTAB[entry.kpdptr - 1 + i].second;
        APTAB[paramName] = paramVal;
    }

    // 2. Fill positional parameters
    for(int i = 0; i < entry.pp; i++) {
        string paramName = PNTAB[entry.pntabptr - 1 + i];
        if (i < (int)callArgs.size() && callArgs[i].find('=') == string::npos) {
            APTAB[paramName] = callArgs[i];
        }
    }

    // 3. Overwrite with keyword arguments
    for(auto &arg : callArgs) {
        size_t eq = arg.find('=');
        if(eq != string::npos) {
            string key = arg.substr(0, eq);
            string val = arg.substr(eq + 1);
            APTAB[key] = val;
        }
    }

    // 4. Build finalAPTAB for #1, #2 substitution
    vector<string> finalAPTAB(entry.pp + entry.kp);
    for(int i = 0; i < (entry.pp + entry.kp); i++) {
        string paramName = PNTAB[entry.pntabptr - 1 + i];
        finalAPTAB[i] = APTAB[paramName];
    }

    // 5. Expand macro body (NO nested macros)
    int mdtIdx = entry.mdtp - 1;
    while(mdtIdx < (int)MDT.size() && MDT[mdtIdx].find("MEND") == string::npos) {
        string line = MDT[mdtIdx];
        stringstream ss(line);
        string token;
        vector<string> tokens;

        while(ss >> token) {
            if(token[0] == '#') {
                int paramIdx = stoi(token.substr(1)) - 1;
                tokens.push_back(finalAPTAB[paramIdx]);
            } else {
                tokens.push_back(token);
            }
        }

        if(!tokens.empty()) {
            for(int i = 0; i < (int)tokens.size(); i++) {
                fout << tokens[i];
                if(i < (int)tokens.size() - 1) fout << " ";
            }
            fout << "\n";
        }
        mdtIdx++;
    }
}

// --- MAIN FUNCTION (Rewritten for Pass 2) ---
int main() {
    loadTables();
    
    // Pass 2 reads from ic.txt, NOT input.asm
    ifstream fin("ic.txt");
    if(!fin) {
        cerr << "Error: Could not open ic.txt" << endl;
        return 1;
    }
    
    // Pass 2 writes to the final expanded file
    ofstream fout("expanded.asm");
    if(!fout) {
        cerr << "Error: Could not create expanded.asm" << endl;
        return 1;
    }

    cout << "=== EXPANDING CODE ===" << endl;
    
    string line;
    while(getline(fin, line)) {
        cout<<line<<endl;
        stringstream ss(line);
        string first; ss >> first;
        
        int mntIdx = findMacro(first);
        
        if(mntIdx != -1) {
            // This is a macro call.
            // Collect arguments
            vector<string> args;
            string token;
            while(ss >> token) {
                // Clean up commas if they exist

                if(token.back() == ',') token.pop_back();
                args.push_back(token);
            }
            // Expand it
            expandMacro(mntIdx, args, fout);
        } else {
            // This is a regular instruction, just write it out.
            fout << line << "\n";
        }
    }
    


    fin.close();
    fout.close();
    
    cout << "Pass 2 complete. Output in expanded.asm" << endl;
    
    return 0;
}

