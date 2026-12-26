#pragma once
#include <string>

namespace ik_calc {
    // Sendet eine Zeile an CON1 und wartet auf "OK".
    // false = Schreibfehler, "ERR" oder keine Antwort.
    bool send(const std::string& content);
}
