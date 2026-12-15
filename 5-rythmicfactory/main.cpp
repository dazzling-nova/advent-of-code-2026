#include <iostream>
#include <fstream>
#include <cmath>
#include <string>

using namespace std;

int count_commands(char filename[]);
string* get_commands(int count, char filename[]);
string get_command(char filename[]);
void instructions_from_commands(int* instructions, string* commands, int count);

void applyCommand(string command, int &display);
void removeDuplicates(int* instructions, int &count, int start);
int sum(int *ints, int count);
bool isIn(int element, int* array, int size);
void resize(int* array, int &size);
int computeAllInstructions(int *instructions, string* commands, int commandCount);
int getCmdOutput(string command, int display);

int main() {
    char filename[] = "input.dat";

    int count = count_commands(filename);
    string* commands = get_commands(count, filename);

    int combination_count = count + pow(count,2) + pow(count,3);
    int* instructions = new int[combination_count];
    instructions_from_commands(instructions, commands, count);

    removeDuplicates(instructions, combination_count, 0);


    int result = sum(instructions, combination_count);

    cout << "Result part 1: " << result << endl;

    // PART 2

    int maxInstructionCount = 10000;
    int instructionCount = 0;
    instructions = new int[maxInstructionCount];

    instructionCount = computeAllInstructions(instructions, commands, count);
    cout << "instructionCount: " << instructionCount << endl;


    delete[] commands;
    delete[] instructions;

    return 0;
}


int count_commands(char filename[]) {
    int count = 0;
    ifstream file_in;
    file_in.open(filename);

    if (file_in.fail()) return -1;

    while (!file_in.eof()) {
        char temp;
        file_in >> temp;
        if (temp == '[')
            count++;
    }
    return count;
}

string* get_commands(int count, char filename[]) {
    string* commands = new string[count];

    ifstream file_in;
    file_in.open(filename);

    for (int i = 0; i < count; i++) {
        string command = "";

        char temp;
        file_in >> temp;
        while (temp != ']'){
            command += temp;
            file_in >> temp;
        }

        commands[i] = command;
    }

    return commands;
}



void instructions_from_commands(int* instructions, string* commands, int count) {
    int display = 0;
    int instructionIndex = 0;

    for (int i = 0; i < count; i++) {
        applyCommand(commands[i], display);
        instructions[instructionIndex] = display;
        instructionIndex++;
        display = 0;
    }

    for (int i = 0; i < count; i++) {
        for (int j = 0; j < count; j++) {
            applyCommand(commands[i], display);
            applyCommand(commands[j], display);
            instructions[instructionIndex] = display;
            instructionIndex++;
            display = 0;
        }
    }

    for (int i = 0; i < count; i++) {
        for (int j = 0; j < count; j++) {
            for (int k = 0; k < count; k++) {
                applyCommand(commands[i], display);
                applyCommand(commands[j], display);
                applyCommand(commands[k], display);
                instructions[instructionIndex] = display;
                instructionIndex++;
                display = 0;
            }
        }
    }
    return;
}




int getCmdOutput(string command, int display) {
    int newNumber;
    switch (command[1]) {
        case '*': {
            newNumber = display * (command[2] - '0');
            if (newNumber <= 9999) return newNumber;
            return -1;
        }
        case '/':
            return display / (command[2] - '0');
        case 'o': {
            int m = 0;
            int newNumber = 0;
            while (pow(8, m) <= display) {
                m++;
            }
            
            for (int i = 1; i <= m; i++) {
                newNumber += (display/ (int)pow(8, m-i)) * pow(10, m-i);
                display -= (display / (int)pow(8,m-i)) * pow(8,m-i);
            }

            if (newNumber <= 9999) return newNumber;
            return -1;
        }
        case 'b':
            return display / 10;
        default:
            switch (command[2]) {
                case '-': {
                    if (display == 0 && command[1] - '0' == 0) {
                        return command[4] - '0';
                    }
                    int m = 0;
                    int newNumber = 0;
                    while (pow(10, m) <= display) {
                        m++;
                    }
                    int* displayDigits = new int[m];
                    for (int i = 1; i <= m; i++) {
                        int currentDigit = display / (int)pow(10, m-i); 
                        if (currentDigit == command[1] - '0') {
                            displayDigits[i-1] = command[4] - '0';
                        }
                        else {
                            displayDigits[i-1] = currentDigit;
                        }
                        display -= currentDigit * (int)pow(10, m-i);
                        newNumber += displayDigits[i-1] * (int)pow(10, m-i);
                    }
                    return newNumber;
                }
                default:
                    int newNumber = display * 10 + (command[1] - '0');
                    if (newNumber <= 9999) return newNumber;
                    return -1;
            }
    }

}

