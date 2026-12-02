#include <iostream>
#include <fstream>
#include <cmath>

using namespace std;

struct DataPoint {
    int val;
    int count;
};

struct DataPointArray {
    int size;
    int used;
    DataPoint* raw;
};


void getData(DataPointArray&, char[]);
void removeDataPoint(int, DataPointArray&);
void collapseData(DataPointArray&, int);
int maxCountPos(DataPointArray);
int minCountPos(DataPointArray);
void sortDataByCount(DataPointArray&); // UNUSED


int main() {
    char inputData[] = "input.dat";
    DataPointArray data;
    data.size = 2500;
    data.used = 0; 
    data.raw = new DataPoint[data.size]; 

    getData(data, inputData);
    cout << data.used << endl;
    
    collapseData(data, 0);
    cout << data.used << endl;

    // get values with max count
    int maxIndex1 = maxCountPos(data);
    int max1 = data.raw[maxIndex1].val;
    int count1 = data.raw[maxIndex1].count; 
    removeDataPoint(maxIndex1, data);
    cout << maxIndex1 << "   " << count1 << "   " << max1 << endl;

    int maxIndex2 = maxCountPos(data);
    int max2 = data.raw[maxIndex2].val;
    int count2 = data.raw[maxIndex2].count; 
    removeDataPoint(maxIndex2, data);
    cout << maxIndex2 << "   " << count2 << "   " << max2 << endl;

    int maxIndex3 = maxCountPos(data);
    int max3 = data.raw[maxIndex3].val;
    int count3 = data.raw[maxIndex3].count; 
    removeDataPoint(maxIndex3, data);
    cout << maxIndex3 << "   " << count3 << "   " << max3 << endl;

    // check if other data has same count (answer is NO)
    int maxIndex4 = maxCountPos(data);
    int max4 = data.raw[maxIndex4].val;
    int count4 = data.raw[maxIndex4].count; 
    removeDataPoint(maxIndex4, data);
    cout << maxIndex4 << "   " << count4 << "   " << max4 << endl;

    // get values with min count
    int minIndex1 = minCountPos(data);
    int min1 = data.raw[minIndex1].val;
    int mincount1 = data.raw[minIndex1].count;
    removeDataPoint(minIndex1, data);
    cout << minIndex1 << "   " << mincount1 << "   " << min1 << endl;

    int minIndex2 = minCountPos(data);
    int min2 = data.raw[minIndex2].val;
    int mincount2 = data.raw[minIndex2].count; 
    removeDataPoint(minIndex2, data);
    cout << minIndex2 << "   " << mincount2 << "   " << min2 << endl;

    int minIndex3 = minCountPos(data);
    int min3 = data.raw[minIndex3].val;
    int mincount3 = data.raw[minIndex3].count; 
    removeDataPoint(minIndex3, data);
    cout << minIndex3 << "   " << mincount3 << "   " << min3 << endl;

    // check if other data has same count (answer is NO)
    int minIndex4 = minCountPos(data);
    int min4 = data.raw[minIndex4].val;
    int mincount4 = data.raw[minIndex4].count; 
    removeDataPoint(minIndex4, data);
    cout << minIndex4 << "   " << mincount4 << "   " << min4 << endl;

    cout << "Final result max: " << max1*max2*max3 << endl;
    cout << "Final result min: " << min1*min2*min3 << endl;


    delete[] data.raw;
        
    return 0;
}

void getData(DataPointArray &data, char filename[]) {
    ifstream file_in;
    file_in.open(filename);

    while (!file_in.eof()) {
       file_in >> data.raw[data.used].val;
       data.raw[data.used].count = 1;

       data.used++;
    }
    data.used--;

    file_in.close();

    return;
}

void removeDataPoint(int index, DataPointArray &data) {
    data.raw[index] = data.raw[data.used - 1];
    data.used--;

    return;
}

void collapseData(DataPointArray &data, int index) {
    if (index == data.used) return;

    DataPoint& current = data.raw[index];

    for (int i = index+1; i < data.used; i++) {
        if (data.raw[i].val == current.val) {
            current.count++;
            removeDataPoint(i, data);
            i--; // do not skip moved item
        }
    }

    collapseData(data, index + 1);
}

int maxCountPos(DataPointArray v) {
    int maxIndex = 0;
    for (int i = 0; i < v.used; i++) {
       if (v.raw[i].count > v.raw[maxIndex].count) maxIndex = i; 
    } 
    
    return maxIndex;
}

int minCountPos(DataPointArray v) {
    int minIndex = 0;
    for (int i = 0; i < v.used; i++) {
       if (v.raw[i].count < v.raw[minIndex].count) minIndex = i; 
    } 
    
    return minIndex;
}

/* IMPLEMENTATION IDEA
 * - save data in array
 * - find occurrances of same element and remove them while increasing counter
 * - sort array by count
 * - get three biggest elements and multiply them
 * */
