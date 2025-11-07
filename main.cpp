#include <iostream> //Includes input and output for cout and cin
#include <fstream> //Includes file stream for reading files
#include <string> //Includes library for string handling
#include <algorithm> //Includes algorithms functions like reverse()
using namespace std; //Use the standard namespace

//Function to check if a string is a valid double number
bool isValidDouble(const string &s) {
    if (s.empty()) return false; //If string is empty its invalid

    int i = 0; //Initializes index i as 0
    bool hasSign = false; //Tracks if theres a + or - at the start
    bool hasDot = false; //Tracks if theres already a decimal point
    bool hasDigitBeforeDot = false; //Tracks if theres a decimal before the decimal
    bool hasDigitAfterDot = false; //Tracks if theres a decimal after the decimal

//Checks if the first character is a + or -
    if (s[i] == '+' || s[i] == '-') {
        hasSign = true; //Sets it as true if a sign is found
        i++; //Move to next character
        if (i >= (int)s.size()) return false; //If only sign is present its not valid
    }

//Loops through each character in the string
    for (; i < (int)s.size(); ++i) {
        char c = s[i]; //Stores the current character //Checks if its a digit
        if (isdigit(c)) {
            if (!hasDot) hasDigitBeforeDot = true; //Marks that theres a digit before the decimal point
            else hasDigitAfterDot = true; //Otherwise mark that theres a digit after the decimal point
//If its a decimal point
        } else if (c == '.') {
            if (hasDot) return false; //Invalid if a second decimal point is found
            hasDot = true;//We have a decimal
        } else {
            return false;//Invalid character
        }
    }

    if (hasDot) return (hasDigitBeforeDot && hasDigitAfterDot); //Checks if digits exist both before and after decimal >
    return hasDigitBeforeDot; //If there isn't a decimal it just needs digits
}

//Function to remove leading zeros
string stripLeadingZeros(string s) {
    bool negative = false; //Checks if number is negative
//If first characters '-'
    if (s[0] == '-') {
        negative = true; //Sets negative to true
        s = s.substr(1); //Removes the negative sign
    }
//If first character '+'
    if (s[0] == '+') s = s.substr(1); //Remove plus for clean addition

    int pos = 0; //Position index for first non-zero digit
    while (pos < (int)s.size() && s[pos] == '0') pos++; //Skips leading zeros
    s = s.substr(pos); //Keeps the rest of the numbers

    if (s.empty()) s = "0"; //If theres no numbers

    if (negative && s != "0") s = "-" + s; //Add minus sign back if necessary
    return s; //Returns cleaned string
}

//Function that adds two positive strings
string addIntegerStrings(string a, string b) {
    while (a.size() < b.size()) a = "0" + a; //Adds zeros to a to make it equal length
    while (b.size() < a.size()) b = "0" + b; //Adds zeros to b to make it equal length

    string result = ""; //String to store results
    int carry = 0; //Variable to store carry during addition

//Loop from right to left
    for (int i = a.size() - 1; i >= 0; --i) {
        int sum = (a[i] - '0') + (b[i] - '0') + carry; //Converts chars to ints and adds them
        carry = sum / 10; //If sum >= 10 update carry
        result += char('0' + (sum % 10)); //Store last digit as a sum as a character
    }

    if (carry) result += char('0' + carry); //If theres carry left add it to the result
    reverse(result.begin(), result.end()); //Reverse  result string
    return result; //Return final sum
}

//Function that subtracts two positive numbers represented as strings (a - b)
string subtractStrings(string a, string b) {
    a = stripLeadingZeros(a); //Removes zeros
    b = stripLeadingZeros(b);

    if (a == b) return "0"; //If same numbers, result is zero

    bool negative = false; //Tracks negative result
    if (a.size() < b.size() || (a.size() == b.size() && a < b)) {
        swap(a, b); //Ensure a > b
        negative = true; //Mark negative
    }

    while (b.size() < a.size()) b = "0" + b; //Make same length
    string result = ""; //Holds answer
    int borrow = 0; //Holds borrow

    for (int i = a.size() - 1; i >= 0; --i) {
        int diff = (a[i] - '0') - (b[i] - '0') - borrow; //Subtracts
        if (diff < 0) { diff += 10; borrow = 1; } //Borrow if needed
        else borrow = 0;
        result += char('0' + diff); //Store digit
    }

    reverse(result.begin(), result.end()); //Reverse to normal
    result = stripLeadingZeros(result); //Clean zeros
    if (negative && result != "0") result = "-" + result; //Add minus
    return result; //Return difference
}

