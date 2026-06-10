#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <unordered_map>
#include <cctype>

using namespace std;

// ---------------- TOKEN ----------------
struct Token {
    string type;
    string value;
};

// ---------------- MATERIAL ----------------
struct Material {
    string name;
    unordered_map<string, string> properties;
};

struct MaterialDef {
    string name;
    string type;
    int strength;
    int density;
};

// ---------------- SAFE STOI ----------------
int safe_stoi(string val) {
    try {
        return stoi(val);
    } catch (...) {
        cout << "[ORION ERROR] Invalid integer: " << val << endl;
        return 0;
    }
}

// 🔥 CLEAN NUMBER
string cleanNumber(string raw) {
    string out = "";
    for (char c : raw) {
        if (isdigit(c) || c == '-') out += c;
    }
    return out;
}

// ---------------- LEXER ----------------
vector<Token> lexer(string code) {
    vector<Token> tokens;
    string temp = "";
    bool inString = false;

    for (int i = 0; i < code.size(); i++) {
        char c = code[i];

        if (c == '"') {
            if (inString) {
                tokens.push_back({"STRING", temp});
                temp = "";
                inString = false;
            } else {
                inString = true;
            }
            continue;
        }

        if (inString) {
            temp += c;
            continue;
        }

        if (c == '>' && i + 1 < code.size() && code[i + 1] == '>') {
            if (!temp.empty()) {
                tokens.push_back({"IDENT", temp});
                temp = "";
            }
            tokens.push_back({"ASSIGN", ""});
            i++;
            continue;
        }

        if (c == '>') {
            if (!temp.empty()) {
                tokens.push_back({"IDENT", temp});
                temp = "";
            }
            tokens.push_back({"GT", ""});
            continue;
        }

        if (c == ':') {
            if (!temp.empty()) {
                tokens.push_back({"IDENT", temp});
                temp = "";
            }
            tokens.push_back({"COLON", ""});
            continue;
        }

        if (c == ' ' || c == '\n' || c == '\t') {
            if (!temp.empty()) {

                if (temp == "init") tokens.push_back({"INIT", ""});
                else if (temp == "alert") tokens.push_back({"ALERT", ""});
                else if (temp == "if") tokens.push_back({"IF", ""});

                else if (temp.find("{int(") == 0 && temp.find(")}") != string::npos) {
                    int start = temp.find("{int(") + 5;
                    int end = temp.find(")}");
                    string raw = temp.substr(start, end - start);
                    tokens.push_back({"INT", cleanNumber(raw)});
                }

                else tokens.push_back({"IDENT", temp});

                temp = "";
            }
        } else {
            temp += c;
        }
    }

    if (!temp.empty()) {
        if (temp.find("{int(") == 0 && temp.find(")}") != string::npos) {
            int start = temp.find("{int(") + 5;
            int end = temp.find(")}");
            string raw = temp.substr(start, end - start);
            tokens.push_back({"INT", cleanNumber(raw)});
        } else {
            tokens.push_back({"IDENT", temp});
        }
    }

    return tokens;
}

