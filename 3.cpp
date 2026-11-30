#include <iostream>
#include <vector>

using namespace std;

void generateSeq(int n, int k, int start, vector<int>& current) {
    if (current.size() == k) {
        for (int i = 0; i < k; ++i) {
            cout << current[i] << (i + 1 < k ? " " : "");
        }
        cout << "\n";
        return;
    }

    int needed = k - current.size();
    for (int i = start; i <= n - needed + 1; ++i) {
        current.push_back(i);
        generateSeq(n, k, i + 1, current);
        current.pop_back();
    }
}

int main() {
    int n, k;
    cout << "Enter n and k: ";
    cin >> n >> k;

    if (k <= 0 || n <= 0 || k > n) {
        cout << "Invalid input\n";
        return 1;
    }

    vector<int> current;
    generateSeq(n, k, 1, current);

    return 0;
}