//Function to subtract two double strings (handles decimals)
string subtractDoubles(string a, string b) {
    if(a[0] == '+') a = a.substr(1); //Remove plus
    if(b[0] == '+') b = b.substr(1); //Remove plus

    int posA = a.find('.'); //Find the decimal point in a
    int posB = b.find('.'); //Find the decimal point in b

    if (posA == string::npos) { a += ".0"; posA = a.find('.'); } //If a deosnt have a decimal point add .0 to the end
    if (posB == string::npos) { b += ".0"; posB = b.find('.'); } //If b doesnt have a decimal point add .0 to the end

    string intA = a.substr(0, posA); //Takes the substring of a from 0 to the decimal point
    string intB = b.substr(0, posB); //Takes the substring of b from 0 to the decimal point
    string fracA = a.substr(posA + 1); //Takes the substring of a past the decimal point
    string fracB = b.substr(posB + 1); //Takes the substring of b past the decimal point

    while (fracA.size() < fracB.size()) fracA += "0"; //If fraction part of A is smaller than B add zeros to the end
    while (fracB.size() < fracA.size()) fracB += "0"; //If fraction part of B is smaller than A add zeros to the end

    bool borrow = false; //Initiates flag for borrowing during subtraction
    if (fracA < fracB) {
        intA = subtractStrings(intA, "1"); //If frac A is less than fracB borrow one from the integer part
        borrow = true; //Borrow flag to true
    }

    string fracResult = subtractStrings(fracA, fracB);
    fracResult = stripLeadingZeros(fracResult);
    string intResult = subtractStrings(intA, intB);

    string result = intResult + "." + fracResult; //Adds the integer and fraction sections together
    while (result.back() == '0') result.pop_back(); //Pop trailing zeros
    if (result.back() == '.') result.pop_back(); //Pop back of result if its a decimal point
    return stripLeadingZeros(result); //Return the result with leading zeros
}

//Function that takes two doubles and returns their sum
string addStrings(string a, string b) {
    if(a[0] == '+') a = a.substr(1); //Remove plus
    if(b[0] == '+') b = b.substr(1); //Remove plus

    bool negA = (a[0] == '-'); //Check if first number is negative
    bool negB = (b[0] == '-'); //Checks if second number is negative

//Handles negative numbers for both addition and subtraction
    if (negA && negB) {
        //Both numbers negative, add their magnitudes and reapply '-'
        string res = addStrings(a.substr(1), b.substr(1));
        if (res != "0") res = "-" + res;
        return res;
    } else if (negA && !negB) {
        //(-a) + b => b - a
        string res = subtractDoubles(b, a.substr(1));
        return res;
    } else if (!negA && negB) {
        //a + (-b) => a - b
        string res = subtractDoubles(a, b.substr(1));
        return res;
    }

    int posA = a.find('.'); //Find position of the decimal point in first point
    int posB = b.find('.'); //Find position of the decimal point in second point

    if (posA == string::npos) { a += ".0"; posA = a.find('.'); } //If no decimal in a add one
    if (posB == string::npos) { b += ".0"; posB = b.find('.'); } //If no decimal in b add one

    string intA = a.substr(0, posA); //Part before decimal of first number
    string intB = b.substr(0, posB); //Part before decimal of second number
    string fracA = a.substr(posA + 1); //Part after decimal of first number
    string fracB = b.substr(posB + 1); //Part after decimal of second number

    while (fracA.size() < fracB.size()) fracA += "0"; //If a is smaller than b add zeros to make it equal length
    while (fracB.size() < fracA.size()) fracB += "0"; //If b is smaller than a add zeros to make it equal length

    string fracSum = ""; //String for fractional sum
    int carry = 0; //Carry for fractional addition
//Loops from right to left
    for (int i = fracA.size() - 1; i >= 0; --i) {
        int sum = (fracA[i] - '0') + (fracB[i] - '0') + carry; //Add each digit
        carry = sum / 10; //If carry >= 10 update it
        fracSum += char('0' + (sum % 10)); //Stores digit as a char
    }
    reverse(fracSum.begin(), fracSum.end()); //Reverse result order

    string intSum = addIntegerStrings(intA, intB); //Adds integer parts
    intSum = stripLeadingZeros(intSum); //Remove leading zeros from integer part
    if (carry) intSum = addIntegerStrings(intSum, "1"); //Add any carry from fracton part

    string result = intSum + "." + fracSum; //Adds integer parts
    while (result.back() == '0') result.pop_back(); //Remove trailing zeros
    if (result.back() == '.') result.pop_back(); //Removes decimal point if its last in the index

    return result; //Return results as string
}

//Main function
int main() {
    string filename; //Variable to store filename
    cout << "Enter file name: "; //Asks user for file name
    cin >> filename; //Reads inputted file name

    ifstream fin(filename); //Creates input file stream and tries to open the file
    if (!fin.is_open()) { //Checks if file successfully opens
        cout << "Error: Cannot open file.\n"; //Prints error message
        return 1; //Returns error code 1
    }

    string a, b; //Variables to store inputted numbers
    int lineNum = 1; //Line counter startes at one

    while (fin >> a >> b) { //Reads two strings per line
        cout << "Line " << lineNum++ << ": " << a << " + " << b << " = "; //Show
//Validates numbers
        if (isValidDouble(a) && isValidDouble(b)) {
            string sum = addStrings(a, b); //Perform string addition
            cout << sum << endl; //Prints result
//If input is invalid
        } else {
            cout << "Invalid number detected.\n"; //
        }
    }

    fin.close(); //Closes file
    return 0; //Tells program to cease
}

