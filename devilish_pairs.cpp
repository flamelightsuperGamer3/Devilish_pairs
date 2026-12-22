//Devilish Pairs from Brain Age: Concentration Training.
//Use this software however you like. Credit is appreciated, but not required.

//This program is intended for a smaller terminal size.

//I may tidy the code in order to remove the goto statement, but the program works fine after extensive testing.
#include <iostream>
#include <utility>
#include <algorithm>
#include <string>
#include <thread>
#include <chrono>
#include <ctime>
#include <cstdlib>
#include <vector>
#include <limits>

bool ifFull() {return !std::cin.eof() && std::cin.peek() != '\n';}
void clearAll() {std::cin.clear(); std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); }
void delay() {std::this_thread::sleep_for(std::chrono::milliseconds(350));}
void sleep() {std::this_thread::sleep_for(std::chrono::seconds(3));}

void printCard(std::vector<char>, int);
std::vector<char> genPairs(const int&);

void increaseLevel(std::vector<char>& cards, std::vector<char>& flags, int& level) {
++level;
cards = genPairs(level);
flags.assign(level*2, false);
}



int selectKey(std::vector<char>& vec) {
int a; 
while (true) {
std::cout << "Select a card: ";
std::cin >> a;
if(ifFull()) {std::cout << "integers only\n"; clearAll();}
else if (a >= vec.size() || a < 0) std::cout << "Number is out of range\n";
else break;
}
printCard(vec, a);
return a;
}


int selectSecondKey(std::vector<char>& vec) {
std::cout << "#2: ";
return selectKey(vec);
}


std::vector<char> genPairs(const int& level) {
std::vector<char> result (level*2, ' ');
for (int i = 0; i < level; i++) {
char a = '0';
a+=i;
std::vector<char>::iterator it;
int count = 0;
while (true) {
it = result.begin() + std::rand()%(level*2);
if (*it == ' ') {*it = a; ++count;}
else continue;
if (count == 2) break;

}

}
return result;

}

std::pair<int, int> genAnswerPair(std::vector<char>& obj, char answer) {
std::pair<int, int> result{};
auto it = std::find(obj.begin(), obj.end(), answer);
result.first = std::distance(obj.begin(), it);
*it = ' ';
it = std::find(obj.begin(), obj.end(), answer);
result.second = std::distance(obj.begin(), it);
return result;
}

const int string_line = 45;
const std::string tab = "\t    ";
void buffer() {
for (int i = 0; i < 30; i++) std::cout << '\n';
}

void print(const std::vector<char>& obj) {
buffer();
int down_buffer = 11;
std::cout << tab;
for (int i = 0; i < obj.size(); i++) {
std::cout << obj[i] << "  ";
if (i % 5 == 4) { std::cout << '\n' << tab;
--down_buffer;
}

}
for(int i = 0; i < down_buffer; i++) std::cout << '\n';
}

void printDummyVector(int size) {
std::vector<char> dummy(size, '~');
print(dummy);

}

void printCard(std::vector<char> obj, int ad) {
for (int i = 0; i < obj.size(); i++) {
if (i != ad) obj[i] = '~';
}
print(obj);
}

void print(const std::string& obj) {
std::string temp(string_line+1, ' ');
auto it = obj.begin();
auto other = obj.begin();
if (obj.size() > string_line) {
while(std::distance(it, obj.end()) > string_line) {
std::advance(it, string_line);
std::copy(other, it, temp.begin());
std::advance(other, string_line);
std::cout << tab << temp << '\n';
}
temp.assign(string_line+1, ' ');
std::copy(it, obj.end(), temp.begin());
std::cout << tab << temp << '\n';
}
else std::cout << tab << obj;
for(int i = 0; i < 14; i++) std::cout << '\n';
}

bool allCardsCorrect(std::vector<bool>& flags, int amount, int level) {
for (int i =0; i < flags.size(); i++) {
if (flags[i]) continue;
else return false;
}
if (amount != level) return false;
return true;
}

int main() {
std::srand(std::time({}));

int first_card{}, second_card{};
int level {};
int correct{};
int attempts{};
double percent{};
std::pair<int, int> answer;

while(1) {
std::cout << "Enter level: ";
std::cin >> level;
if(ifFull()) {std::cout << "Integers only\n"; clearAll(); }
else break;
}

for (int i = 0; i < 8; i++) {
std::vector<char> test = genPairs(level);
std::vector<bool> flags (test.size(), false);
std::vector<bool> right (test.size(), false);
correct = 0;
attempts = 0;
printDummyVector(test.size());
while (true) {
first_card = selectKey(test);
while(true) {
second_card = selectSecondKey(test);
if (first_card == second_card) {
std::cout << "Pick another card\n";
continue;
}
else break;
}


if (right[first_card]) {std::cout << "You already got these right" << std::endl; delay(); ++attempts; goto label;}

if (test[first_card] == test[second_card]) {++correct; ++attempts; 
flags[first_card] = flags[second_card] = true;
right[first_card] = right[second_card] = true;
std::cout << "You got it right" << std::endl; delay(); goto label;
}

if (!flags[first_card] && !flags[second_card]) flags[first_card] = flags[second_card] = true;
else {std::cout << "Incorrect." << std::endl; delay(); ++attempts; goto label;}


label:
if (allCardsCorrect(flags, correct, level)) break;
}

percent = 100.0*correct/attempts;
std::cout << correct << " correct out of " << attempts << " attempts\n";
std::cout << "Percent correct: " << percent << std::endl; sleep();
if (percent > 95) {std::cout << "You go up a level\n"; ++level;}
else if (percent > 65) std::cout << "You stay at the same level\n";
else {std::cout << "You go down a level\n"; --level;}
std::cout.flush(); sleep();
}

}
