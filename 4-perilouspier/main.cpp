#include <iostream>
#include <string>
#include <fstream>

using namespace std;

int count_barcodes(string filename);
void get_barcodes(string* barcodes, int lineNum, string filename);
int total_instructions(string* barcodes, int lineNum);
bool is_compatible(const string& barcode, int instr_len);
int instruction_count(const string& barcode);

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

/* AI CODE BECAUSE I WAS GOING CRAZY */

bool is_compatible(const string& barcode, int instr_len) {
    int n = barcode.length();
    for (int offset = 0; offset < instr_len; offset++) {
        char required_char = '?';
        for (int j = offset; j < n; j += instr_len) {
            if (barcode[j] != '?') {
                if (required_char == '?') {
                    required_char = barcode[j];
                } else if (barcode[j] != required_char) {
                    return false;
                }
            }
        }
    }
    return true;
}

int instruction_count(const string& barcode) {
    int n = barcode.length();
    for (int len = 1; len <= n; len++) {
        if (is_compatible(barcode, len)) {
            return len;
        }
    }
    return n;
}
