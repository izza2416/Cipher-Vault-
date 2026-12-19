#include <iostream>
#include <string>
#include <fstream>
using namespace std;
string convertToString(int num) {
    string result = "";
    char digit;
    if (num == 0) {
        return "0";
    }
    if (num < 0) {
        return "-" + convertToString(-num);
    }
    while (num > 0) {
        digit = (num % 10) + '0';
        result = digit + result;
        num = num / 10;
    }
    return result;
<<<<<<< HEAD
}
=======
}
>>>>>>> cab67fb (My contribution)
