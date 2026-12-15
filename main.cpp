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
              if (i<maxWords) {        //checks if there is space for another word in the array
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
    for (int i=0; i<turns ;i++) {
        cout<<guesses[i]<<endl;
        cout<<results[i]<<endl;
    }
}

void showKeyboard(char keys[]) {
    for (int i=0; i<26; i++) {
        char letter = 'A'+ i ;
        cout<<letter<<keys[i]<<" ";
    }
     cout<<endl;
}

void updateKeyboard(char keys[],  string guess , string result) {
    for (int i=0; i<5; i++) {
        int index = guess[i] -'A'; //goes to the alphabet of guess and then subtracts it from A givng the index of the word
        if (result[i]=='G') {
            keys[index]='G';
        }

        else if (result[i]=='Y') {
            if (keys[index]!='G') {
                keys[index]='Y';
            }
        }

        else {
            if (keys[index]==' ') {
                keys[index]='-';
            }
        }
    }
}

// stats[0]= games played
// stats[1]= wins
// stats[2]= current streak (wins in a row right now)
// stats[3]= best streak ever
// stats[4]= wins that took 1 guess
// stats[5]= wins that took 2 guesses
// stats[6]= wins that took 3 guesses
// stats[7]= wins that took 4 guesses
// stats[8]= wins that took 5 guesses
// stats[9]= wins that took 6 guesses

int loadstats(int stats[]) {
    for (int i=0; i<10; i++) {
        stats[i]=0;
    }
    ifstream infile("stats.txt");
    if (!infile) {
        return 0;
    }
    for (int i=0; i<10; i++) {
        if (!(infile>>stats[i])) {
            cout<<"File is borken. Starting again"<<endl;
            for (int j=0; j<10; j++) {
                stats[j]=0;
            }
            return 0;
        }
    }
    return 0;
}

void updateStats(int stats[], int result) {
    stats[0]++;
    if (result>0) {
        stats[1]++;
        stats[2]++;
        if (stats[2]>stats[3]) {
            stats[3]=stats[2];
        }
        stats[3+result]++;
    }
    else {
        stats[2]=0;
    }
}

void savestats(int stats[]) {
    ofstream outfile("stats.txt");
    if (!outfile) {
        return ;
    }
    for (int i=0; i<10; i++) {
        outfile<<stats[i]<<" "<<endl;
    }
    outfile.close();
}

void showstats(int stats[]) {
    cout<<"Games played: "<<stats[0]<<endl;
    cout<<"Win percentage: "<<stats[1]*100/stats[0]<<endl;
    cout<<"Current Streak: "<<stats[2]<<endl;
    cout<<"Best Streak: "<<stats[3]<<endl;
    cout<<"Guesses took: "<<stats[0]<<endl;
    for (int i=1; i<=6; i++) {
        cout<<i<<": "<<stats[3+i]<<endl;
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

    int gameresult= playGame(answer,wordList,count);

    int stats[10];
    loadstats(stats);
    updateStats(stats,gameresult);
    savestats(stats);
    showstats(stats);
}
