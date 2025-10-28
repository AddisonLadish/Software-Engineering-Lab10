#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>
using namespace std;


// Check if string is a valid "double" format
bool isValidDouble(const string &s) {
    if (s.empty()) return false;
    int i = 0, n = s.size();
    if (s[i] == '+' || s[i] == '-') i++;

    bool hasDigits = false, hasDot = false, hasDigitsAfterDot = false;
    for (; i < n; i++) {
        char c = s[i];
        if (isdigit(c)) {
            hasDigits = true;
            if (hasDot) hasDigitsAfterDot = true;
        } else if (c == '.') {
            if (hasDot) return false; // multiple dots invalid
            hasDot = true;
        } else {
            return false; // invalid character
        }
    }

    if (!hasDigits) return false;
    if (hasDot && !hasDigitsAfterDot) return false;
    return true;
}

// Remove leading zeros (keep one if number is zero)
string stripLeadingZeros(string s) {
    bool negative = (s[0] == '-');
    if (negative) s = s.substr(1);
    while (s.size() > 1 && s[0] == '0' && s[1] != '.')
        s.erase(0, 1);
    return negative ? "-" + s : s;
}

// Add positive string numbers (handles decimals)
string addPositiveStrings(string a, string b) {
    // ensure both have decimals
    if (a.find('.') == string::npos) a += ".0";
    if (b.find('.') == string::npos) b += ".0";

    int dotA = a.find('.'), dotB = b.find('.');
    int fracLenA = a.size() - dotA - 1;
    int fracLenB = b.size() - dotB - 1;

    // pad fractional parts
    if (fracLenA < fracLenB) a.append(fracLenB - fracLenA, '0');
    else if (fracLenB < fracLenA) b.append(fracLenA - fracLenB, '0');

    // pad integer parts
    int intLenA = dotA, intLenB = dotB;
    if (intLenA < intLenB) a.insert(0, intLenB - intLenA, '0');
    else if (intLenB < intLenA) b.insert(0, intLenA - intLenB, '0');

    // remove dots
    a.erase(a.find('.'), 1);
    b.erase(b.find('.'), 1);

    string result;
    int carry = 0;
    for (int i = a.size() - 1; i >= 0; i--) {
        int sum = (a[i] - '0') + (b[i] - '0') + carry;
        carry = sum / 10;
        result.push_back((sum % 10) + '0');
    }
    if (carry) result.push_back(carry + '0');
    reverse(result.begin(), result.end());

    // insert decimal point
    int fracLen = max(fracLenA, fracLenB);
    result.insert(result.end() - fracLen, '.');

    while (result.back() == '0') result.pop_back();
    if (result.back() == '.') result.pop_back();

    return stripLeadingZeros(result);
}

// Compare two positive strings 
int comparePositiveStrings(string a, string b) {
    if (a.find('.') == string::npos) a += ".0";
    if (b.find('.') == string::npos) b += ".0";

    int dotA = a.find('.'), dotB = b.find('.');
    int fracLenA = a.size() - dotA - 1;
    int fracLenB = b.size() - dotB - 1;

    if (fracLenA < fracLenB) a.append(fracLenB - fracLenA, '0');
    else if (fracLenB < fracLenA) b.append(fracLenA - fracLenB, '0');

    a.erase(a.find('.'), 1);
    b.erase(b.find('.'), 1);

    if (a.size() < b.size()) return -1;
    if (a.size() > b.size()) return 1;
    if (a == b) return 0;
    return (a > b) ? 1 : -1;
}

// Subtract positive strings 
string subtractPositiveStrings(string a, string b) {
    if (a.find('.') == string::npos) a += ".0";
    if (b.find('.') == string::npos) b += ".0";

    int dotA = a.find('.'), dotB = b.find('.');
    int fracLenA = a.size() - dotA - 1;
    int fracLenB = b.size() - dotB - 1;

    // pad fractional parts
    if (fracLenA < fracLenB) a.append(fracLenB - fracLenA, '0');
    else if (fracLenB < fracLenA) b.append(fracLenA - fracLenB, '0');

    // pad integer parts
    int intLenA = dotA, intLenB = dotB;
    if (intLenA < intLenB) a.insert(0, intLenB - intLenA, '0');
    else if (intLenB < intLenA) b.insert(0, intLenA - intLenB, '0');

    // remove dots
    a.erase(a.find('.'), 1);
    b.erase(b.find('.'), 1);

    string result;
    int borrow = 0;

    for (int i = a.size() - 1; i >= 0; i--) {
        int diff = (a[i] - '0') - (b[i] - '0') - borrow;
        if (diff < 0) {
            diff += 10;
            borrow = 1;
        } else borrow = 0;
        result.push_back(diff + '0');
    }
    reverse(result.begin(), result.end());

    // reinsert decimal
    int fracLen = max(fracLenA, fracLenB);
    result.insert(result.end() - fracLen, '.');

    while (result.back() == '0') result.pop_back();
    if (result.back() == '.') result.pop_back();
    result = stripLeadingZeros(result);

    return (result.empty() ? "0" : result);
}

// Master function: handles sign and calls add/subtract helpers and shii
string addStrings(string a, string b) {
    bool negA = (a[0] == '-');
    bool negB = (b[0] == '-');

    if (negA) a = a.substr(1);
    if (negB) b = b.substr(1);

    string res;

    if (negA == negB) {
        // same sign - add and keep sign
        res = addPositiveStrings(a, b);
        if (negA) res = "-" + res;
    } else {
        // opposite signs - subtraction
        int cmp = comparePositiveStrings(a, b);
        if (cmp == 0) return "0";
        if (cmp > 0) {
            res = subtractPositiveStrings(a, b);
            if (negA) res = "-" + res;
        } else {
            res = subtractPositiveStrings(b, a);
            if (negB) res = "-" + res;
        }
    }

    return res;
}

int main() {
    string filename;
    cout << "Enter filename: ";
    cin >> filename;

    ifstream infile(filename);
    if (!infile) {
        cerr << "Error: cannot open file.\n";
        return 1;
    }

    string num1, num2;
    while (infile >> num1 >> num2) {
        if (!isValidDouble(num1)) {
            cout << num1 << " is invalid.\n";
            continue;
        }
        if (!isValidDouble(num2)) {
            cout << num2 << " is invalid.\n";
            continue;
        }

        string result = addStrings(num1, num2);
        cout << num1 << " + " << num2 << " = " << result << endl;
    }
    return 0;
}
