#include "errors.h"

#include <stdexcept> // Provides standard exception classes like invalid_argument and logic_error.
#include <string>

using namespace std;

void errors::badHp() {
    // Throws an exception when a caller passes an invalid HP value (0 or negative).
    throw invalid_argument("Maximum HP must be greater than zero.");
}

void errors::badCoins() {
    // Throws an exception when a trainer is initialized or loaded with negative coins.
    throw invalid_argument("Starting coins cannot be negative.");
}

void errors::badTile(char tile) {
    // Throws a logic_error if the map contains an unrecognized character tile.
    throw logic_error(string("Unknown map tile: ") + tile);
}