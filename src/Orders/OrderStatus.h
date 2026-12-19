#pragma once
#include <string>
using namespace std;

// <<enum>> OrderStatus : PLACED -> PROCESSING -> SHIPPED -> DELIVERED
enum OrderStatus {
    PLACED,
    PROCESSING,
    SHIPPED,
    DELIVERED
};

inline string statusToString(OrderStatus s) {
    switch (s) {
        case PLACED:     return "PLACED";
        case PROCESSING: return "PROCESSING";
        case SHIPPED:    return "SHIPPED";
        case DELIVERED:  return "DELIVERED";
    }
    return "UNKNOWN";
}

// Used when loading from a file. Returns false for anything that is not a valid status.
inline bool statusFromString(const string& text, OrderStatus& out) {
    string up = text;
    for (size_t i = 0; i < up.length(); i++)
        if (up[i] >= 'a' && up[i] <= 'z') up[i] = up[i] - 'a' + 'A';

    if (up == "PLACED")          { out = PLACED;     return true; }
    else if (up == "PROCESSING") { out = PROCESSING; return true; }
    else if (up == "SHIPPED")    { out = SHIPPED;    return true; }
    else if (up == "DELIVERED")  { out = DELIVERED;  return true; }
    return false;
}
