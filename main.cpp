#include <unordered_map>
#include <string>
#include <iostream>
#include <vector>
#include <sstream>
#include <ctime>
#include <thread>
#include <chrono>
#include <mutex>
#include <algorithm>
#include <fstream>

using namespace std;

// 🔹 Entry structure
struct Entry {
    string value;
    long long expiry; // -1 मतलब no expiry
};

// 🔹 Global store + mutex
unordered_map<string, Entry> store;
mutex mtx;

int expired_count = 0;

long long now() {
    return chrono::duration_cast<chrono::seconds>(
        chrono::steady_clock::now().time_since_epoch()
    ).count();
}

// 🔹 Safe expiry check
bool isExpired(const string& key) {
    auto it = store.find(key);
    if (it == store.end()) return true;

    if (it->second.expiry == -1) return false;

    return now() > it->second.expiry;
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

// 🔹 Background cleanup
void cleanup() {
    while (true) {
        this_thread::sleep_for(chrono::seconds(1));

        lock_guard<mutex> lock(mtx);

        for (auto it = store.begin(); it != store.end();) {
            if (it->second.expiry != -1 && now() > it->second.expiry) {
                it = store.erase(it);
                expired_count++;
            } else {
                ++it;
            }
        }
    }
}

bool matchPattern(const string& key, const string& pattern) {

    if (pattern == "*") return true;

    if (pattern.back() == '*') {

        string prefix = pattern.substr(0, pattern.size() - 1);

        return key.find(prefix) == 0;

    }

    return key == pattern;

}

int main() {
    thread cleaner(cleanup);
    cleaner.detach();

    string line;

    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);

        if (tokens.empty()) continue;

        string command = tokens[0];
        transform(command.begin(), command.end(), command.begin(), ::toupper);

        // 🔹 SET
        if (command == "SET") {
            if (tokens.size() < 3) {
                cout << "Error: Invalid SET\n";
                continue;
            }

            lock_guard<mutex> lock(mtx);

            string key = tokens[1];

string value = "";

long long expiry = -1;

// value build karo (EX se pehle tak)

int i = 2;

while (i < tokens.size()) {

    string temp = tokens[i];

    string upper = temp;

    transform(upper.begin(), upper.end(), upper.begin(), ::toupper);

    if (upper == "EX") break;

    if (!value.empty()) value += " ";

    value += temp;

    i++;
}

// EX handle karo   

        if (i < tokens.size()) {              

            string opt = tokens[i];

            transform(opt.begin(), opt.end(), opt.begin(), ::toupper);

            if (opt == "EX" && i + 1 < tokens.size()) {

                int seconds = stoi(tokens[i + 1]);

                expiry = now() + seconds;

            }

        }
            store[key] = {value, expiry};

            cout << "OK\n";
        }

            // 🔹 GET
        else if (command == "GET") {
            if (tokens.size() < 2) {
                cout << "Error: Invalid GET\n";
                continue;
            }

            lock_guard<mutex> lock(mtx);

            string key = tokens[1];

            auto it = store.find(key);
            if (it == store.end()) {
                cout << "(nil)\n";
            }
            else if (isExpired(key)) {
                store.erase(key);
                cout << "(nil)\n";
            }
            else {
                cout << it->second.value << "\n";
            }
        }

        // 🔹 DEL
        else if (command == "DEL") {
            if (tokens.size() < 2) {
                cout << "Error: Invalid DEL\n";
                continue;
            }

            lock_guard<mutex> lock(mtx);

            string key = tokens[1];

            if (store.find(key) == store.end()) {
                cout << "(nil)\n";
            } else {
                store.erase(key);
                cout << "OK\n";
            }
        }

        // 🔹 TTL
        else if (command == "TTL") {
            if (tokens.size() < 2) {
                cout << "Error: Invalid TTL\n";
                continue;
            }

            lock_guard<mutex> lock(mtx);

            string key = tokens[1];

            auto it = store.find(key);
            if (it == store.end()) {
                cout << -2 << "\n";
            }
            else if (it->second.expiry == -1) {
                cout << -1 << "\n";
            }
            else if (isExpired(key)) {
                store.erase(key);
                cout << -2 << "\n";
            }
            else {
                long long remaining = it->second.expiry - now();
                cout << max(0LL, remaining) << "\n";
            }
        }

        // 🔹 STATS
        else if (command == "STATS") {
            lock_guard<mutex> lock(mtx);

            cout << "Total keys: " << store.size() << "\n";
            cout << "Expired cleaned: " << expired_count << "\n";
            cout << "Memory approx: " << store.size() * sizeof(Entry) << " bytes\n";
        }

        // 🔹 KEYS
        else if (command == "KEYS") {
            if (tokens.size() < 2) {
                cout << "Error: Invalid KEYS\n";
                continue;
            }

            lock_guard<mutex> lock(mtx);

            string pattern = tokens[1];
            vector<string> matches;

            for (auto& p : store) {

                if (!isExpired(p.first) && matchPattern(p.first, pattern)) {

                    cout << p.first << " ";

                }

            }
            cout << "\n";
        }
        else if (command == "SAVE") {

            lock_guard<mutex> lock(mtx);

            ofstream file("snapshot.txt");

            for (auto& p : store) {
                if (!isExpired(p.first)) {
                    file << p.first << " "
                    << p.second.value << " "
                    << p.second.expiry << "\n";
                }
            }
            file.close();
            cout << "OK\n";
        }
        else if (command == "LOAD") {

        lock_guard<mutex> lock(mtx);

        ifstream file("snapshot.txt");

        string key, value;

        long long expiry;

        store.clear();

        while (file >> key >> value >> expiry) {

                store[key] = {value, expiry};
            }
            file.close();
            cout << "OK\n";

        }
        else if (command == "INCR") {

        if (tokens.size() < 2) {

            cout << "Error: Invalid INCR\n";

            continue;

        }

        lock_guard<mutex> lock(mtx);

        string key = tokens[1];

        if (store.find(key) == store.end()) {

            store[key] = {"1", -1};

            cout << 1 << "\n";

        } else {

            if (isExpired(key)) {

                store.erase(key);

                store[key] = {"1", -1};

                cout << 1 << "\n";

            } else {

                int val = stoi(store[key].value);

                val++;

                store[key].value = to_string(val);

                cout << val << "\n";

            }

        }

    }
    else if (command == "DECR") {

    if (tokens.size() < 2) {

        cout << "Error: Invalid DECR\n";

        continue;

    }

    lock_guard<mutex> lock(mtx);

    string key = tokens[1];

    if (store.find(key) == store.end()) {

        store[key] = {"-1", -1};

        cout << -1 << "\n";

    } else {

        if (isExpired(key)) {

            store.erase(key);

            store[key] = {"-1", -1};

            cout << -1 << "\n";

        } else {

            int val = stoi(store[key].value);

            val--;

            store[key].value = to_string(val);

            cout << val << "\n";

        }

    }

}

        else {
            cout << "Unknown command\n";
        }
    }

    return 0;
}