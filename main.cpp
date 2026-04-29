#include <iostream>
#include <vector>
#include <string>
#include <sstream>

using namespace std;

vector<string> tokenize(string line) {
    stringstream ss(line);
    vector<string> tokens;
    string word;

    while (ss >> word) {
        tokens.push_back(word);
    }
    return tokens;
}

int main() {
    string line;

    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);

        if (tokens.empty()) continue;

        string command = tokens[0];

        if (command == "SET") {
            cout << "SET command detected\n";
        }
        else if (command == "GET") {
            cout << "GET command detected\n";
        }
        else if (command == "DEL") {
            cout << "DEL command detected\n";
        }
        else {
            cout << "Unknown command\n";
        }
    }

    return 0;
}