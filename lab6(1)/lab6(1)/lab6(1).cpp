#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <chrono>

using namespace std;

int main() {
    setlocale(LC_ALL, "");

    vector<int> arr;

    for (int i = 1; i <= 25; i++) {
        arr.push_back(i); arr.push_back(i);
    }
    for (int i = 26; i <= 37; i++) {
        arr.push_back(i); arr.push_back(i); arr.push_back(i); arr.push_back(i);
    }
    int target_value = 99;
    arr.push_back(target_value); arr.push_back(target_value); arr.push_back(target_value);

    unsigned seed = chrono::system_clock::now().time_since_epoch().count();
    shuffle(arr.begin(), arr.end(), default_random_engine(seed));

    cout << "Масив зi 101 елемента успiшно згенеровано та перемiшано." << endl;

    sort(arr.begin(), arr.end());

    int found_element = -1;
    int current_count = 1;

    for (size_t i = 1; i < arr.size(); i++) {
        if (arr[i] == arr[i - 1]) {
            current_count++;
        }
        else {
            if (current_count == 3) {
                found_element = arr[i - 1];
                break;
            }
            current_count = 1;
        }
    }
    if (current_count == 3) {
        found_element = arr.back();
    }

    cout << "\nЕлемент, який зустрiчається рiвно 3 рази: " << found_element << endl;

    return 0;
}
