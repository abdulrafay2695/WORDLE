#include<iostream>
#include<string>
#include<fstream>
using namespace std;
string trimword(string s){
int start=0 ;
int end=-1;
string result;
for (int i=0; i<s.length(); i++) {
    if (s[i] != ' '&& s[i] != '\t'&& s[i] != '\r') {
        start = i;
        break;
    }
}
for (int i=s.length(); i>=0; i--) {
    if (s[i] != ' '&& s[i] != '\t'&& s[i] != '\r') {
        end = i;
        break;
    }
}
for (int i=start; i<=end; i++) {
    result=result +s[i];
}
    return result;
}
string toUpperWord(string s) {
    string result;

    for (int i=0; i<s.length(); i++) {
        result += toupper(s[i]);
    }
    return result;
}
bool isfiveletters(string str) {
  str=  toUpperWord(str);
    if (str.length() == 5 ) {
        for (int i=0; i<str.length(); i++) {
            if (str[i]>='A' && str[i]<='Z') {
                continue;
            }
            return false;
            }
        return true;

    }
    return false;
}
bool isInList(string word, string words[], int count) {
    for (int i=0;   i<count; i++) {
        if (words[i] == word) {
            return true;
        }
    }
    return false;
}

