#include<iostream>
#include<string>
#include<fstream>
#include <cstdlib>
#include <ctime>
using namespace std;

const int maxWords=15000;
string wordList[maxWords];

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
for (int i=s.length()-1 ; i>=0; i--) {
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
    for (int i=0; i<count; i++) {
        if (words[i] == word) {
            return true;
        }
    }
    return false;
}
int loadwords(string filename ,string words[]) {

    ifstream infile(filename);
    if (!infile) {
        cout<<"Unable to open file"<<endl;
         return 0;
    }
    int i=0;
    int line=0;
    string text;
      while (getline(infile,text)) {
          line++;
          text=trimword(text);
         text=toUpperWord(text);
          if (text=="") {
              continue;
          }
          if (isfiveletters(text)) {
              if (i<=maxWords) {
                 words[i]=text;
                  i++;
              }

          }
          else {
              cout<<"warning: line "<<line<<" skipped: "<<text<<endl;
          }
      }
    return i;
}

string pickRandomWord(string words[], int count) {
    int i = rand() % count;
    return words[i];
}

string chooseAnswer(string words[], int count) {
    string answer;
    while (true) {
        cout<<" Enter a test answer (or press Enter for random): "<<endl;
        getline(cin,answer);
        answer=toUpperWord(answer);
        answer=trimword(answer);
        if (answer == "") {
            return pickRandomWord(words,count);
        }

        if (isfiveletters(answer) && isInList(answer,words,count)) {
            return answer;
        }

        cout<<"Not a valid word, Try again."<<endl;
    }
}
string getfeedback(string guess, string answer) {
    string result="-----";
    int count[26]={0};
    for (int i=0; i<=4; i++) {
        if (guess[i] == answer[i]) {
            result[i]='G';
        }
        else {
           count[answer[i]-'A']++;
        }

    }
    for (int i=0; i<=4; i++) {
        if (guess[i] == answer[i]) {
            continue;
        }
       if (count[guess[i]-'A']>=1) {
           result[i]='Y';
           count[guess[i]-'A']--;
       }
    }
    return result;
}
string getValidGuess(string words[], int count) {
    string guess;
    while (true) {
    getline(cin,guess);
    guess=trimword(guess);
    guess=toUpperWord(guess);
        if (guess == "") {
            cout<<"Guess again"<<endl;
            continue;
        }

        if (guess.length() > 5 or guess.length() < 5) {
            cout<<"Guess must be five letters "<<endl;
            continue;
        }

        if (!isfiveletters(guess)) {
            cout<<"Letters only, please."<<endl;
            continue;
        }

        if (!isInList(guess,words,count)) {
            cout<<"Not a valid word, Try again"<<endl;
            continue;
        }

        return guess;
    }
}

void showBoard(string guesses[], string results[], int turns) {
    for (int i =0; i<turns ;i++) {
        cout<<guesses[i]<<endl;
        cout<<results[i]<<endl;
    }
}

void showKeyboard(char keys[]) {
    for (int i=0; i<26; i++) {
        char letter = 'A'+i;
        cout<<letter<<keys[i]<<" ";
    }
     cout<<endl;
}

void updateKeyboard(char keys[], string guess, string result) {
    for (int i=0; i<5; i++) {
        int index = guess[i] -'A';//goes to the alphabet of guess and then subtracts it from A givng the index of the word
        if (result[i]=='G') {
            keys[index]=='G';
        }

        else if (result[i]=='Y') {
            if (keys[index]!='G') {
                keys[index]=='Y';
            }
        }

        else {
            if (keys[index]==' ') {
                keys[index]='-';
            }
        }
    }
}


int playGame(string answer,string words[], int count) {
    string guesses[6];
    string results[6];
    char keys[26];
    for (int i=0; i<26; i++) {
        keys[i]=' ';
    }
    for (int i=0; i<6; i++) {
        showBoard(guesses,results,i);
        showKeyboard(keys);
        cout<<"Guess "<<i+1<<" of 6"<<endl;
       string guess =  getValidGuess(words,count);
       string result = getfeedback(guess,answer);
       guesses[i]=guess;
       results[i]=result;
        updateKeyboard(keys,guess,result);
        if (result=="GGGGG") {
            showBoard(guesses,results,i+1);
            showKeyboard(keys);
            cout<<"You won in "<<i+1<<" guesses"<<endl;
            return i+1;
        }

    }
    showBoard(guesses,results,6);
    showKeyboard(keys);
    cout<<"out of guesses! The word was "<<answer<<endl;
    return 0;
}

void showMenu() {
    cout<<"1. Play"<<endl;
    cout<<"2. Hard mode"<<endl;
    cout<<"3. Statistics"<<endl;
    cout<<"0. Quit"<<endl;
}

int main() {
    int count = loadwords("words.txt",wordList);
    if (count == 0) {
        cout<<"No valid words found. Cannot start the game."<<endl;
        return 0;
    }
    srand(time(0));

    string answer = chooseAnswer(wordList,count);

    playGame(answer,wordList,count);
    return 0;
}
