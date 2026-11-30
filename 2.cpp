#include <iostream>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <algorithm>

using namespace std;

struct Point {
    double x;
    double y;
};

struct Rectangle {
    Point p1;
    Point p2;

    void normalize() {
        if (p1.x > p2.x) swap(p1.x, p2.x);
        if (p1.y > p2.y) swap(p1.y, p2.y);
    }

    void input() {
        cout << "Enter coordinates of the first point (x1 y1): ";
        cin >> p1.x >> p1.y;
        cout << "Enter coordinates of the second point (x2 y2): ";
        cin >> p2.x >> p2.y;
        normalize();
    }

    void print() const {
        cout << "[(" << p1.x << ", " << p1.y << ") - (" << p2.x << ", " << p2.y << ")]";
    }
    double area() const {
        return (p2.x - p1.x) * (p2.y - p1.y);
    }

    double perimeter() const {
        return 2 * ((p2.x - p1.x) + (p2.y - p1.y));
    }
    bool contains(const Point& pt) const {
        return (pt.x >= p1.x && pt.x <= p2.x && pt.y >= p1.y && pt.y <= p2.y);
    }

    bool intersectsWith(const Rectangle& other) const {
        return !(p2.x < other.p1.x || p1.x > other.p2.x || /*прямокутники не перетинаються якщо один знаходиться
                                                            лівіше, правіше, нижче або вище за інший😒*/
                 p2.y < other.p1.y || p1.y > other.p2.y);
    }

    Rectangle getIntersection(const Rectangle& other) const {  //новий прямокутник(результат перетину)
        Rectangle res;
        res.p1.x = max(p1.x, other.p1.x);
        res.p1.y = max(p1.y, other.p1.y);
        res.p2.x = min(p2.x, other.p2.x);
        res.p2.y = min(p2.y, other.p2.y);
        return res;
    }
};

void create(const char* filename, int N) { //генерація та запис у бінарний файл😔😔😔
    FILE* f = fopen(filename, "wb");
    if (!f) {
        perror("Error opening file for writing");
        return;
    }

    for (int i = 0; i < N; ++i) {
        Rectangle rect;
        rect.p1.x = rand() % 50;
        rect.p1.y = rand() % 50;
        rect.p2.x = 50 + rand() % 50;
        rect.p2.y = 50 + rand() % 50;
        rect.normalize();

        fwrite(&rect, sizeof(Rectangle), 1, f);
    }

    fclose(f);
    cout << "Wrote " << N << " rectangles to the file.\n";
}

void process(const char* filename) {
    FILE* f = fopen(filename, "rb");
    if (!f) {
        perror("Error opening file for reading😒");
        return;
    }

    Rectangle current, commonIntersection;
    bool isFirst = true;
    bool hasIntersection = true;
    int count = 0;

    cout << "\nRectangles read from the file:\n";
    while (fread(&current, sizeof(Rectangle), 1, f) == 1) {
        count++;
        cout << count << ". ";
        current.print();
        cout << " Area️: " << current.area() << ", Perimeter: " << current.perimeter() << "\n";

        if (isFirst) {
            commonIntersection = current;
            isFirst = false;
        } else if (hasIntersection) {
            if (commonIntersection.intersectsWith(current)) {
                commonIntersection = commonIntersection.getIntersection(current);
            } else {
                hasIntersection = false;
            }
        }
    }

    fclose(f);

    cout << "Processing Result \n";
    if (count == 0) {
        cout << "The file is empty.\n";
    } else if (hasIntersection) {
        cout << "Common intersection of all rectangles: ";
        commonIntersection.print();
        cout << "\nIntersection area: " << commonIntersection.area() << "\n";
    } else {
        cout << "No common intersection exists for all rectangles.\n";
    }
}

int main() {
    srand(static_cast<unsigned int>(time(nullptr)));
    const char* filename = "rectangles.bin";

    Rectangle userRect;
    cout << "Testing a Single Rectangle n ";
    userRect.input();
    cout << "\n Entered rectangle: ";
    userRect.print();
    cout << "\n Area: " << userRect.area() << ", Perimeter: " << userRect.perimeter() << "\n";

    Point testPt;
    cout << "Enter a point to check location (x y): ";
    cin >> testPt.x >> testPt.y;
    if (userRect.contains(testPt)) {
        cout << "The point belongs to the rectangle.\n";
    } else {
        cout << "The point doesn't belong to the rectangle.\n";
    }
    int N;
    cout << "Enter the number of rectangles N to generate: ";
    cin >> N;

    if (N > 0) {
        create(filename, N);
        process(filename);
    } else {
        cout << "The number must be greater than 0.\n";
    }

    return 0;
}
