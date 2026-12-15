#include <iostream>
#include <string>
#include <fstream>

using namespace std;

int count_barcodes(string filename);
void get_barcodes(string* barcodes, int lineNum, string filename);
int instruction_count(string barcode);
bool compatible_instruction(string instruction, string barcode);
int total_instructions(string* barcodes, int lineNum);
int count_illegible(string instruction); 
int* get_illegibles_pos(string instruction, int count);

string combine(string* barcodes, int lineNum);


int main() {
    string filename = "input.dat";
    int lineNum = count_barcodes(filename);

    string* barcodes = new string[lineNum];
    get_barcodes(barcodes, lineNum, filename);

    string giant_barcode = combine(barcodes, lineNum);

    string testCode = "??bg?v??"; // four
    testCode = "o??v???y"; // 5
    // testCode = "??b?????"; // 1
    //testCode = "???";
    cout << "instruction_count: " << instruction_count(testCode) << endl;

    // int result = total_instructions(barcodes, lineNum);
    // cout << result << endl;

    int result = instruction_count(giant_barcode);
    cout << result << endl;

    delete[] barcodes;

    return 0;
}

int count_barcodes(string filename) {
    int count = 0;
    ifstream file_in;
    file_in.open(filename);

    if (file_in.fail()) return -1;

    while (!file_in.eof()) {
        string temp;
        file_in >> temp;
        count++;
    }
    return count - 1;
}

void get_barcodes(string* barcodes, int lineNum, string filename) {
    ifstream file_in;
    file_in.open(filename);

    if (file_in.fail()) return;

    for (int i = 0; i < lineNum; i++) {
        file_in >> barcodes[i];
    }

    file_in.close();

    return;
}


bool compatible_sequence(string instruction, string barcode) {
    int instr_len = instruction.length();
    for (int j = instr_len; j < barcode.length(); j+=instr_len) {
        string code_section = barcode.substr(j, instr_len);
        for (int i = 0; i < code_section.length(); i++) {
            if (code_section[i] != instruction[i] && code_section[i] != '?') return false;
        }
    }
    return true;
}

bool compatible_instruction_prime(string instruction, string barcode, int illegible_count, int* illegible_poss, int current_illegible) {
    char codes[] = {'r', 'o', 'y', 'g', 'b', 'v'};

    if (current_illegible == 0) {
        return compatible_sequence(instruction, barcode);
    }

    for (int i = 0; i < 6; i++) {
        instruction[illegible_poss[illegible_count-current_illegible]] = codes[i];

        if (compatible_instruction_prime(instruction, barcode, illegible_count, illegible_poss, current_illegible-1)) {
            return true;
        }
    }
    return false;
}


int count_illegible(string instruction) {
    int count = 0;
    for (int i = 0; i < instruction.length(); i++) {
        if (instruction[i] == '?') {
            count++;
        }
    }
    return count;
}

int* get_illegibles_pos(string instruction, int count) {
    int* illegibles = new int[count];
    int index = 0;
    for (int i = 0; i < instruction.length(); i++) {
        if (instruction[i] == '?') {
            illegibles[index] = i;
            index++;
        }
    }
    return illegibles;
}

int instruction_count(string barcode) {
    int count = 1;
    string instruction = "";
    int illegible_count = count_illegible(instruction);
    int* illegible_poss = get_illegibles_pos(instruction, illegible_count);

    for (int i = 0; i < barcode.length(); i++) {
        char newChar = barcode[i];
        instruction += newChar;
        illegible_count = count_illegible(instruction);                   
        illegible_poss = get_illegibles_pos(instruction, illegible_count);

        if (compatible_instruction_prime(instruction, barcode, illegible_count, illegible_poss, illegible_count)) {
            return count;
            delete[] illegible_poss;
        }
        count++;
    }

    return count;
}

int total_instructions(string* barcodes, int lineNum) {
    int total_count = 0;
    for (int i = 0; i < lineNum; i++) {
        total_count += instruction_count(barcodes[i]);
    }

    return total_count;
}

string combine(string* barcodes, int lineNum) {
    string result = "";
    for (int i = 0; i < lineNum; i++) {
        result += barcodes[i];
    }
    return result;
}


