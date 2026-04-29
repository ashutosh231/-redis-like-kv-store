
#include <unordered_map>
#include <string>   
#include <iostream>
#include <vector>
#include <sstream>
#include <ctime>

using namespace std;

// 🔹 Entry structure
struct Entry {
    string value;
    long long expiry; // -1 मतलब no expiry  
};

// 🔹 Global store
unordered_map<string, Entry> store;

// 🔹 Current time
long long now() {
    return time(NULL);
}

// 🔹 Check expiry
bool isExpired(const string& key) {
    if (store[key].expiry == -1) return false;
    return now() > store[key].expiry;
}

// 🔹 Tokenizer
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

        // 🔹 SET key value [EX seconds]
        if (command == "SET") {
            if (tokens.size() < 3) {
                cout << "Error: Invalid SET\n";
                continue;
            }

            string key = tokens[1];
            string value = tokens[2];
            long long expiry = -1;

            // TTL handling
            if (tokens.size() >= 5) {
                string opt = tokens[3];
                transform(opt.begin(), opt.end(), opt.begin(), ::toupper);

                if (opt == "EX") {
                    int seconds = stoi(tokens[4]);
                    expiry = now() + seconds;
                }
            }

            store[key] = {value, expiry};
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
            }
            else if (isExpired(key)) {
                store.erase(key); // lazy delete
                cout << "(nil)\n";
            }
            else {
                cout << store[key].value << "\n";
            }
        }

        // 🔹 DEL key
        else if (command == "DEL") {
            if (tokens.size() < 2) {
                cout << "Error: Invalid DEL\n";
                continue;
            }

            string key = tokens[1];

            if (store.find(key) == store.end()) {
                cout << "(nil)\n";
            } else {
                store.erase(key);
                cout << "OK\n";
            }
        }

        else {
            cout << "Unknown command\n";
        }
    }

    return 0;
}