#include "util.h"
#include <iostream>

using namespace std;
int clampInt(int val, int minVal, int maxVal){
if (val < minVal) 
return minVal;
if (val > maxVal) 
return maxVal;
return val;
}
void trimspace(char* str) {
int start = 0;
int end = 0;
while (str[start] == ' ' || str[start] == '\t'|| str[start] == '\n') {
start++;
}
while (str[start] != '\0 ' && str[start] != '\n' && str[start] != '\t') {
str[start]=str[end];
start++;
end++;
}
str[end] = '\0';
while (end > 0 && (str[end - 1] == ' ' || str[end - 1] == '\t'|| str[end - 1] == '\n')) {
end--;
}
str[end] = '\0';
}
 

bool stringEquals(const char* a, const char* b){
for (int i = 0; a[i] != '\0' && b[i] != '\0'; i++) {
if (a[i] != b[i]) {
return false;
}}
return true;
}

void printHeader(const char* title) {
    cout << "--------------------\n";
    cout << title << "\n";
    cout << "--------------------\n";
}

void clearScreen() {
    cout << "\033[2J\033[H";
}

