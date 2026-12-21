c:\Users\Adam\Downloads\test_order.cpp#include "../src/Utils.h"
#include <iostream>
#include <cassert>

int main() {
    // splitLine
    string f[10];
    assert(splitLine("P5101|Laptop bag|13|12", f, 10) == 4);
    assert(f[1] == "Laptop bag" && f[3] == "12");

    // dates
    assert(isValidDate("2026-02-28"));
    assert(!isValidDate("2026-02-29"));
    assert(isValidDate("2024-02-29"));
    assert(!isValidDate("2026-13-01"));
    assert(!isValidDate("26-1-1"));
    assert(daysBetween("2026-12-01", "2026-12-15") == 14);
    assert(daysBetween("2026-12-25", "2027-01-08") == 14);
    assert(daysBetween("2024-02-28", "2024-03-01") == 2);
    assert(isValidDate(getToday()));

    // trim
    assert(trim("  hi \t") == "hi");

    cout << "All Utils tests passed. Today = " << getToday() << "\n";


}