// ---------------- EXECUTION ----------------
void execute(vector<Token> tokens) {

    unordered_map<string, int> memory;
    unordered_map<string, Material> materialSTD;

    // 🔥 YOUR FULL LIBRARY (RESTORED)
    vector<MaterialDef> materialList = {

        {"wood","natural",4,5},{"hardwood","natural",6,6},{"softwood","natural",3,4},
        {"stone","natural",7,8},{"granite","natural",8,9},{"marble","natural",6,7},
        {"limestone","natural",5,7},{"basalt","natural",8,9},
        {"clay","natural",3,4},{"mud","natural",2,3},
        {"sand","natural",2,3},{"gravel","natural",3,4},
        {"soil","natural",2,3},{"peat","natural",2,3},

        {"iron","metal",7,8},{"cast_iron","metal",8,8},{"wrought_iron","metal",7,7},
        {"steel","metal",9,8},{"stainless_steel","metal",9,8},{"tool_steel","metal",10,8},
        {"aluminum","metal",6,3},{"aluminum_alloy","metal",7,3},
        {"copper","metal",7,9},{"brass","metal",6,8},{"bronze","metal",7,8},
        {"titanium","metal",10,6},{"magnesium","metal",5,2},
        {"zinc","metal",5,7},{"nickel","metal",6,8},
        {"cobalt","metal",7,8},{"chromium","metal",8,7},
        {"superalloy","metal",10,9},

        {"polyethylene","polymer",2,2},{"HDPE","polymer",3,2},{"LDPE","polymer",2,2},
        {"polypropylene","polymer",3,2},{"PVC","polymer",3,3},
        {"polystyrene","polymer",2,2},{"polycarbonate","polymer",5,3},
        {"nylon","polymer",6,3},{"teflon","polymer",4,3},
        {"acrylic","polymer",4,3},{"ABS","polymer",4,3},

        {"glass","ceramic",3,6},{"tempered_glass","ceramic",5,6},
        {"borosilicate","ceramic",6,6},{"ceramic","ceramic",6,7},
        {"advanced_ceramic","ceramic",8,7},{"porcelain","ceramic",5,6},
        {"brick","ceramic",6,7},{"refractory","ceramic",9,8},

        {"concrete","composite",7,8},{"reinforced_concrete","composite",9,9},
        {"carbon_fiber","composite",10,5},{"fiberglass","composite",6,5},
        {"kevlar","composite",9,4},{"laminated_composite","composite",8,6},

        {"silicon","electronic",5,5},{"semiconductor","electronic",6,5},
        {"graphene","electronic",10,2},{"conductor","electronic",7,7},
        {"insulator","electronic",2,4},{"dielectric","electronic",3,4},
        {"superconductor","electronic",10,5},

        {"water","fluid",1,1},{"distilled_water","fluid",1,1},
        {"oil","fluid",2,2},{"lubricant","fluid",2,2},
        {"gas","fluid",0,0},{"air","fluid",0,0},
        {"rubber","soft",5,3},{"elastomer","soft",6,3},
        {"gel","soft",2,2},{"foam","soft",1,1},

        {"aerogel","advanced",1,0},{"plasma","advanced",10,0},
        {"nanomaterial","advanced",9,2},{"metamaterial","advanced",10,3},
        {"smart_material","advanced",8,4},{"shape_memory_alloy","advanced",9,5}
    };

    for (auto &m : materialList) {
        Material mat;
        mat.name = m.name;
        mat.properties["type"] = m.type;
        mat.properties["strength"] = to_string(m.strength);
        mat.properties["density"] = to_string(m.density);
        materialSTD[m.name] = mat;
    }

    // EXECUTION LOOP
    for (int i = 0; i < tokens.size(); i++) {

        if (tokens[i].type == "INIT") {
            string var = tokens[i + 1].value;

            if (tokens[i + 3].type == "INT") {
                int value = safe_stoi(cleanNumber(tokens[i + 3].value));
                memory[var] = value;
            } else {
                cout << "[ORION ERROR] Expected INT in init\n";
            }
        }

        if (tokens[i].type == "ALERT") {
            string name = tokens[i + 1].value;

            if (memory.find(name) != memory.end()) {
                cout << memory[name] << endl;
            }
            else if (materialSTD.find(name) != materialSTD.end()) {

                cout << "Material: " << name << endl;
                for (auto &p : materialSTD[name].properties) {
                    cout << p.first << " = " << p.second << endl;
                }
            }
            else if (tokens[i + 1].type == "STRING") {
                cout << tokens[i + 1].value << endl;
            }
            else {
                cout << name << endl;
            }
        }

        if (tokens[i].type == "IF") {

    int j = i + 1;

    if (j >= tokens.size() || tokens[j].type != "IDENT") {
        cout << "[ORION ERROR] Invalid IF syntax\n";
        continue;
    }

    string var = tokens[j].value;
    j++;

    if (j >= tokens.size() || tokens[j].type != "GT") {
        cout << "[ORION ERROR] Missing '>' in IF\n";
        continue;
    }
    j++;

    int val;

    if (tokens[j].type == "INT") {
        val = safe_stoi(cleanNumber(tokens[j].value));
    }
    else if (tokens[j].type == "IDENT" && tokens[j].value.find("{int(") == 0) {

        int start = tokens[j].value.find("{int(") + 5;
        int end = tokens[j].value.find(")}");

        string raw = tokens[j].value.substr(start, end - start);
        val = safe_stoi(cleanNumber(raw));
    }
    else {
        cout << "[ORION ERROR] Invalid IF comparison\n";
        continue;
    }

    j++;

    if (j < tokens.size() && tokens[j].type == "COLON") {
        j++;
    }

    if (j < tokens.size() && tokens[j].type == "ALERT") {

        j++;

        if (memory[var] > val) {

            if (tokens[j].type == "STRING") {
                cout << tokens[j].value << endl;
            } else {
                string out = tokens[j].value;

                if (memory.find(out) != memory.end())
                    cout << memory[out] << endl;
                else
                    cout << out << endl;
            }
        }

        i = j;
    }
}

    

    // 🔹 get variable
    if (j >= tokens.size() || tokens[j].type != "IDENT") {
        cout << "[ORION ERROR] Invalid IF syntax\n";
        continue;
    }
    string var = tokens[j].value;
    j++;

    // 🔹 expect >
    if (j >= tokens.size() || tokens[j].type != "GT") {
        cout << "[ORION ERROR] Missing '>' in IF\n";
        continue;
    }
    j++;

    // 🔹 expect INT
    if (j >= tokens.size() || tokens[j].type != "INT") {
        cout << "[ORION ERROR] Invalid IF comparison\n";
        continue;
    }

    int val = safe_stoi(cleanNumber(tokens[j].value));
    j++;

    // 🔹 skip optional colon
    if (j < tokens.size() && tokens[j].type == "COLON") {
        j++;
    }

    // 🔹 expect ALERT
    if (j < tokens.size() && tokens[j].type == "ALERT") {

        j++;

        if (j >= tokens.size()) {
            cout << "[ORION ERROR] Incomplete IF body\n";
            continue;
        }

        if (memory[var] > val) {

            if (tokens[j].type == "STRING") {
                cout << tokens[j].value << endl;
            } else {
                string out = tokens[j].value;

                if (memory.find(out) != memory.end())
                    cout << memory[out] << endl;
                else
                    cout << out << endl;
            }
        }

        i = j; // 🔥 move pointer forward correctly
    }
}
                
            
        
    


// ---------------- MAIN ----------------
int main() {

    ifstream file("test.orn");

    if (!file) {
        cout << "Error opening file\n";
        return 1;
    }

    stringstream buffer;
    buffer << file.rdbuf();
    string code = buffer.str();

    vector<Token> tokens = lexer(code);

    cout << "=== ORION EXECUTION ===\n";

    execute(tokens);

    return 0;
}