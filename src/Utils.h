#ifndef UTILS_H
#define UTILS_H

#include <string>
using namespace std;


//input validating declarations


// Keeps asking until the user enters a whole number between min w max.
int readInt(const string& prompt, int min, int max);

// Keeps asking until the user enters a number >= min.
double readDouble(const string& prompt, double min);

// Keeps asking until the user enters text msh fady w mn 8er | 3ashan | el file separator w momken yebawz el files
string readText(const string& prompt);

// Asks a yes/no question w returns true for y/Y
bool readYesNo(const string& prompt);

// Removes spaces/tabs mn el awl w el a5er
string trim(const string& s);


// file helpers

// Splits "a|b|c" into fields[1 .. n] w t return kam field mawgood
//maxFields is the array size
int splitLine(const string& line, string fields[], int maxFields);


// date helpers
string getToday();                                   // today's date
bool isValidDate(const string& date);                // checks format + real date
int daysBetween(const string& from, const string& to); 

#endif