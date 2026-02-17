#include <iostream>      // For input/output (cin, cout)
#include <fstream>       // For file input/output (ifstream, ofstream)
#include <vector>        // For dynamic arrays (vector)
#include <cmath>         // For math functions (sqrt, abs)
#include <algorithm>     // For algorithms (sort, min)
#include <iomanip>       // For output formatting (setprecision, fixed)
#include <limits>        // For numeric limits (numeric_limits)
#include <sstream>       // For string stream parsing
#include <cctype>        // For character type checking
#include <filesystem>

using namespace std;

// Point structure to hold x and y coordinates
struct Point {
    double x, y;
};

// Calculate Euclidean distance between two points
double distance(const Point& p1, const Point& p2) {
    double dx = p1.x - p2.x;
    double dy = p1.y - p2.y;
    return sqrt(dx * dx + dy * dy);
}

// Brute force approach - O(n^2)
double bruteForce(vector<Point>& points, int start, int end) {
    double minDist = numeric_limits<double>::max();

    for (int i = start; i < end; i++) {
        for (int j = i + 1; j <= end; j++) {
            double dist = distance(points[i], points[j]);
            minDist = min(minDist, dist);
        }
    }

    return minDist;
}

// Check distances between points in strip
double stripClosest(vector<Point>& strip, double d) {
    double minDist = d;

    sort(strip.begin(), strip.end(), [](const Point& a, const Point& b) {
        return a.y < b.y;
    });

    for (int i = 0; i < strip.size(); i++) {
        for (int j = i + 1; j < strip.size() && (strip[j].y - strip[i].y) < minDist; j++) {
            double dist = distance(strip[i], strip[j]);
            minDist = min(minDist, dist);
        }
    }

    return minDist;
}

// Divide and conquer approach - O(n log n)
double divideConquer(vector<Point>& points, int start, int end) {
    if (end - start <= 2) {
        return bruteForce(points, start, end);
    }

    int mid = start + (end - start) / 2;
    double midX = points[mid].x;

    double leftMin = divideConquer(points, start, mid);
    double rightMin = divideConquer(points, mid + 1, end);

    double d = min(leftMin, rightMin);

    vector<Point> strip;
    for (int i = start; i <= end; i++) {
        if (abs(points[i].x - midX) < d) {
            strip.push_back(points[i]);
        }
    }

    return min(d, stripClosest(strip, d));
}

// Find closest pair distance
double findClosestPair(vector<Point>& points) {
    if (points.size() < 2) {
        return -1;
    }

    sort(points.begin(), points.end(), [](const Point& a, const Point& b) {
        return a.x < b.x;
    });

    return divideConquer(points, 0, points.size() - 1);
}

// Read points from file with format: {{x, y}, {x, y}, ...}
vector<Point> readPointsFromFile(const string& filename) {
    vector<Point> points;
    ifstream file(filename);

    if (!file.is_open()) {
        cerr << "Error opening file: " << filename << endl;
        return points;
    }

    string line;
    getline(file, line);  // Read entire line

    // Remove all whitespace
    line.erase(remove_if(line.begin(), line.end(), ::isspace), line.end());

    // Parse the format: {{x,y},{x,y},...}
    size_t pos = 0;

    // Find first opening brace
    pos = line.find('{');

    while (pos != string::npos) {
        // Find closing brace
        size_t closePos = line.find('}', pos);
        if (closePos == string::npos) break;

        // Extract content between braces
        string content = line.substr(pos + 1, closePos - pos - 1);

        // Skip if it's an outer brace with multiple points
        if (content.find('{') != string::npos) {
            pos = line.find('{', pos + 1);
            continue;
        }

        // Parse x and y from "x,y"
        size_t commaPos = content.find(',');
        if (commaPos != string::npos) {
            try {
                double x = stod(content.substr(0, commaPos));
                double y = stod(content.substr(commaPos + 1));
                points.push_back({x, y});
            } catch (const exception& e) {
                cerr << "Error parsing point: " << content << endl;
            }
        }

        pos = line.find('{', pos + 1);
    }

    file.close();
    return points;
}

int main() {
    // Example from problem description
    vector<Point> examplePoints = {
        {3.46204, 6.64694},
        {0.634868, 3.93809},
        {6.65893, 7.41089},
        {0.286643, 7.59746},
        {8.77236, 4.80401}
    };

    cout << "Example test:" << endl;
    double exampleDist = findClosestPair(examplePoints);
    cout << fixed << setprecision(3) << "Closest distance: " << exampleDist << endl;
    cout << endl;

    // UPDATE THESE TO MATCH YOUR FILE NAMES
    vector<string> inputFiles = {
        "../1.txt",
        "../2.txt",
        "../3.txt",
        "../4.txt",
        "../5.txt",
        "../6.txt",
        "../7.txt",
        "../8.txt",
        "../9.txt",
        "../10.txt"
        // Add all your .txt files here
    };
    cout << "Current working directory: " << filesystem::current_path() << endl;
    for (const string& filename : inputFiles) {
        vector<Point> points = readPointsFromFile(filename);

        if (points.empty()) {
            cerr << "Skipping empty or unreadable file: " << filename << endl;
            continue;
        }

        double closestDist = findClosestPair(points);
        cout << "File: " << filename << endl;
        cout << "Number of points: " << points.size() << endl;
        cout << fixed << setprecision(3) << "Closest distance: " << closestDist << endl;
        cout << endl;
    }

    return 0;
}