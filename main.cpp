#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <unordered_map>
#include <algorithm>

using namespace std;

unordered_map<string, string> store;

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
        transform(command.begin(), command.end(), command.begin(), ::toupper);

        // 🔹 SET key value
        if (command == "SET") {
            if (tokens.size() < 3) {
                cout << "Error: Invalid SET\n";
                continue;
            }

            string key = tokens[1];
            string value = tokens[2];

            store[key] = value;
            cout << "OK\n";
        }

        // 🔹 GET key
        else if (command == "GET") {
            if (tokens.size() < 2) {
                cout << "Error: Invalid GET\n";
                continue;
            }

            string key = tokens[1];

            if (store.find(key) == store.end()) {
                cout << "(nil)\n";
            } else {
                cout << store[key] << "\n";
            }
        }

        // 🔹 DEL key
        else if (command == "DEL") {
            if (tokens.size() < 2) {
                cout << "Error: Invalid DEL\n";
                continue;
            }

            string key = tokens[1];

            if (store.erase(key)) {
                cout << "OK\n";
            } else {
                cout << "(nil)\n";
            }
        }

        else {
            cout << "Unknown command\n";
        }
    }

    return 0;
}