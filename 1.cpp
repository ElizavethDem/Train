#include <iostream>
#include <fstream>

using namespace std;

int main() {
    ifstream in("program.c");
    ofstream out("comments.txt");

    if (!in.is_open() || !out.is_open()) {
        cout << "Error opening files!" << endl;
        return 1;
    }
    char c;
    bool in_comment = false;

    while (in.get(c)) {
        if (!in_comment) {
            if (c == '/' && in.peek() == '*') {
                in.get();
                in_comment = true;
            }
        } else {
            if (c == '*' && in.peek() == '/') {
                in.get();
                in_comment = false;
                out.put('\n');
            } else {
                out.put(c);
            }
        }
    }

    in.close();
    out.close();
    cout << "Comments saved to comments.txt" << endl;

    return 0;
}
