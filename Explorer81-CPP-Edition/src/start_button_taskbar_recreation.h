#pragma once

// The exact three-frame 50 x 41 Windows 8.1 Start sprite from
// Windows 7/8/8.1 Taskbar Recreation (GPL-3.0-or-later).
// Attribution and source URL: ../THIRD_PARTY_NOTICES.md
#include <windows.h>
#include <vector>

static constexpr char kWrp81StartPngBase64[] =
    "iVBORw0KGgoAAAANSUhEUgAAADIAAAB7CAYAAAA2aNMVAAADr0lEQVR4AexaMU7rQBCNUToaQJHQ"
    "vwGUv6WChluEgnsghLgHBbkFDVS0lHCDr0hRkoYukv+bAonY3mXeZnZjkUH74mQ9OzvvvZWM7d0b"
    "/JI/J9I3I90RdySTAr1ZWnVdV8AQ2AeOWb5FiaDAtWLx+wQ4B8Yo/AZ4AJ6AN4Bq5kRQFFPsO6p9"
    "Bh6BO0AIneH4B6BaEhFtsVVVTVGNWbHIFWw0EZAQ1ZrLIFRscGLrEzQRFLDxMkAO85ZCxLwIi4RO"
    "xEJFyxzuiKWaFrncEQsVLXPQjuBqrW5SqDq4EShjGdBEcGUPtVa/FNLqVHbIWAY0ESZ5yVgnUlJt"
    "zVzuiEalkjHuSEm1NXOlOHKFxLfABHgF/gFbbzQRXICFwD0qvwYugb/AKXABNEmiq0yjiUhZIFMD"
    "K+ATmAIfwAuwRhIXcXk+FSJp6mQSESETAsioSGJ8zEmapDkRFBhsJMlgnq4TRYl0FfDV1yT51a89"
    "9oaItuBQnBMJKbOtfndkW8qH5nVHQsoY9dNp9g4PD+vfAF9atPeZB7gjmQWm07sjtGQ/D6gRsgI+"
    "cUMmb4PxVd9KO9Is9gOlvgAT/Bt/DwLXOF4Oh0O56UK3vuUgoi52sVicAhfA1Xw+v10ulxMcX2ez"
    "WbE7RFWxUPcYRZoVG/MnxZHWMggVG5vY+hxNBEVvvAysSUg+mogM6iOcSN9ccUfckUwK7O7SYm6L"
    "RXwm/nusjGUQcaQ7DS6IlRaSQRvbjJOxDGgiTPKSsU6kpNqaudwRjUolY9yRkmpr5qIdwUXr8ejo"
    "6O7g4GCM49loNKI35GsKY2NoIphgjKcdN7gff8DxabVavYHcO/AMrJFEbLGWQkSKq/AxBPZBSDYF"
    "nOD7ObBGEkSnINdJ0trJVCKoOdhUJGNOppDMQSTIECfUJBFLtdJEYsU1ScZiW+f6RKRVHNPhRBi1"
    "SsS6IyVUZuZwRxi1BoP80e5Ifo25GdwRTq/80e5Ifo25GfrkSPNNMcWkNJFmsb5hoGlXqiMqZeV+"
    "Hk/ZfcNAU/XYb9oRKOwbBmKKbnqOdmTTCXONdyK5lE3N646kKpdr3O46gqfr6r30oj4T/z1Wxnaj"
    "u5d2BBdE3zDQraVNL+2IzbT2WZyIvaabZXRHNtPPfvTuOoKL1tq79JQ3sPZ+DAYpjqy9S4+9Zs5R"
    "cChnChHJVeHDNwzUdR3d+pGyXFMdgSFJTeWkLFc2e2kisfqaJGOxrXN9ItIqjulwIoxaJWLdkRIq"
    "M3PsuCOMVIVi/wMAAP//NyYHNQAAAAZJREFUAwBBxpDo33helAAAAABJRU5ErkJggg=="
;

// Same Base64-to-byte decoding approach used by Taskbar Recreation.
static std::vector<BYTE> Wrp81DecodeStartPngBase64(const char* text) {
    std::vector<BYTE> bytes;
    unsigned accumulator = 0;
    int bits = 0;
    for (const unsigned char* p = reinterpret_cast<const unsigned char*>(text);
         *p; ++p) {
        unsigned value;
        if (*p >= 'A' && *p <= 'Z') value = *p - 'A';
        else if (*p >= 'a' && *p <= 'z') value = *p - 'a' + 26;
        else if (*p >= '0' && *p <= '9') value = *p - '0' + 52;
        else if (*p == '+') value = 62;
        else if (*p == '/') value = 63;
        else if (*p == '=') break;
        else continue;
        accumulator = (accumulator << 6) | value;
        bits += 6;
        if (bits >= 8) {
            bits -= 8;
            bytes.push_back(static_cast<BYTE>((accumulator >> bits) & 255));
        }
    }
    return bytes;
}
