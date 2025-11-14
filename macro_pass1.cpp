#include <bits/stdc++.h>
using namespace std;

// -------------------- STRUCTURES --------------------
struct MNT
{
    string name;
    int mdtIndex;
    int kpdtIndex;
    int posCount;
    int keyCount;
};

struct KPDTAB
{
    string param;
    string defValue;
};

// -------------------- GLOBAL TABLES --------------------
vector<MNT> MNTTAB;
vector<string> MDT;
vector<string> PNTAB;
vector<KPDTAB> KPDTAB_TAB;
map<string, int> PNTAB_Index;

int MDT_ptr = 0, KPDT_ptr = 0;

// -------------------- HELPER FUNCTIONS --------------------

// Process parameters in macro prototype (e.g., &A, &B=REG)
void processParams(string paramLine, MNT &mnt)
{
    stringstream ss(paramLine);
    string token;

    while (getline(ss, token, ','))
    {
        if (token.empty())
            continue;
        while(!token.empty() && isspace(token.front())){
            token.erase(token.begin());
        }
        int eq = token.find('=');
        string pname, pval = "-";

        if (eq != -1)
        {
            pname = token.substr(0, eq);
            pval = token.substr(eq + 1);
        }
        else
            pname = token;

        if (pname[0] == '&')
            pname = pname.substr(1);
        cout << "pname " << pname << " " << pval << endl;

        PNTAB.push_back(pname);
        PNTAB_Index[pname] = PNTAB.size();

        if (eq != -1)
        {
            KPDTAB_TAB.push_back({pname, pval});
            mnt.keyCount++;
            KPDT_ptr++;
        }
        else
        {
            mnt.posCount++;
        }
    }
}

// Replace parameters (&A, &B, etc.) with (P,index)
string replaceParams(string line)
{
    for (auto &x : PNTAB_Index)
    {
        string search = "&" + x.first;
        size_t pos = line.find(search);

        while (pos != string::npos)
        {
            string rep = "(P," + to_string(x.second) + ")";
            line.replace(pos, search.size(), rep);
            pos = line.find(search, pos + rep.size());
        }
    }
    return line;
}

// -------------------- MAIN LOGIC: PASS 1 --------------------
void pass1(string filename)
{
    ifstream fin(filename);
    ofstream fout("intermediate.txt");
    ofstream mntFile("mnt.txt");
    ofstream mdtFile("mdt.txt");
    ofstream kpdtFile("kpdt.txt");
    ofstream pntabFile("pntab.txt");

    if (!fin)
    {
        cout << "❌ Source file not found!\n";
        return;
    }

    string line;
    bool insideMacro = false;
    MNT current;

    while (getline(fin, line))
    {
        // If new macro starts
        if (line == "MACRO")
        {
            insideMacro = true;
            PNTAB.clear();
            PNTAB_Index.clear();
            continue;
        }

        if (insideMacro)
        {
            // First line → Macro name and parameters
            if (current.name.empty())
            {
                stringstream ss(line);
                string macroName;
                ss >> macroName;

                string params;
               getline(ss,params);
                while(!params.empty() && isspace(params.front())){
                    params.erase(params.begin());
                }

                current.name = macroName;
                current.mdtIndex = MDT_ptr;
                current.kpdtIndex = KPDT_ptr;
                current.posCount = 0;
                current.keyCount = 0;

                if (!params.empty())
                    processParams(params, current);
                continue;
            }

            // End of macro definition

            if (line == "MEND")
            {
                MDT.push_back("MEND");
                MDT_ptr++;
                MNTTAB.push_back(current);
                current = MNT();
                insideMacro = false;
                // write PNTAB for this macro
for(int i=0; i<PNTAB.size(); i++)
    pntabFile << i+1 << "\t" << PNTAB[i] << "\n";

    //  for (int i = 0; i < PNTAB.size(); i++)
    //     pntabFile << i + 1 << "\t" << PNTAB[i] << "\n";
    // PNTAB.clear();

                continue;
            }

            // Normal line inside macro
            string processed = replaceParams(line);
            MDT.push_back(processed);
            MDT_ptr++;
        }
        else
        {
            fout << line << "\n";
        }
    }

    // -------------------- WRITE TABLES --------------------

    // MNT
    mntFile << "MNT Table\n";
    mntFile << "Macro\tMDT_Index\tKPDT_Index\t#PP\t#KP\n";
    for (auto &m : MNTTAB)
        mntFile << m.name << "\t" << m.mdtIndex << "\t" << m.kpdtIndex
                << "\t" << m.posCount << "\t" << m.keyCount << "\n";

    // MDT
    mdtFile << "MDT Table\n";
    for (int i = 0; i < MDT.size(); i++)
        mdtFile << i << "\t" << MDT[i] << "\n";

    // KPDT
    kpdtFile << "KPDTAB Table\n";
    for (int i = 0; i < KPDTAB_TAB.size(); i++)
        kpdtFile << i << "\t" << KPDTAB_TAB[i].param << "=" << KPDTAB_TAB[i].defValue << "\n";

    // PNTAB
    pntabFile << "PNTAB Table\n";
    for (int i = 0; i < PNTAB.size(); i++)
        pntabFile << i + 1 << "\t" << PNTAB[i] << "\n";

    cout << "✅ Pass 1 completed successfully.\n";
    cout << "Generated files:\n";
    cout << "  → intermediate.txt\n";
    cout << "  → mnt.txt\n";
    cout << "  → mdt.txt\n";
    cout << "  → kpdt.txt\n";
    cout << "  → pntab.txt\n";
}

// -------------------- DRIVER FUNCTION --------------------
int main()
{
    pass1("macro_input.asm");
    return 0;
}

