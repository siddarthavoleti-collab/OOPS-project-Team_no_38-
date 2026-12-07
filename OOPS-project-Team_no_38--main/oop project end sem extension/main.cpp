#include "environment.h"
#include "errors.h"

#include <exception> // Provides std::exception, the base class for all standard C++ exceptions.
#include <iostream>
#include <string>

using namespace std;

int main() {
    try {
        Environment game;
        string line;
        while (true) {
            cout << "Map size (3 to 7): ";
            if (!getline(cin, line)) return 0;

            // Validate single character between '3' and '7'.
            if (line.size() == 1 && line[0] >= '3' && line[0] <= '7') {
                cin.putback('\n');
                cin.putback(line[0]); // Pushes the digit back into cin so operator>> can read it.
                if (cin >> game) {
                    string discard;
                    getline(cin, discard); // Clears the leftover newline character from cin.
                    break;
                }
            }
            cout << "Enter a whole number from 3 to 7.\n";
        }
        game.play();
    } catch (const exception& error) {
        // Catches any thrown standard exception (e.g., invalid_argument, logic_error) cleanly.
        cerr << "Error: " << error.what() << '\n';
        return 1;
    }
    return 0;
}