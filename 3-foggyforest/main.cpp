#include <iostream>
#include <fstream>
#include <cmath>

using namespace std;

int count_file_chars(char filename[]);
void fill_board(char* board, int w, int h, char filename[]);
int count_squares(char* board, int w, int h);
bool detect_square(char* board, int w, int h, int x, int y, int size);

int main() {
    char filename[] = "input.dat";
    int w = sqrt(count_file_chars(filename));
    int h = w;

    char* board = new char[w * h];
    fill_board(board, w, h, filename);

    int result = count_squares(board, w, h);
    cout << "Number of squares: " << result << endl;


    delete[] board;

    return 0;
}


int count_file_chars(char filename[]) {
    int count = 0;
    ifstream file_in;
    file_in.open(filename);

    if (file_in.fail()) return -1;

    while (!file_in.eof()) {
        char temp;
        file_in >> temp;
        count++;
    }
    return count - 1;
}


void fill_board(char* board, int w, int h, char filename[]) {
    ifstream file_in;
    file_in.open(filename);

    if (file_in.fail()) return;

    for (int i = 0; i < h; i++) {
        for (int j = 0; j < w; j++) {
            file_in >> board[i * w + j];
        }
    }

    file_in.close();

    return;
}

bool detect_square(char* board, int w, int h, int x, int y, int size) {
    if (board[y * w + x] == '#' &&
        board[y * w + x + size - 1] == '#' &&
        board[(y + size - 1) * w + x] == '#' &&
        board[(y + size - 1) * w + x + size - 1] == '#') 
        return true;
    return false;
}

int detect_rotated_squares(char* board, int w, int h, int x, int y, int size) {
    int count = 0;
    for (int rot = 0; rot <= size-2; rot++) {
        if (board[y * w + x + rot] == '#' &&
            board[(y + rot) * w + x + size - 1] == '#' &&
            board[(y + size - 1 - rot) * w + x] == '#' &&
            board[(y + size - 1) * w + x + size - 1 - rot] == '#') 
            count++;
    }
    return count;
}

int count_squares(char* board, int w, int h) {
    int count = 0;
    for (int size = 2; size <= min(w, h); size++) 
        for (int y = 0; y <= h - size; y++) 
            for (int x = 0; x <= w - size; x++) 
                    count += detect_rotated_squares(board, w, h, x, y, size);

    return count;
}
