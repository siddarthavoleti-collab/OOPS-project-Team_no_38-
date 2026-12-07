#ifndef ERRORS_H
#define ERRORS_H

// Namespace groups error-reporting functions together to avoid name clashes.
namespace errors {
    void badHp();
    void badCoins();
    void badTile(char tile);
}

#endif