void applyCommand(string command, int &display) {
    switch (command[1]) {
        case '*': {
            int newNumber = display * (command[2] - '0');
            if (newNumber <= 9999) display = newNumber;
            return;
        }
        case '/':
            display /= (command[2] - '0');
            return;
        case 'o': {
            int m = 0;
            int newNumber = 0;
            while (pow(8, m) <= display) {
                m++;
            }
            
            for (int i = 1; i <= m; i++) {
                newNumber += (display/ (int)pow(8, m-i)) * pow(10, m-i);
                display -= (display / (int)pow(8,m-i)) * pow(8,m-i);
            }

            if (newNumber <= 9999) display = newNumber;
            return;
        }
        case 'b':
            display /= 10;
            return;
        default:
            switch (command[2]) {
                case '-': {
                    if (display == 0 && command[1] - '0' == 0) {
                        display = command[4] - '0';
                        return;
                    }
                    int m = 0;
                    int newNumber = 0;
                    while (pow(10, m) <= display) {
                        m++;
                    }
                    int* displayDigits = new int[m];
                    for (int i = 1; i <= m; i++) {
                        int currentDigit = display / (int)pow(10, m-i); 
                        if (currentDigit == command[1] - '0') {
                            displayDigits[i-1] = command[4] - '0';
                        }
                        else {
                            displayDigits[i-1] = currentDigit;
                        }
                        display -= currentDigit * (int)pow(10, m-i);
                        newNumber += displayDigits[i-1] * (int)pow(10, m-i);
                    }
                    display = newNumber;
                    return;
                }
                default:
                    int newNumber = display * 10 + (command[1] - '0');
                    if (newNumber <= 9999) display = newNumber;
                    return;
            }
    }

}

void removeDuplicates(int* instructions, int &count, int start) {
    if (start >= count-1) return;

    int currentInstruction = instructions[start];
    for (int i = start+1; i < count; i++) {
        if (instructions[i] == currentInstruction) {
            instructions[i] = instructions[count-1];
            count--;
            i--;
        }
    }

    removeDuplicates(instructions, count, start+1);
}

int sum(int *ints, int count) {
    int accu = 0;
    for (int i = 0; i < count; i++) {
        accu += ints[i];
    }
    return accu;
}


bool isIn(int element, int* array, int size) {
    for (int i = 0; i < size; i++) {
        if (array[i] == element) {
            return false;
        }
    }
    return true;
}

void resize(int* array, int &size) {
    int *newArray = new int[size * 2];
    for (int i = 0; i < size; i++) {
        newArray[i] = array[i];
    }
    size *= 2;
    
    delete[] array;
    return;
}


int computeAllInstructions(int *instructions, string* commands, int commandCount) {
    bool shouldContinue = true;
    instructions[0] = 0;
    int instructionCount = 1;
    int currDisplay = 0;
    while (shouldContinue) {
        shouldContinue = false;
        for (int i = 0; i < instructionCount; i++) {
            currDisplay = getCmdOutput(commands[i], instructions[i]);
            if (currDisplay == -1) continue;
            if (!isIn(currDisplay, instructions, instructionCount)) {
                instructions[instructionCount] = currDisplay;
                instructionCount++;
                shouldContinue = true;
            }
            if (instructionCount >= 9999) {
                shouldContinue = false;
            }
        }
    }
    return instructionCount;
}
