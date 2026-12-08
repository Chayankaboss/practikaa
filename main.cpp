#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

void bubbleSort(int* arr, int size) {
    for (int i = 0; i < size - 1; ++i) {
        for (int j = 0; j < size - i - 1; ++j) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int main() {

    int manualSize;
    cout << "=== PART 1: MANUAL INPUT ===" << endl;
    cout << "Enter the size of your array: ";
    cin >> manualSize;
 int* userArr = new int[manualSize];

    cout << "Enter the array elements separated by spaces: ";
    for (int i = 0; i < manualSize; ++i) {
        cin >> userArr[i];
    }
     bubbleSort(userArr, manualSize);

    cout << "Manually sorted array: ";
    for (int i = 0; i < manualSize; ++i) {
        cout << userArr[i] << " ";
    }
}

//    cout << "\n\n";
//
//     delete[] userArr;
//   cout << "=== PART 2: RANDOM GENERATION ===" << endl;
//    srand(time(0));
//
//    const int SIZE = 10000;
//    cout << "Creating and sorting a dynamic array of " << SIZE << " elements..." << endl;
//     int* originalArr = new int[SIZE];
//    int* testArr = new int[SIZE];
//    for (int i = 0; i < SIZE; ++i) {
//        originalArr[i] = rand() % 10000;
//        testArr[i] = originalArr[i];
//    }
//      bubbleSort(testArr, SIZE);
//
//    cout << "Done! First 10 elements of the sorted large array: " << endl;
//    for (int i = 0; i < 10; ++i) {
//        cout << testArr[i] << " ";
//    }
//    cout << "..." << endl;
//
//      delete[] originalArr;
//    delete[] testArr;
//
//    return 0;
//}
