#include "errors.h"

<<<<<<< HEAD
#include <stdexcept> // Provides standard exception classes like invalid_argument and logic_error.
=======
#include <stdexcept>
>>>>>>> 02db15b4f8460bf6cac5a475e8082a428f4b2e5b
#include <string>

using namespace std;

void errors::badHp() {
<<<<<<< HEAD
    // Throws an exception when a caller passes an invalid HP value (0 or negative).
=======
>>>>>>> 02db15b4f8460bf6cac5a475e8082a428f4b2e5b
    throw invalid_argument("Maximum HP must be greater than zero.");
}

void errors::badCoins() {
<<<<<<< HEAD
    // Throws an exception when a trainer is initialized or loaded with negative coins.
=======
>>>>>>> 02db15b4f8460bf6cac5a475e8082a428f4b2e5b
    throw invalid_argument("Starting coins cannot be negative.");
}

void errors::badTile(char tile) {
<<<<<<< HEAD
    // Throws a logic_error if the map contains an unrecognized character tile.
    throw logic_error(string("Unknown map tile: ") + tile);
}
=======
    throw logic_error(string("Unknown map tile: ") + tile);
}
>>>>>>> 02db15b4f8460bf6cac5a475e8082a428f4b2e5b
