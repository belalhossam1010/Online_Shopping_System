#include "Utils.h"
#include <iostream>
#include <sstream> // string stream
#include <ctime> // for the dates

//validating the inputs

//triming incase el user wrote space aw fel a5er and the windows files end lines with /r
string trim(const string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

int readInt(const string& prompt, int min, int max) {
    string line;
    while (true) {
        cout << prompt;
        if (!getline(cin, line)) return min;      // input stream closed
        stringstream ss(trim(line));
        int value;
        char extra;
        // 3ashan lazem y read el numbers bas mn 8er characters ba3dha w el rakam dah yeb2a fel range
        if (ss >> value && !(ss >> extra)) {
            if (value >= min && value <= max) return value;
            cout << "Please enter a number between " << min << " and " << max << ".\n";
        } else {
            cout << "Invalid input. Please enter a whole number.\n";
        }
    }
}

double readDouble(const string& prompt, double min) {
    string line;
    while (true) {
        cout << prompt;
        if (!getline(cin, line)) return min;
        stringstream ss(trim(line));
        double value;
        char extra;
        if (ss >> value && !(ss >> extra)) {
            if (value >= min) return value;
            cout << "Value must be at least " << min << ".\n";
        } else {
            cout << "Invalid input. Please enter a number.\n";
        }
    }
}

string readText(const string& prompt) {
    string line;
    while (true) {
        cout << prompt;
        if (!getline(cin, line)) return "";
        line = trim(line);
        if (line.empty())
            cout << "Input cannot be empty.\n";
        else if (line.find('|') != string::npos) //mayenfa3sh el user yeda5l | 3ashan da el file separator
            cout << "The character '|' is not allowed.\n";
        else
            return line;
    }
}

bool readYesNo(const string& prompt) {
    while (true) {
        string ans = readText(prompt + " (y/n): ");
        if (ans == "y" || ans == "Y") return true;
        if (ans == "n" || ans == "N") return false;
        cout << "Please enter y or n.\n";
    }
}

//file helpers

int splitLine(const string& line, string fields[], int maxFields) {
    stringstream ss(line);
    string field;
    int count = 0;
    while (count < maxFields && getline(ss, field, '|')) {
        fields[count] = field;
        count++;
    }
    return count;
}

//date helpers

string getToday() {
    time_t now = time(nullptr); //seconds mn 1970
    tm* t = localtime(&now); //splits l year, month, day
    char buf[11];                             
    strftime(buf, sizeof(buf), "%Y-%m-%d", t); //formatting the date to YYYY-MM-DD
    return string(buf);
}
//leap year
static bool isLeap(int y) {
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}

static int daysInMonth(int y, int m) {
    const int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (m == 2 && isLeap(y)) return 29;
    return days[m - 1];
}

// Parses "YYYY-MM-DD" into y, m, d. Returns false if the format is wrong.
static bool parseDate(const string& date, int& y, int& m, int& d) {
    if (date.length() != 10 || date[4] != '-' || date[7] != '-') return false;
    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) continue;
        if (date[i] < '0' || date[i] > '9') return false;
    }
    y = stoi(date.substr(0, 4));
    m = stoi(date.substr(5, 2));
    d = stoi(date.substr(8, 2));
    return true;
}

bool isValidDate(const string& date) {
    int y, m, d;
    if (!parseDate(date, y, m, d)) return false;
    if (m < 1 || m > 12) return false;
    return d >= 1 && d <= daysInMonth(y, m);
}

// Counts days from year 0 up to the date, so the difference of two
// counts is the number of days between them.
static long toDayNumber(int y, int m, int d) {
    long days = d;
    for (int month = 1; month < m; month++) days += daysInMonth(y, month);
    long py = y - 1;                                 // full years before y
    days += py * 365 + py / 4 - py / 100 + py / 400;
    return days;
}

int daysBetween(const string& from, const string& to) {
    int y1, m1, d1, y2, m2, d2;
    if (!parseDate(from, y1, m1, d1) || !parseDate(to, y2, m2, d2)) return -1;
    return (int)(toDayNumber(y2, m2, d2) - toDayNumber(y1, m1, d1));
}