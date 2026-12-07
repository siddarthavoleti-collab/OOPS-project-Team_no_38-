#include "errors.h"

#include <stdexcept>
#include <string>

using namespace std;

void errors::badHp() {
    throw invalid_argument("Maximum HP must be greater than zero.");
}

void errors::badCoins() {
    throw invalid_argument("Starting coins cannot be negative.");
}

void errors::badTile(char tile) {
    throw logic_error(string("Unknown map tile: ") + tile);
}
