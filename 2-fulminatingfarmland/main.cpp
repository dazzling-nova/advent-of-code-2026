#include <iostream>
#include <fstream>
#include <cmath>

using namespace std;

struct CharArray {
    int size;
    int used;
    char* raw;
};

void getInstructions(CharArray&, char[]);
void programToNumbers(CharArray&);
void selectionSort(CharArray&, int, int);
void selectionRevSort(CharArray&, int, int);
void swap(int&, int&);
int findMinIn(CharArray, int, int);
int findMaxIn(CharArray, int, int);
int walkedDistance(CharArray, int, int);
int countOccurrances(CharArray, int);

int main() {
    char inputData[] = "input.dat";

    CharArray instructions;
    instructions.size = 2000;
    instructions.used = 0;
    instructions.raw = new char[instructions.size];

    getInstructions(instructions, inputData);
    programToNumbers(instructions);

    int result = walkedDistance(instructions, 0, instructions.used);
    cout << "Total walked distance: " << result << endl;

    selectionRevSort(instructions, 0, instructions.used);
    int redCount = countOccurrances(instructions, 1);
    int endIndex = instructions.used - redCount;
    int maxDistance = walkedDistance(instructions, 0, endIndex) + 6*redCount;
    cout << "Maximum walked distance: " << maxDistance << endl;

    delete[] instructions.raw;

    return 0;
}


void getInstructions(CharArray &data, char filename[]) {
    ifstream file_in;
    file_in.open(filename);

    while (!file_in.eof()) {
       file_in >> data.raw[data.used];
       data.used++;
    }
    data.used--;

    file_in.close();

    return;
}


void programToNumbers(CharArray &program) {
    char* numbers = new char[program.used];

    for (int i = 0; i < program.used; i++) {
        switch (program.raw[i]) {
            case 'r':
                numbers[i] = 1;
                break;
            case 'o':
                numbers[i] = 2;
                break;
            case 'y':
                numbers[i] = 3;
                break;
            case 'g':
                numbers[i] = 4;
                break;
            case 'b':
                numbers[i] = 5;
                break;
            case 'v':
                numbers[i] = 6;
                break;
        }
    }

    delete[] program.raw;
    program.raw = numbers;
    return;
}

void swap(int &a, int &b) {
    int temp = a;
    a = b;
    b = temp;
    return;
}

int findMinIn(CharArray v, int start, int end) {
    int minIndex = 0;
    for (int i = start; i < end; i++) {
        if (v.raw[i] < v.raw[minIndex]) minIndex = i;
    }
    return minIndex;
}

int findMaxIn(CharArray v, int start, int end) {
    int maxIndex = 0;
    for (int i = start; i < end; i++) {
        if (v.raw[i] > v.raw[maxIndex]) maxIndex = i;
    }
    return maxIndex;
}


void selectionSort(CharArray &data, int start, int end) {
    int minIndex;
    for (int i = start; i < end; i++) {
        minIndex = findMinIn(data, i, end);
        swap(data.raw[i], data.raw[minIndex]);
    }
    return;
}

void selectionRevSort(CharArray &data, int start, int end) {
    int maxIndex;
    for (int i = start; i < end; i++) {
        maxIndex= findMaxIn(data, i, end);
        swap(data.raw[i], data.raw[maxIndex]);
    }
    return;
}


int walkedDistance(CharArray program, int start, int end) {
    int count = 0;
    
    int current = 1;
    int next;

    for (int i = start; i < end; i++) {
        next = (int)program.raw[i];
        count += (next == current) ? 6 : (next - (current-6)) % 6;

        current = next;
    }

    return count;
}

int countOccurrances(CharArray program, int key) {
    int count = 0;
    for (int i = 0; i < program.used; i++) {
        if (program.raw[i] == key) count++;
    }
    return count;
}

/* IMPLEMENTATION IDEA
 * - get instructions in array
 * - calculate and sum all distances between colors
 * */
