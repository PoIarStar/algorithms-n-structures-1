#include <iostream>
#include <chrono>

using std::swap;
using std::rand;

using std::chrono::steady_clock;

using std::cout;
using std::endl;


void bubble_sort(int arr[], int len) {
    bool swapped = true;
    while (swapped) {
        swapped = false;
        for (int i = 0; i < len - 1; i++) {
            if (arr[i] > arr[i + 1]) {
                swap(arr[i], arr[i + 1]);
                swapped = true;
            }
        }
    }
}


int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;

    for (int j = low; j < high; ++j) {
        if (arr[j] < pivot) {
            swap(arr[++i], arr[j]);
        }
    }
    swap(arr[i + 1], arr[high]);
    return i + 1;
}

void quick_sort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quick_sort(arr, low, pi - 1);
        quick_sort(arr, pi + 1, high);
    }
}

int linear_search(int arr[], int len, int value) {
    int index = -1;
    bool is_not_found = true;
    while (index < len && is_not_found) 
        if (arr[++index] == value)
            is_not_found = false;
    if (index >= len)
        index = -1;
    return index;
}


int binary_search(int arr[], int len, int value) {
    int left = 0;
    int right = len - 1;
    bool is_not_found = true;
    int index;

    while (left <= right && is_not_found) {
        index = left + (right - left) / 2;

        if (arr[index] == value) {
            is_not_found = false;
        }
        else if (arr[index] < value) {
            left = index + 1;
        }
        else {
            right = index - 1;
        }
    }
    if (is_not_found)
        index = -1;
    return index;
}



int random() {
    return rand() % 1000000;
}

void fillRandom(int arr[], int len) {
    for (int i = 0; i < len; i++)
        arr[i] = random();
}



int dur(int(*search)(int[], int, int), int arr[], int len, int value) {
    steady_clock::time_point start = steady_clock::now();
    search(arr, len, value);
    steady_clock::time_point end = steady_clock::now();
    return (end - start).count();
}

int dur(void(*sort)(int[], int, int), int arr[], int len) {
    steady_clock::time_point start = steady_clock::now();
    sort(arr, 0, len - 1);
    steady_clock::time_point end = steady_clock::now();
    return (end - start).count();
}

int dur(void(*sort)(int[], int), int arr[], int len) {
    steady_clock::time_point start = steady_clock::now();
    sort(arr, len);
    steady_clock::time_point end = steady_clock::now();
    return (end - start).count();
}


int main()
{
    int* arr, len, bubble, quick, linear, binary;
    cout << "bubble\tquick\tlinear\tbinary\n";
    for (int i = 3; i <= 16; i++) {
        bubble = quick = linear = binary = 0;
        for (int j = 0; j < 10; j++) {
            len = pow(2, i);
            arr = new (int[len]);

            fillRandom(arr, len);
            bubble += dur(bubble_sort, arr, len);

            fillRandom(arr, len);
            linear += dur(linear_search, arr, len, random());
            quick += dur(quick_sort, arr, len);
            binary += dur(binary_search, arr, len, random());
        }
        cout << bubble / 10 << "\t" << quick / 10 << "\t" << linear / 10 << "\t" << binary / 10 << "\n";
        delete[] arr;
    }
}
