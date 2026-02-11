#include <iostream>
#include <windows.h>
#include <fstream>
#include <string>

using namespace std;

string word[999], word_chosen;
char letters[999], guess, display_arr[100], temp_letters[900];
int word_length, letter_count=0, word_left=0, chance=6;

void get_file() {
    srand(time(NULL));
    string text;
    int count=0;
    ifstream word_file("Word list.csv");
    while (getline(word_file, text)) {
        word[count]=text;
        count++;
    }
    word_file.close();
    word_chosen=word[rand()%count];
    word_length=word_chosen.length();
    for (char letter:word_chosen) {
        letters[letter_count]=letter;
        temp_letters[letter_count]=letter;
        letter_count++;
        word_left++;
    }
}

void display() {
    for (int i=0; i<word_length; i++) {
        display_arr[i]='_';
        cout << display_arr[i] << " ";
    }
    cout << endl;
}

void updated_display() {
    for (int i=0; i<word_length; i++) {
        if (temp_letters[i]==guess) {
            display_arr[i]=guess;
            temp_letters[i]='*';
            break;
        }
    }
    for (int j=0; j<word_length; j++) {
        cout << display_arr[j] << " ";
    }
    cout << endl;
}

void player_answer() {
    int count=0;
    cout << "Type in your guessed letter: ";
    cin >> guess;
    for (int i=0; i<letter_count; i++) {
        if (guess==letters[i]) {
            letters[i]='*';
            word_left--;
            break;
        }
        else if (guess!=letters[i]) {
            count++;
            if (count==letter_count) {
                chance--;
                cout << "You have " << chance << " chance(s) left.";
            }
        }
    }
    cout << endl;
}

int main() {
    bool correct=false;
    cout << "Welcome to Hangman!" << endl;
    get_file();
    display();
   while (chance>0 && word_left>0) {
    player_answer();
    Sleep(1000);
    updated_display();
   }
   if (word_left==0) {
    cout << " You guessed the word right!";
   }
   else if (chance==0) {
    cout << "You couldn't guess the word right..." << endl;
    cout << "The word is " << word_chosen;
   }
    return 0;
}