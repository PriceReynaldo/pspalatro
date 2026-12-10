#include "global.h"
#include <float.h>

struct Settings g_settings = {
    "Balatro.exe",
    8,
    4,
    3,
    0,
    5,
    2,
    2,
    2,
    false,
    true,
    false,
    false,
    2,
    1,
    10,
    10
};

struct GameState g_game_state;
struct Profile g_profile;

struct DeckType g_deck_types[DECK_TYPE_COUNT] = {
    { DECK_TYPE_RED,       "\xBA\xEC\xC5\xC6\xD7\xE9",       0, 0, { "+1 discard", "\xC3\xBF\xBB\xD8\xBA\xCF", "" }, "\xB3\xF5\xCA\xBC\xBD\xE2\xCB\xF8" },
    { DECK_TYPE_BLUE,      "\xC0\xB6\xC5\xC6\xD7\xE9",      0, 2, { "+1 hand", "\xC3\xBF\xBB\xD8\xBA\xCF", "" }, "\xB7\xA2\xCF\xD6 20 \xBC\xFE\xCE\xEF\xC6\xB7" },
    { DECK_TYPE_YELLOW,    "\xBB\xC6\xC5\xC6\xD7\xE9",    1, 2, { "\xB3\xF5\xCA\xBC\xD3\xB5\xD3\xD0", "\xB6\xEE\xCD\xE2 $10", "" }, "\xB7\xA2\xCF\xD6 50 \xBC\xFE\xCE\xEF\xC6\xB7" },
    { DECK_TYPE_GREEN,     "\xC2\xCC\xC5\xC6\xD7\xE9",     2, 2, { "$2/hand, $1/discard", "\xC3\xBB\xD3\xD0\xC0\xFB\xCF\xA2", "" }, "\xB7\xA2\xCF\xD6 75 \xBC\xFE\xCE\xEF\xC6\xB7" },
    { DECK_TYPE_BLACK,     "\xBA\xDA\xC5\xC6\xD7\xE9",     3, 2, { "+1 Joker slot", "-1 hand", "" }, "\xB7\xA2\xCF\xD6 100 \xBC\xFE\xCE\xEF\xC6\xB7" },
    { DECK_TYPE_MAGIC,     "\xC4\xA7\xB7\xA8\xC5\xC6\xD7\xE9",     0, 3, { "+1 consumable slot", "2 \xD5\xC5\xD3\xDE\xD5\xDF\xC5\xC6", "" }, "\xD3\xC3\xBA\xEC\xC5\xC6\xD7\xE9\xBB\xF1\xCA\xA4" },
    { DECK_TYPE_NEBULA,    "\xD0\xC7\xD4\xC6\xC5\xC6\xD7\xE9",    3, 0, { "\xCD\xFB\xD4\xB6\xBE\xB5\xD0\xA7\xB9\xFB", "-1 consumable slot", "" }, "\xD3\xC3\xC0\xB6\xC5\xC6\xD7\xE9\xBB\xF1\xCA\xA4" },
    { DECK_TYPE_GHOST,     "\xD3\xC4\xC1\xE9\xC5\xC6\xD7\xE9",     6, 2, { "\xBF\xAA\xBE\xD6\xB4\xF8\xD6\xE4\xCA\xF5", "\xC9\xCC\xB5\xEA\xD6\xD0\xB5\xC4\xBB\xC3\xC1\xE9\xC5\xC6", "" }, "\xD3\xC3\xBB\xC6\xC5\xC6\xD7\xE9\xBB\xF1\xCA\xA4" },
    { DECK_TYPE_ABANDONED, "\xB7\xCF\xC6\xFA\xC5\xC6\xD7\xE9", 3, 3, { "\xC3\xBB\xD3\xD0\xC8\xCB\xCD\xB7\xC5\xC6", "\xD4\xDA\xC5\xC6\xD7\xE9\xD6\xD0", "" }, "\xD3\xC3\xC2\xCC\xC5\xC6\xD7\xE9\xBB\xF1\xCA\xA4" },
    { DECK_TYPE_CHECKERED, "\xC6\xE5\xC5\xCC\xC5\xC6\xD7\xE9", 1, 3, { "26 \xD5\xC5\xBA\xDA\xCC\xD2", "26 \xD5\xC5\xBA\xEC\xCC\xD2", "" }, "\xD3\xC3\xBA\xDA\xC5\xC6\xD7\xE9\xBB\xF1\xCA\xA4" },
    { DECK_TYPE_ZODIAC,    "\xD0\xC7\xD7\xF9\xC5\xC6\xD7\xE9",    3, 4, { "\xC9\xCC\xC8\xCB\xD3\xC5\xBB\xDD\xC8\xAF", "\xC9\xD0\xCE\xB4\xD2\xC6\xD6\xB2", "" }, "\xD4\xDA\xBA\xEC\xB6\xC4\xD7\xA2\xBB\xF1\xCA\xA4" },
    { DECK_TYPE_PAINTED,   "\xB2\xCA\xBB\xE6\xC5\xC6\xD7\xE9",   4, 3, { "+2 hand size", "-1 Joker slot", "" }, "\xD4\xDA\xC2\xCC\xB6\xC4\xD7\xA2\xBB\xF1\xCA\xA4" },
    { DECK_TYPE_ANAGLYPH,  "\xC1\xA2\xCC\xE5\xC5\xC6\xD7\xE9",  2, 4, { "\xCB\xAB\xB1\xB6\xB1\xEA\xC7\xA9", "\xC9\xD0\xCE\xB4\xD2\xC6\xD6\xB2", "" }, "\xD4\xDA\xBA\xDA\xB6\xC4\xD7\xA2\xBB\xF1\xCA\xA4" },
    { DECK_TYPE_PLASMA,    "\xB5\xC8\xC0\xEB\xD7\xD3\xC5\xC6\xD7\xE9",    4, 2, { "Balance Chips/Mult", "\xC3\xA4\xD7\xA2\xB9\xE6\xC4\xA3 x2", "" }, "\xD3\xC3\xC0\xB6\xB6\xC4\xD7\xA2\xBB\xF1\xCA\xA4" },
    { DECK_TYPE_ERRATIC,   "\xBB\xEC\xC2\xD2\xC5\xC6\xD7\xE9",   2, 3, { "\xCB\xE6\xBB\xFA\xB5\xE3\xCA\xFD", "\xBA\xCD\xBB\xA8\xC9\xAB", "" }, "\xD4\xDA\xB3\xC8\xB6\xC4\xD7\xA2\xBB\xF1\xCA\xA4" }
};

static int g_new_run_deck_type = DECK_TYPE_RED;

char *g_card_suits[4] = {
    "\xBA\xEC\xCC\xD2",
    "\xC3\xB7\xBB\xA8",
    "\xB7\xBD\xBF\xE9",
    "\xBA\xDA\xCC\xD2"
};

struct BossBlindType g_boss_blind_types[BOSS_BLIND_COUNT] = {
    { BOSS_BLIND_HOOK,          "\xB9\xB3\xD7\xD3",       "\xC3\xBF\xCA\xD6\xC5\xC6\xBA\xF3\xCB\xE6\xBB\xFA\xC6\xFA\xB5\xF4 2 \xD5\xC5\xC5\xC6", "\xCB\xE6\xBB\xFA\xC6\xFA\xB5\xF4 2 \xD5\xC5", "\xCA\xD6\xC5\xC6\xBA\xF3\xB5\xC4\xC5\xC6", 1, 2.0f, 5, false },
    { BOSS_BLIND_OX,            "\xB9\xAB\xC5\xA3",         "\xD7\xEE\xB3\xA3\xB4\xF2\xB3\xF6\xB5\xC4\xC5\xC6\xD0\xCD\xBD\xAB\xBD\xF0\xC7\xAE\xC9\xE8\xCE\xAA $0", "\xD7\xEE\xB3\xA3\xD3\xC3\xB5\xC4\xCA\xD6\xC5\xC6", "\xBD\xAB\xBD\xF0\xC7\xAE\xC9\xE8\xCE\xAA $0", 6, 2.0f, 5, false },
    { BOSS_BLIND_HOUSE,         "\xB7\xBF\xD7\xD3",      "\xB5\xDA\xD2\xBB\xCA\xD6\xC5\xC6\xB1\xB3\xC3\xE6\xB3\xAF\xC9\xCF\xB3\xE9\xC8\xA1", "\xCA\xD7\xB4\xCE\xB3\xE9\xB5\xBD\xB5\xC4\xCA\xD6\xC5\xC6", "\xB1\xB3\xC3\xE6\xB3\xAF\xC9\xCF", 2, 2.0f, 5, false },
    { BOSS_BLIND_WALL,          "\xC7\xBD",       "\xB3\xAC\xB4\xF3\xC3\xA4\xD7\xA2", "\xB3\xAC\xB4\xF3", "\xC3\xA4\xD7\xA2", 2, 4.0, 5, false },
    { BOSS_BLIND_WHEEL,         "\xC2\xD6\xC5\xCC",      "\xC3\xBF 7 \xD5\xC5\xC5\xC6\xD3\xD0 1 \xD5\xC5\xB1\xB3\xC3\xE6\xB3\xAF\xC9\xCF\xB3\xE9\xB3\xF6", "\xC3\xBF 7 \xD5\xC5\xC5\xC6\xD3\xD0 1 \xD5\xC5", "\xB1\xB3\xC3\xE6\xB3\xAF\xC9\xCF\xB3\xE9\xC8\xA1", 2, 2.0f, 5, false },
    { BOSS_BLIND_ARM,           "\xCA\xD6\xB1\xDB",        "\xB4\xF2\xB3\xF6\xB5\xC4\xC5\xC6\xD0\xCD\xB5\xC8\xBC\xB6\xBD\xB5\xB5\xCD 1", "\xD2\xD1\xB4\xF2\xB3\xF6\xB5\xC4\xCA\xD6\xC5\xC6", "\xCA\xA7\xC8\xA5 1 \xBC\xB6", 2, 2.0f, 5, false },
    { BOSS_BLIND_CLUB,          "\xB9\xF7\xB0\xF4",       "\xCB\xF9\xD3\xD0\xC3\xB7\xBB\xA8\xC5\xC6\xB1\xBB\xCF\xF7\xC8\xF5", "\xCB\xF9\xD3\xD0\xC3\xB7\xBB\xA8\xC5\xC6", "\xB1\xBB\xCF\xF7\xC8\xF5", 1, 2.0f, 5, false },
    { BOSS_BLIND_FISH,          "\xD3\xE3",       "\xB3\xF6\xC5\xC6\xBA\xF3\xB3\xE9\xB5\xBD\xB5\xC4\xC5\xC6\xB1\xB3\xC3\xE6\xB3\xAF\xC9\xCF", "\xB1\xB3\xC3\xE6\xB3\xAF\xC9\xCF\xB3\xE9\xC8\xA1", "\xC3\xBF\xCA\xD6\xC5\xC6\xBA\xF3", 2, 2.0f, 5, false },
    { BOSS_BLIND_PSYCHIC,       "\xCD\xA8\xC1\xE9\xD5\xDF",    "\xB1\xD8\xD0\xEB\xB4\xF2\xB3\xF6 5 \xD5\xC5\xC5\xC6", "\xB1\xD8\xD0\xEB\xB4\xF2\xB3\xF6", "5 \xD5\xC5\xC5\xC6", 1, 2.0, 5, false },
    { BOSS_BLIND_GOAD,          "\xBC\xA4\xBD\xAB",       "\xCB\xF9\xD3\xD0\xBA\xDA\xCC\xD2\xC5\xC6\xB1\xBB\xCF\xF7\xC8\xF5", "\xCB\xF9\xD3\xD0\xBA\xDA\xCC\xD2\xC5\xC6", "\xB1\xBB\xCF\xF7\xC8\xF5", 1, 2.0f, 5, false },
    { BOSS_BLIND_WATER,         "\xCB\xAE",      "\xB3\xF5\xCA\xBC 0 \xB4\xCE\xC6\xFA\xC5\xC6", "\xB3\xF5\xCA\xBC\xD3\xB5\xD3\xD0", "0 \xB4\xCE\xC6\xFA\xC5\xC6", 2, 2.0f, 5, false },
    { BOSS_BLIND_WINDOW,        "\xB4\xB0\xBB\xA7",     "\xCB\xF9\xD3\xD0\xB7\xBD\xBF\xE9\xC5\xC6\xB1\xBB\xCF\xF7\xC8\xF5", "\xCB\xF9\xD3\xD0\xB7\xBD\xBF\xE9\xC5\xC6", "\xB1\xBB\xCF\xF7\xC8\xF5", 1, 2.0f, 5, false },
    { BOSS_BLIND_MANACLE,       "\xC1\xCD\xEE\xED",    "-1 hand size", "-1", "\xCA\xD6\xC5\xC6\xC9\xCF\xCF\xDE", 1, 2.0f, 5, false },
    { BOSS_BLIND_EYE,           "\xD1\xDB\xBE\xA6",        "\xB2\xBB\xC4\xDC\xD6\xD8\xB8\xB4\xC5\xC6\xD0\xCD", "\xB2\xBB\xBF\xC9\xD6\xD8\xB8\xB4", "\xC5\xC6\xD0\xCD", 3, 2.0f, 5, false },
    { BOSS_BLIND_MOUTH,         "\xD7\xEC",      "\xB1\xBE\xBB\xD8\xBA\xCF\xD6\xBB\xC4\xDC\xB4\xF2\xB3\xF6\xD2\xBB\xD6\xD6\xC5\xC6\xD0\xCD", "\xD6\xBB\xB3\xF6\xD2\xBB\xCA\xD6\xC5\xC6", "\xB1\xBE\xBB\xD8\xBA\xCF\xC0\xE0\xD0\xCD", 2, 2.0f, 5, false },
    { BOSS_BLIND_PLANT,         "\xD6\xB2\xCE\xEF",      "\xCB\xF9\xD3\xD0\xC8\xCB\xCD\xB7\xC5\xC6\xB1\xBB\xCF\xF7\xC8\xF5", "\xCB\xF9\xD3\xD0\xC8\xCB\xCD\xB7\xC5\xC6", "\xB1\xBB\xCF\xF7\xC8\xF5", 4, 2.0f, 5, false },
    { BOSS_BLIND_SERPENT,       "\xBE\xDE\xC9\xDF",    "\xC3\xBF\xCA\xD6\xC5\xC6\xBA\xF3\xD7\xDC\xCA\xC7\xB3\xE9 3 \xD5\xC5\xC5\xC6", "\xCA\xBC\xD6\xD5\xB3\xE9\xC8\xA1", "3 \xD5\xC5\xC5\xC6", 5, 2.0f, 5, false },
    { BOSS_BLIND_PILLAR,        "\xCA\xAF\xD6\xF9",     "\xB1\xBE\xB5\xD7\xD7\xA2\xB4\xF2\xB3\xF6\xB5\xC4\xC5\xC6\xB1\xBB\xCF\xF7\xC8\xF5", "\xD2\xD1\xB4\xF2\xB3\xF6\xB5\xC4\xC5\xC6", "\xB1\xBE\xB5\xD7\xD7\xA2\xB1\xBB\xCF\xF7\xC8\xF5", 1, 2.0f, 5, false },
    { BOSS_BLIND_NEEDLE,        "\xD5\xEB",     "\xD6\xBB\xC4\xDC\xB4\xF2\xB3\xF6 1 \xCA\xD6\xC5\xC6", "\xBD\xF6\xBF\xC9\xB4\xF2\xB3\xF6", "1 \xCA\xD6\xC5\xC6", 2, 1.0f, 5, false },
    { BOSS_BLIND_HEAD,          "\xCD\xB7\xC2\xAD",       "\xCB\xF9\xD3\xD0\xBA\xEC\xCC\xD2\xC5\xC6\xB1\xBB\xCF\xF7\xC8\xF5", "\xCB\xF9\xD3\xD0\xBA\xEC\xCC\xD2\xC5\xC6", "\xB1\xBB\xCF\xF7\xC8\xF5", 1, 2.0f, 5, false },
    { BOSS_BLIND_TOOTH,         "\xD1\xC0\xB3\xDD",      "\xC3\xBF\xB4\xF2\xB3\xF6\xD2\xBB\xD5\xC5\xC5\xC6\xCA\xA7\xC8\xA5 $1", "\xC3\xBF\xCA\xA7\xC8\xA5 $1", "\xB4\xF2\xB3\xF6\xB5\xC4\xC5\xC6", 3, 2.0f, 5, false },
    { BOSS_BLIND_FLINT,         "\xEC\xDD\xCA\xAF",      "\xBB\xF9\xB4\xA1\xB3\xEF\xC2\xEB\xBA\xCD\xB1\xB6\xC2\xCA\xBC\xF5\xB0\xEB", "Base Chips/Mult", "\xBC\xF5\xB0\xEB", 2, 2.0f, 5, false },
    { BOSS_BLIND_MARK,          "\xB1\xEA\xBC\xC7",       "\xC8\xCB\xCD\xB7\xC5\xC6\xB1\xB3\xC3\xE6\xB3\xAF\xC9\xCF\xB3\xE9\xC8\xA1", "\xB3\xE9\xB5\xBD\xB5\xC4\xC8\xCB\xCD\xB7\xC5\xC6", "\xB1\xB3\xC3\xE6\xB3\xAF\xC9\xCF", 2, 2.0f, 5, false },
    { BOSS_BLIND_AMBER_ACORN,   "\xE7\xFA\xE7\xEA\xCF\xF0\xB9\xFB",    "\xB7\xAD\xD7\xAA\xB2\xA2\xCF\xB4\xC5\xC6\xCB\xF9\xD3\xD0\xD0\xA1\xB3\xF3", "Flips/shuffles", "\xCB\xF9\xD3\xD0\xD0\xA1\xB3\xF3", 8, 2.0f, 8, true },
    { BOSS_BLIND_VERDANT_LEAF,  "\xB4\xE4\xD2\xB6",   "\xCB\xF9\xD3\xD0\xC5\xC6\xB1\xBB\xCF\xF7\xC8\xF5\xD6\xB1\xB5\xBD\xD0\xA1\xB3\xF3\xB1\xBB\xB3\xF6\xCA\xDB", "\xCB\xF9\xD3\xD0\xC5\xC6\xB1\xBB\xCF\xF7\xC8\xF5", "\xD6\xB1\xB5\xBD\xD0\xA1\xB3\xF3\xB1\xBB\xB3\xF6\xCA\xDB", 8, 2.0f, 8, true },
    { BOSS_BLIND_VIOLET_VESSEL, "\xD7\xCF\xC2\xDE\xC0\xBC\xC8\xDD\xC6\xF7",  "\xB3\xAC\xB4\xF3\xC3\xA4\xD7\xA2", "\xB7\xC7\xB3\xA3\xB4\xF3", "\xC3\xA4\xD7\xA2", 8, 6.0f, 8, true },
    { BOSS_BLIND_CRIMSON_HEART, "\xE7\xB3\xBA\xEC\xD6\xAE\xD0\xC4",  "\xC3\xBF\xCA\xD6\xC5\xC6\xCB\xE6\xBB\xFA\xBD\xFB\xD3\xC3\xD2\xBB\xB8\xF6\xD0\xA1\xB3\xF3", "\xCB\xE6\xBB\xFA\xD0\xA1\xB3\xF3", "\xC3\xBF\xCA\xD6\xC5\xC6\xBD\xFB\xD3\xC3", 8, 2.0f, 8, true },
    { BOSS_BLIND_CERULEAN_BELL, "\xC7\xE0\xC1\xE5",  "\xC7\xBF\xD6\xC6\xD1\xA1\xD4\xF1 1 \xD5\xC5\xC5\xC6", "\xC7\xBF\xD6\xC6\xD1\xA1\xD4\xF1 1 \xD5\xC5\xC5\xC6", "\xD2\xD1\xD1\xA1\xD4\xF1", 8, 2.0f, 8, true }
};

struct BlindTagType g_blind_tag_types[BLIND_TAG_COUNT] = {
    { "\xBA\xB1\xBC\xFB\xB1\xEA\xC7\xA9",     { "\xC9\xCC\xB5\xEA\xD3\xD0\xD2\xBB\xB8\xF6\xC3\xE2\xB7\xD1\xB5\xC4", "\xBA\xB1\xBC\xFB\xD0\xA1\xB3\xF3", "" }, 0, 0, 1 },
    { "\xCF\xA1\xD3\xD0\xB1\xEA\xC7\xA9",         { "\xC9\xCC\xB5\xEA\xD3\xD0\xD2\xBB\xB8\xF6\xC3\xE2\xB7\xD1\xB5\xC4", "\xCF\xA1\xD3\xD0 \xD0\xA1\xB3\xF3", "" }, 1, 0, 1 },
    { "\xB8\xBA\xC6\xAC\xB1\xEA\xC7\xA9",     { "\xCF\xC2\xB8\xF6\xC9\xCC\xB5\xEA\xBB\xF9\xB4\xA1\xB0\xE6", "\xD0\xA1\xB3\xF3\xC3\xE2\xB7\xD1\xC7\xD2", "\xB1\xE4\xCE\xAA\xB8\xBA\xC6\xAC" }, 2, 0, 2 },
    { "\xC9\xC1\xB2\xAD\xB1\xEA\xC7\xA9",         { "\xCF\xC2\xB8\xF6\xC9\xCC\xB5\xEA\xBB\xF9\xB4\xA1\xB0\xE6", "\xD0\xA1\xB3\xF3\xC3\xE2\xB7\xD1\xC7\xD2", "\xB1\xE4\xCE\xAA\xC9\xC1\xB2\xAD" }, 3, 0, 1 },
    { "\xC8\xAB\xCF\xA2\xB1\xEA\xC7\xA9",  { "\xCF\xC2\xB8\xF6\xC9\xCC\xB5\xEA\xBB\xF9\xB4\xA1\xB0\xE6", "\xD0\xA1\xB3\xF3\xC3\xE2\xB7\xD1\xC7\xD2", "\xB1\xE4\xCE\xAA\xC8\xAB\xCF\xA2" }, 0, 1, 1 },
    { "\xB6\xE0\xB2\xCA\xB1\xEA\xC7\xA9",   { "\xCF\xC2\xB8\xF6\xC9\xCC\xB5\xEA\xBB\xF9\xB4\xA1\xB0\xE6", "\xD0\xA1\xB3\xF3\xC3\xE2\xB7\xD1\xC7\xD2", "\xB1\xE4\xCE\xAA\xB6\xE0\xB2\xCA" }, 1, 1, 1 },
    { "\xCD\xB6\xD7\xCA\xB1\xEA\xC7\xA9",   { "\xBB\xF7\xB0\xDC\xBA\xF3", "Boss \xC3\xA4\xD7\xA2,", "\xBB\xF1\xB5\xC3 $25" }, 2, 1, 1 },
    { "\xD3\xC5\xBB\xDD\xC8\xAF\xB1\xEA\xC7\xA9",      { "\xCC\xED\xBC\xD3\xD2\xBB\xD5\xC5\xD3\xC5\xBB\xDD\xC8\xAF", "\xD6\xC1\xCF\xC2\xD2\xBB\xBC\xD2\xC9\xCC\xB5\xEA", "" }, 3, 1, 1 },
    { "Boss \xB1\xEA\xC7\xA9",         { "\xD6\xD8\xD6\xC0", "Boss Blind", "" }, 0, 2, 1 },
    { "\xB1\xEA\xD7\xBC\xB1\xEA\xC7\xA9",     { "\xB8\xF8\xD3\xE8\xD2\xBB\xB8\xF6\xC3\xE2\xB7\xD1", "\xBE\xDE\xD0\xCD\xB1\xEA\xD7\xBC\xB0\xFC", "" }, 1, 2, 2 },
    { "\xF7\xC8\xC1\xA6\xB1\xEA\xC7\xA9",        { "\xB8\xF8\xD3\xE8\xD2\xBB\xB8\xF6\xC3\xE2\xB7\xD1", "\xBE\xDE\xD0\xCD\xCB\xFE\xC2\xDE\xB0\xFC", "" }, 2, 2, 1 },
    { "\xC1\xF7\xD0\xC7\xB1\xEA\xC7\xA9",       { "\xB8\xF8\xD3\xE8\xD2\xBB\xB8\xF6\xC3\xE2\xB7\xD1", "\xBE\xDE\xD0\xCD\xCC\xEC\xBD\xE7\xB0\xFC", "" }, 3, 2, 2 },
    { "\xD0\xA1\xB3\xF3\xB1\xEA\xC7\xA9",      { "\xB8\xF8\xD3\xE8\xD2\xBB\xB8\xF6\xC3\xE2\xB7\xD1", "\xBE\xDE\xD0\xCD\xD0\xA1\xB3\xF3\xB0\xFC", "" }, 4, 2, 2 },
    { "\xCB\xB3\xCA\xD6\xB1\xEA\xC7\xA9",        { "\xC3\xBF\xB4\xF2\xB3\xF6\xB8\xF8\xD3\xE8 $1", "\xB1\xBE\xBE\xD6\xB5\xC4\xCA\xD6\xC5\xC6", "" }, 1, 3, 2 },
    { "\xC0\xAC\xBB\xF8\xB1\xEA\xC7\xA9",      { "\xC3\xBF\xD5\xC5\xCE\xB4\xCA\xB9\xD3\xC3\xB5\xC4\xB8\xF8 $1", "\xB1\xBE\xBE\xD6\xC6\xFA\xC5\xC6", "" }, 2, 3, 2 },
    { "\xBF\xD5\xC1\xE9\xB1\xEA\xC7\xA9",     { "\xB8\xF8\xD3\xE8\xD2\xBB\xB8\xF6\xC3\xE2\xB7\xD1", "\xBB\xC3\xC1\xE9\xB0\xFC", "" }, 3, 3, 2 },
    { "\xD3\xC5\xBB\xDD\xC8\xAF\xB1\xEA\xC7\xA9",       { "\xB3\xF5\xCA\xBC\xC5\xC6\xD3\xEB", "\xBD\xD3\xCF\xC2\xC0\xB4\xB5\xC4\xB2\xB9\xB3\xE4\xB0\xFC", "\xC9\xCC\xB5\xEA\xC3\xE2\xB7\xD1" }, 4, 0, 1 },
    { "\xCB\xAB\xB1\xB6\xB1\xEA\xC7\xA9",       { "\xB8\xF8\xD3\xE8\xD2\xBB\xD5\xC5\xB8\xB1\xB1\xBE", "\xCF\xC2\xD2\xBB\xB8\xF6\xD1\xA1\xD6\xD0\xB5\xC4\xB1\xEA\xC7\xA9", "\xB2\xBB\xBA\xAC\xCB\xAB\xB1\xB6\xB1\xEA\xC7\xA9" }, 5, 0, 1 },
    { "\xD4\xD3\xCB\xA3\xB1\xEA\xC7\xA9",       { "+3 hand size", "\xCF\xC2\xBB\xD8\xBA\xCF", "" }, 5, 1, 1 },
    { "D6 \xB1\xEA\xC7\xA9",           { "\xCF\xC2\xBC\xD2\xC9\xCC\xB5\xEA\xB5\xC4\xD6\xD8\xD6\xC0\xB4\xCE\xCA\xFD", "\xC6\xF0\xCA\xBC\xCE\xAA $0", "" }, 5, 3, 1 },
    { "\xB2\xB9\xBB\xF5\xB1\xEA\xC7\xA9",       { "\xD7\xEE\xB6\xE0\xB4\xB4\xBD\xA8 2", "\xC6\xD5\xCD\xA8\xD0\xA1\xB3\xF3", "\xB1\xD8\xD0\xEB\xD3\xD0\xBF\xD5\xCE\xBB" }, 4, 1, 2 },
    { "\xCB\xD9\xB6\xC8\xB1\xEA\xC7\xA9",        { "\xC3\xBF\xB4\xCE\xCC\xF8\xB9\xFD\xB8\xF8\xD3\xE8 $5", "\xB1\xBE\xBE\xD6\xB5\xC4\xC3\xA4\xD7\xA2", "" }, 0, 3, 1 },
    { "\xB9\xEC\xB5\xC0\xB1\xEA\xC7\xA9",      { "\xC9\xFD\xBC\xB6\xD2\xBB\xB8\xF6\xC5\xC6\xD0\xCD", "\xCC\xE1\xC9\xFD 3 \xBC\xB6", "" }, 5, 2, 2 },
    { "\xBE\xAD\xBC\xC3\xB1\xEA\xC7\xA9",      { "\xBD\xF0\xC7\xAE\xB7\xAD\xB1\xB6", "\xD7\xEE\xB6\xE0 $40", "" }, 4, 3, 1 }
};

char *g_poker_hand_names[GAME_POKER_HAND_COUNT] =
{
    "",                 // GAME_POKER_HAND_NONE
    "\xB8\xDF\xC5\xC6",        // GAME_POKER_HAND_HIGH_CARD
    "\xB6\xD4\xD7\xD3",             // GAME_POKER_HAND_PAIR
    "\xC1\xBD\xB6\xD4",         // GAME_POKER_HAND_TWO_PAIR
    "\xC8\xFD\xCC\xF5",  // GAME_POKER_HAND_THREE_OF_A_KIND
    "\xCB\xB3\xD7\xD3",         // GAME_POKER_HAND_STRAIGHT
    "\xCD\xAC\xBB\xA8",            // GAME_POKER_HAND_FLUSH
    "\xBA\xF9\xC2\xAB",       // GAME_POKER_HAND_FULL_HOUSE
    "\xCB\xC4\xCC\xF5",   // GAME_POKER_HAND_FOUR_OF_A_KIND
    "\xCD\xAC\xBB\xA8\xCB\xB3",   // GAME_POKER_HAND_STRAIGHT_FLUSH
    "\xCE\xE5\xCC\xF5",   // GAME_POKER_HAND_FIVE_OF_A_KIND
    "\xCD\xAC\xBB\xA8\xBA\xF9\xC2\xAB",      // GAME_POKER_HAND_FLUSH_HOUSE
    "\xCD\xAC\xBB\xA8\xCE\xE5\xCC\xF5"        // GAME_POKER_HAND_FLUSH_FIVE
};

struct JokerType g_joker_types[JOKER_TYPE_COUNT] = {
    { JOKER_TYPE_JOKER            ,"\xD0\xA1\xB3\xF3",                 2, JOKER_RARITY_COMMON,   true , 0, 0, { "#2+4#- \xB1\xB6\xC2\xCA", "", "", "", "", ""}},
    { JOKER_TYPE_GREEDY_JOKER     ,"\xCC\xB0\xC0\xB7\xD0\xA1\xB3\xF3",          5, JOKER_RARITY_COMMON,   true , 6, 1, { "\xB4\xF2\xB3\xF6\xB5\xC4\xC5\xC6\xB4\xF8 #5\xB7\xBD\xBF\xE9#-", "\xBB\xA8\xC9\xAB\xB8\xF8\xD3\xE8 #2+3#- \xB1\xB6\xC2\xCA", "\xBC\xC6\xB7\xD6\xCA\xB1", "", "", ""}},
    { JOKER_TYPE_LUSTY_JOKER      ,"\xBA\xC3\xC9\xAB\xD0\xA1\xB3\xF3",           5, JOKER_RARITY_COMMON,   true , 7, 1, { "\xB4\xF2\xB3\xF6\xB5\xC4#3\xBA\xEC\xCC\xD2#-\xC5\xC6", "\xBB\xA8\xC9\xAB\xB8\xF8\xD3\xE8 #2+3#- \xB1\xB6\xC2\xCA", "\xBC\xC6\xB7\xD6\xCA\xB1", "", "", ""}},
    { JOKER_TYPE_WRATHFUL_JOKER   ,"\xB7\xDF\xC5\xAD\xD0\xA1\xB3\xF3",        5, JOKER_RARITY_COMMON,   true , 8, 1, { "\xB4\xF2\xB3\xF6\xB5\xC4\xBA\xDA\xCC\xD2\xC5\xC6", "\xBB\xA8\xC9\xAB\xB8\xF8\xD3\xE8 #2+3#- \xB1\xB6\xC2\xCA", "\xBC\xC6\xB7\xD6\xCA\xB1", "", "", ""}},
    { JOKER_TYPE_GLUTTONOUS_JOKER ,"\xCC\xB0\xB3\xD4\xD0\xA1\xB3\xF3",      5, JOKER_RARITY_COMMON,   true , 9, 1, { "\xB4\xF2\xB3\xF6\xB5\xC4\xC3\xB7\xBB\xA8\xBF\xA8\xC5\xC6", "\xBB\xA8\xC9\xAB\xB8\xF8\xD3\xE8 #2+3#- \xB1\xB6\xC2\xCA", "\xBC\xC6\xB7\xD6\xCA\xB1", "", "", ""}},
    { JOKER_TYPE_JOLLY_JOKER      ,"\xBF\xEC\xC0\xD6\xD0\xA1\xB3\xF3",           3, JOKER_RARITY_COMMON,   true , 2, 0, { "#2+8#- \xB1\xB6\xC2\xCA,\xC8\xF4\xB4\xF2\xB3\xF6", "\xCA\xD6\xC5\xC6\xBA\xAC #5\xB6\xD4\xD7\xD3#-", "", "", "", ""}},
    { JOKER_TYPE_ZANY_JOKER       ,"\xBB\xAC\xBB\xFC\xD0\xA1\xB3\xF3",            4, JOKER_RARITY_COMMON,   true , 3, 0, { "#2+12#- \xB1\xB6\xC2\xCA\xC8\xF4\xB4\xF2\xB3\xF6", "\xCA\xD6\xC5\xC6\xB0\xFC\xBA\xAC", "#5\xC8\xFD\xCC\xF5#-", "", "", ""}},
    { JOKER_TYPE_MAD_JOKER        ,"\xB7\xE8\xBF\xF1\xD0\xA1\xB3\xF3",             4, JOKER_RARITY_COMMON,   true , 4, 0, { "#2+10#- \xB1\xB6\xC2\xCA,\xC8\xF4\xB4\xF2\xB3\xF6\xB5\xC4", "\xCA\xD6\xC5\xC6\xB0\xFC\xBA\xAC", "#5\xC1\xBD\xB6\xD4#-", "", "", ""}},
    { JOKER_TYPE_CRAZY_JOKER      ,"\xB7\xE8\xBF\xF1\xD0\xA1\xB3\xF3",           4, JOKER_RARITY_COMMON,   true , 5, 0, { "#2+12#- \xB1\xB6\xC2\xCA\xC8\xF4\xB4\xF2\xB3\xF6", "\xCA\xD6\xC5\xC6\xB0\xFC\xBA\xAC", "#5\xCB\xB3\xD7\xD3#-", "", "", ""}},
    { JOKER_TYPE_DROLL_JOKER      ,"\xBB\xAC\xBB\xFC\xD0\xA1\xB3\xF3",           4, JOKER_RARITY_COMMON,   true , 6, 0, { "#2+10#- \xB1\xB6\xC2\xCA,\xC8\xF4\xB4\xF2\xB3\xF6\xB5\xC4", "\xCA\xD6\xC5\xC6\xB0\xFC\xBA\xAC#5\xCD\xAC\xBB\xA8#-", "", "", "", ""}},
    { JOKER_TYPE_SLY_JOKER        ,"\xBD\xC6\xF7\xEF\xD0\xA1\xB3\xF3",             3, JOKER_RARITY_COMMON,   true , 0, 14,{ "#3+50#- \xB3\xEF\xC2\xEB,\xC8\xF4\xB4\xF2\xB3\xF6", "\xCA\xD6\xC5\xC6\xBA\xAC #5\xB6\xD4\xD7\xD3#-", "", "", "", ""}},
    { JOKER_TYPE_WILY_JOKER       ,"\xBD\xC6\xBB\xAB\xD0\xA1\xB3\xF3",            4, JOKER_RARITY_COMMON,   true , 1, 14,{ "#3+100#- \xB3\xEF\xC2\xEB\xC8\xF4\xB4\xF2\xB3\xF6", "\xCA\xD6\xC5\xC6\xB0\xFC\xBA\xAC", "#5\xC8\xFD\xCC\xF5#-", "", "", ""}},
    { JOKER_TYPE_CLEVER_JOKER     ,"\xBB\xFA\xC1\xE9\xD0\xA1\xB3\xF3",          4, JOKER_RARITY_COMMON,   true , 2, 14,{ "\xC8\xF4\xB4\xF2\xB3\xF6\xD4\xF2 #3+80#- \xB3\xEF\xC2\xEB", "\xCA\xD6\xC5\xC6\xB0\xFC\xBA\xAC", "#5\xC1\xBD\xB6\xD4#-", "", "", ""}},
    { JOKER_TYPE_DEVIOUS_JOKER    ,"\xBD\xC6\xD5\xA9\xD0\xA1\xB3\xF3",         4, JOKER_RARITY_COMMON,   true , 3, 14,{ "#3+100#- \xB3\xEF\xC2\xEB\xC8\xF4\xB4\xF2\xB3\xF6", "\xCA\xD6\xC5\xC6\xB0\xFC\xBA\xAC", "#5\xCB\xB3\xD7\xD3#-", "", "", ""}},
    { JOKER_TYPE_CRAFTY_JOKER     ,"\xBD\xC6\xD5\xA9\xD0\xA1\xB3\xF3",          4, JOKER_RARITY_COMMON,   true , 4, 14,{ "\xC8\xF4\xB4\xF2\xB3\xF6\xD4\xF2 #3+80#- \xB3\xEF\xC2\xEB", "\xCA\xD6\xC5\xC6\xB0\xFC\xBA\xAC#5\xCD\xAC\xBB\xA8#-", "", "", "", ""}},
    { JOKER_TYPE_HALF_JOKER       ,"\xB0\xEB\xB8\xF6\xD0\xA1\xB3\xF3",            5, JOKER_RARITY_COMMON,   true , 7, 0, { "\xC8\xF4\xB4\xF2\xB3\xF6 #2+20#- \xB1\xB6\xC2\xCA", "\xCA\xD6\xC5\xC6\xBA\xAC #53#- \xBB\xF2", "\xB8\xFC\xC9\xD9\xBF\xA8\xC5\xC6", "", "", ""}},
    { JOKER_TYPE_JOKER_STENCIL    ,"\xD0\xA1\xB3\xF3\xC4\xA3\xB0\xE5",         8, JOKER_RARITY_UNCOMMON, true , 2, 5, { "#1#cx1#- \xB1\xB6\xC2\xCA,\xC3\xBF", "\xBF\xD5\xB5\xC4 #5\xD0\xA1\xB3\xF3#- \xB2\xDB\xCE\xBB.", "\xBA\xAC\xD0\xA1\xB3\xF3\xC4\xA3\xB0\xE5", "", "(\xB5\xB1\xC7\xB0 #1#cx#j#-)", ""}},
    { JOKER_TYPE_FOUR_FINGERS     ,"\xCB\xC4\xD6\xB8",          7, JOKER_RARITY_UNCOMMON, false, 6, 6, { "\xCB\xF9\xD3\xD0 #5\xCD\xAC\xBB\xA8#- \xBA\xCD #5\xCB\xB3\xD7\xD3#-", "\xBF\xC9\xD3\xC34\xD5\xC5\xC5\xC6\xD7\xE9\xB3\xC9", "", "", "", ""}}, // NOT IMPLEMENTED
    { JOKER_TYPE_MIME             ,"\xC4\xA3\xB7\xC2\xD5\xDF",                  5, JOKER_RARITY_UNCOMMON, true , 4, 1, { "\xD6\xD8\xD0\xC2\xB4\xA5\xB7\xA2\xCB\xF9\xD3\xD0\xBF\xA8\xC5\xC6", "#5\xC1\xF4\xD4\xDA\xCA\xD6\xC5\xC6#- \xCA\xB1\xC4\xDC\xC1\xA6", "", "", "", ""}},
    { JOKER_TYPE_CREDIT_CARD      ,"\xD0\xC5\xD3\xC3\xBF\xA8",           1, JOKER_RARITY_COMMON,   true , 5, 1, { "\xD7\xEE\xB6\xE0\xB8\xBA\xD5\xAE #2-$20#-", "", "", "", "", ""}},
    { JOKER_TYPE_CEREMONIAL_DAGGER,"\xD2\xC7\xCA\xBD\xD8\xB0\xCA\xD7",     6, JOKER_RARITY_UNCOMMON, true , 5, 5, { "\xD1\xA1\xD6\xD0 #5\xC3\xA4\xD7\xA2#- \xCA\xB1,", "\xB4\xDD\xBB\xD9\xD0\xA1\xB3\xF3\xD6\xC1", "\xD3\xD2\xB2\xE0\xB2\xA2\xD3\xC0\xBE\xC3", "\xD4\xF6\xBC\xD3\xC6\xE4 #5\xCB\xAB\xB1\xB6#-", "\xCA\xDB\xBC\xDB\xBC\xD3\xB5\xBD #2\xB1\xB6\xC2\xCA#-", "\xA3\xA8\xB5\xB1\xC7\xB0 #2+#j#- \xB1\xB6\xC2\xCA\xA3\xA9"}},
    { JOKER_TYPE_BANNER           ,"\xC6\xEC\xD6\xC4",                5, JOKER_RARITY_COMMON,   true , 1, 2, { "\xC3\xBF\xD5\xC5 #3+30#- \xB3\xEF\xC2\xEB", "\xCA\xA3\xD3\xE0#5\xC6\xFA\xC5\xC6#-", "", "", "", ""}},
    { JOKER_TYPE_MYSTIC_SUMMIT    ,"\xC9\xF1\xC3\xD8\xE1\xDB\xB7\xE5",         5, JOKER_RARITY_COMMON,   true , 2, 2, { "#2+15#- \xB1\xB6\xC2\xCA\xB5\xB1", "#50#- \xB4\xCE\xC6\xFA\xC5\xC6\xCA\xA3\xD3\xE0", "", "", "", ""}},
    { JOKER_TYPE_MARBLE_JOKER     ,"\xB4\xF3\xC0\xED\xCA\xAF\xD0\xA1\xB3\xF3",          6, JOKER_RARITY_UNCOMMON, true , 3, 2, { "\xD4\xF6\xBC\xD3\xD2\xBB\xD5\xC5 #5\xCA\xAF\xCD\xB7#- \xBF\xA8\xC5\xC6", "\xB5\xBD\xC5\xC6\xD7\xE9\xCA\xB1", "\xD1\xA1\xD6\xD0 #5\xC3\xA4\xD7\xA2#- \xCA\xB1", "", "", ""}},
    { JOKER_TYPE_LOYALTY_CARD     ,"\xD6\xD2\xB3\xCF\xBF\xA8",          5, JOKER_RARITY_UNCOMMON, false, 4, 2, { "#c#1x4#- \xB1\xB6\xC2\xCA,\xC3\xBF", "\xD2\xD1\xB3\xF6 #56#- \xCA\xD6\xC5\xC6", "", "#j \xCA\xA3\xD3\xE0", "", ""}}, // NOT IMPLEMENTED
    { JOKER_TYPE_8_BALL           ,"8 \xBA\xC5\xC7\xF2",                5, JOKER_RARITY_COMMON,   false, 0, 5, { "#41/4#- \xB8\xC5\xC2\xCA\xC3\xBF\xB8\xF6", "\xB4\xF2\xB3\xF6 #58#- \xC0\xB4\xB4\xB4\xBD\xA8", "\xD2\xBB\xD5\xC5 #6\xCB\xFE\xC2\xDE#- \xBF\xA8\xC5\xC6\xBC\xC6\xB7\xD6\xCA\xB1", "", "", ""}}, // NOT IMPLEMENTED
    { JOKER_TYPE_MISPRINT         ,"\xD3\xA1\xCB\xA2\xB4\xED\xCE\xF3",              4, JOKER_RARITY_COMMON,   true , 6, 2, { "#2+0-23#- \xB1\xB6\xC2\xCA", "", "", "", "", ""}},
    { JOKER_TYPE_DUSK             ,"\xBB\xC6\xBB\xE8",                  5, JOKER_RARITY_UNCOMMON, true , 4, 7, { "\xD6\xD8\xD0\xC2\xB4\xA5\xB7\xA2\xCB\xF9\xD3\xD0\xB4\xF2\xB3\xF6\xB5\xC4", "#5\xD7\xEE\xD6\xD5#- \xCA\xD6\xC5\xC6\xD6\xD0\xB5\xC4\xC5\xC6", "\xB1\xBE\xBB\xD8\xBA\xCF\xB5\xC4 #5\xCA\xD6\xC5\xC6#-", "", "", ""}},
    { JOKER_TYPE_RAISED_FIST      ,"\xBE\xD9\xC8\xAD",           5, JOKER_RARITY_COMMON,   true , 8, 2, { "\xD4\xF6\xBC\xD3 #5\xCB\xAB\xB1\xB6#- \xB5\xE3\xCA\xFD", "\xB5\xE3\xCA\xFD#5\xD7\xEE\xB5\xCD#-\xB5\xC4", "\xC1\xF4\xD4\xDA\xCA\xD6\xC5\xC6\xB5\xC4\xC5\xC6", "\xD6\xC1\xB1\xB6\xC2\xCA", "", ""}},
    { JOKER_TYPE_CHAOS_THE_CLOWN  ,"\xBB\xEC\xE3\xE7\xD0\xA1\xB3\xF3",       4, JOKER_RARITY_COMMON,   true , 1, 0, { "#51#- \xB4\xCE\xC3\xE2\xB7\xD1 #4\xD6\xD8\xD6\xC0#- \xC3\xBF\xC9\xCC\xB5\xEA", "", "", "", "", ""}},
    { JOKER_TYPE_FIBONACCI        ,"\xEC\xB3\xB2\xA8\xC4\xC7\xC6\xF5",             8, JOKER_RARITY_UNCOMMON, true , 1, 5, { "\xC3\xBF\xD5\xC5\xB4\xF2\xB3\xF6\xB5\xC4#5A#-\xA1\xA2#52#-\xA1\xA2#53#-,", "#55#- \xBB\xF2 #58#- \xCC\xE1\xB9\xA9", "\xBC\xC6\xB7\xD6\xCA\xB1#2+8#- \xB1\xB6\xC2\xCA", "", "", ""}},
    { JOKER_TYPE_STEEL_JOKER      ,"\xB8\xD6\xCC\xFA\xD0\xA1\xB3\xF3",           7, JOKER_RARITY_UNCOMMON, false, 7, 2, { "\xC3\xBF\xD5\xC5\xB8\xF8\xD3\xE8#c#1x0.2#- \xB1\xB6\xC2\xCA", "#5\xB8\xD6\xCC\xFA\xC5\xC6#-\xD4\xDA\xC4\xE3\xB5\xC4", "#5\xCD\xEA\xD5\xFB\xC5\xC6\xD7\xE9#-", "(\xB5\xB1\xC7\xB0#c#1x#j#- \xB1\xB6\xC2\xCA)", "", ""}}, // NOT IMPLEMENTED
    { JOKER_TYPE_SCARY_FACE       ,"\xB9\xED\xC1\xB3",            4, JOKER_RARITY_COMMON,   true , 2, 3, { "\xB4\xF2\xB3\xF6\xB5\xC4 #5\xC8\xCB\xCD\xB7#- \xC5\xC6\xB8\xF8\xD3\xE8", " \xBC\xC6\xB7\xD6\xCA\xB1 #3+30#- \xB3\xEF\xC2\xEB", "", "", "", ""}},
    { JOKER_TYPE_ABSTRACT_JOKER   ,"\xB3\xE9\xCF\xF3\xD0\xA1\xB3\xF3",        4, JOKER_RARITY_COMMON,   true , 3, 3, { "\xC3\xBF\xD5\xC5 #2+3#- \xB1\xB6\xC2\xCA", "\xD0\xA1\xB3\xF3\xC5\xC6", "\xA3\xA8\xB5\xB1\xC7\xB0 #2+#j#- \xB1\xB6\xC2\xCA\xA3\xA9", "", "", ""}},
    { JOKER_TYPE_DELAYED_GRAT     ,"\xD1\xD3\xB3\xD9\xC2\xFA\xD7\xE3", 4, JOKER_RARITY_COMMON,   false, 4, 3, { "\xC3\xBF\xB4\xCE #5\xC6\xFA\xC5\xC6#- \xB5\xC3 #5$2#-", "\xC8\xF4\xCE\xB4\xCA\xB9\xD3\xC3\xC6\xFA\xC5\xC6", "\xB5\xBD\xBB\xD8\xBA\xCF\xBD\xE1\xCA\xF8\xCA\xB1", "", "", ""}}, // NOT IMPLEMENTED
    { JOKER_TYPE_HACK             ,"\xBA\xDA\xBF\xCD",                  6, JOKER_RARITY_UNCOMMON, true,  5, 2, { "\xD6\xD8\xD0\xC2\xB4\xA5\xB7\xA2\xC3\xBF\xD5\xC5\xB4\xF2\xB3\xF6\xB5\xC4", "#52#-\xA1\xA2#53#-\xA1\xA2#54#- \xBB\xF2 #55#-", "", "", "", ""}},
    { JOKER_TYPE_PAREIDOLIA       ,"\xBB\xC3\xCF\xEB\xD0\xD4\xB4\xED\xBE\xF5",            5, JOKER_RARITY_UNCOMMON, true , 6, 3, { "\xCB\xF9\xD3\xD0\xBF\xA8\xC5\xC6\xCA\xD3\xCE\xAA", "#5\xC8\xCB\xCD\xB7#-\xC5\xC6", "", "", "", ""}},
    { JOKER_TYPE_GROS_MICHEL      ,"\xB4\xF3\xC3\xD7\xD0\xAA\xB6\xFB",           5, JOKER_RARITY_COMMON,   true , 7, 6, { "#2+15#- \xB1\xB6\xC2\xCA", "#4\xC1\xF9\xB7\xD6\xD6\xAE\xD2\xBB#- \xBC\xB8\xC2\xCA,\xB4\xCB", "\xB1\xBB\xB4\xDD\xBB\xD9\xD3\xDA", "\xBB\xD8\xBA\xCF\xBD\xE1\xCA\xF8\xCA\xB1.", "", ""}},
    { JOKER_TYPE_EVEN_STEVEN      ,"\xC5\xBC\xCA\xFD\xCA\xB7\xB5\xD9\xCE\xC4",           4, JOKER_RARITY_COMMON,   true , 8, 3, { "\xB4\xF2\xB3\xF6\xB5\xC4\xC5\xC6\xB4\xF8", "#5\xC5\xBC\xCA\xFD#- \xB5\xE3\xCA\xFD\xB8\xF8\xD3\xE8", "\xBC\xC6\xB7\xD6\xCA\xB1 #2+4#- \xB1\xB6\xC2\xCA", "", "", ""}},
    { JOKER_TYPE_ODD_TODD         ,"\xB9\xC5\xB9\xD6\xCD\xD0\xB5\xC2",              4, JOKER_RARITY_COMMON,   true , 9, 3, { "\xB4\xF2\xB3\xF6\xB5\xC4\xC5\xC6\xB4\xF8", "#5\xC6\xE6\xCA\xFD#- \xB5\xE3\xCA\xFD\xCC\xE1\xB9\xA9", "\xBC\xC6\xB7\xD6\xCA\xB1 #3+31#- \xB3\xEF\xC2\xEB", "", "", ""}},
    { JOKER_TYPE_SCHOLAR          ,"\xD1\xA7\xD5\xDF",               4, JOKER_RARITY_COMMON,   true , 0, 4, { "\xB4\xF2\xB3\xF6\xB5\xC4 #5A#- \xC5\xC6\xCC\xE1\xB9\xA9", "#3+20#- \xB3\xEF\xC2\xEB\xBA\xCD", "\xBC\xC6\xB7\xD6\xCA\xB1 #2+4#- \xB1\xB6\xC2\xCA", "", "", ""}},
    { JOKER_TYPE_BUSINESS_CARD    ,"\xC3\xFB\xC6\xAC",         4, JOKER_RARITY_COMMON,   true , 1, 4, { "\xB4\xF2\xB3\xF6\xB5\xC4 #5\xC8\xCB\xCD\xB7#- \xC5\xC6\xD3\xD0", " #41/2#- \xB5\xC4\xBC\xB8\xC2\xCA", "\xBC\xC6\xB7\xD6\xCA\xB1\xB8\xF8 #5$2#-", "", "", ""}},
    { JOKER_TYPE_SUPERNOVA        ,"\xB3\xAC\xD0\xC2\xD0\xC7",             5, JOKER_RARITY_COMMON,   true , 2, 4, { "\xD4\xF6\xBC\xD3\xB4\xCE\xCA\xFD", "#5\xC5\xC6\xD0\xCD#- \xD2\xD1\xBE\xAD", "\xB1\xBE\xBE\xD6\xB3\xF6\xC5\xC6\xD7\xAA\xCE\xAA\xB1\xB6\xC2\xCA", "", "", ""}},
    { JOKER_TYPE_RIDE_THE_BUS     ,"\xB4\xEE\xB9\xAB\xBD\xBB",          6, JOKER_RARITY_COMMON,   true,  1, 6, { "\xB1\xBE\xD0\xA1\xB3\xF3\xBB\xF1\xB5\xC3", "\xC3\xBF #5\xC1\xAC\xD0\xF8#- \xCA\xD6\xC5\xC6\xB5\xC3 #2+1#- \xB1\xB6\xC2\xCA", "\xB3\xF6\xC5\xC6\xCA\xB1\xB2\xBB\xB4\xF8", "\xD2\xBB\xD5\xC5\xBC\xC6\xB7\xD6\xB5\xC4 #5\xC8\xCB\xCD\xB7#- \xBF\xA8\xC5\xC6", "\xA3\xA8\xB5\xB1\xC7\xB0 #2+#j#- \xB1\xB6\xC2\xCA\xA3\xA9", ""}},
    { JOKER_TYPE_SPACE_JOKER      ,"\xCC\xAB\xBF\xD5\xD0\xA1\xB3\xF3",           5, JOKER_RARITY_UNCOMMON, true , 3, 5, { "#41/4#- \xB8\xC5\xC2\xCA", "\xC9\xFD\xBC\xB6\xB5\xC8\xBC\xB6", "\xB4\xF2\xB3\xF6\xB5\xC4#5\xC5\xC6\xD0\xCD#-", "", "", ""}},
    { JOKER_TYPE_EGG              ,"\xB5\xB0",                   4, JOKER_RARITY_COMMON,   false, 0, 10,{ "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "", "", ""}}, // NOT IMPLEMENTED
    { JOKER_TYPE_BURGLAR          ,"\xB5\xC1\xD4\xF4",               6, JOKER_RARITY_UNCOMMON, true , 1, 10,{ "\xD1\xA1\xD6\xD0 #5\xC3\xA4\xD7\xA2#- \xCA\xB1,", " \xBB\xF1\xB5\xC3 #3+3#- \xB3\xF6\xC5\xC6\xB4\xCE\xCA\xFD\xBA\xCD", "\xCA\xA7\xC8\xA5 #5\xCB\xF9\xD3\xD0\xC6\xFA\xC5\xC6#-", "", "", ""}},
    { JOKER_TYPE_BLACKBOARD       ,"\xBA\xDA\xB0\xE5",            6, JOKER_RARITY_UNCOMMON, false, 2, 10,{ "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "", "", ""}}, // NOT IMPLEMENTED
    { JOKER_TYPE_RUNNER           ,"\xC5\xDC\xD5\xDF",                5, JOKER_RARITY_COMMON,   false, 3, 10,{ "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "", "", ""}}, // NOT IMPLEMENTED
    { JOKER_TYPE_ICE_CREAM        ,"\xB1\xF9\xE4\xBF\xC1\xDC",             5, JOKER_RARITY_COMMON,   true , 4, 10,{ "#3+#j#- \xB3\xEF\xC2\xEB", "#3-5#- \xB3\xEF\xC2\xEB\xD3\xC3\xD3\xDA", "\xC3\xBF\xD5\xC5\xB4\xF2\xB3\xF6\xB5\xC4\xCA\xD6\xC5\xC6", "", "", ""}},
    { JOKER_TYPE_DNA              ,"DNA",                   8, JOKER_RARITY_RARE,     true , 5, 10,{ "\xC8\xF4\xB1\xBE\xBB\xD8\xBA\xCF #5\xB5\xDA\xD2\xBB\xCA\xD6\xC5\xC6#- \xD3\xD0", "\xBD\xF6\xD3\xD0 #51#- \xD5\xC5\xC5\xC6,\xCC\xED\xBC\xD3", "\xD3\xC0\xBE\xC3\xB8\xB4\xD6\xC6\xC8\xEB\xC5\xC6\xD7\xE9", "\xB2\xA2\xB3\xE9\xB5\xBD#5\xCA\xD6\xC5\xC6#-", "", ""}},
    { JOKER_TYPE_SPLASH           ,"\xB7\xC9\xBD\xA6",                3, JOKER_RARITY_COMMON,   true , 6, 10,{ "\xC3\xBF\xD5\xC5 #5\xB4\xF2\xB3\xF6\xB5\xC4\xC5\xC6#-", "\xBC\xC6\xC8\xEB\xBC\xC6\xB7\xD6", "", "", "", ""}},
    { JOKER_TYPE_BLUE_JOKER       ,"\xC0\xB6\xC9\xAB\xD0\xA1\xB3\xF3",            5, JOKER_RARITY_COMMON,   true,  7, 10,{ "\xC3\xBF\xB8\xF6\xB5\xC3 #3+2#- \xB3\xEF\xC2\xEB", "\xD4\xDA #5\xC5\xC6\xD7\xE9#- \xD6\xD0\xCA\xA3\xD3\xE0\xBF\xA8\xC5\xC6", "", "(\xB5\xB1\xC7\xB0 #3+#j#- \xB3\xEF\xC2\xEB)", "", ""}},
    { JOKER_TYPE_SIXTH_SENSE      ,"\xB5\xDA\xC1\xF9\xB8\xD0",           6, JOKER_RARITY_UNCOMMON, false, 8, 10,{ "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "", "", ""}}, // NOT IMPLEMENTED
    { JOKER_TYPE_CONSTELLATION    ,"\xD0\xC7\xD7\xF9",         6, JOKER_RARITY_UNCOMMON, false, 9, 10,{ "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "", "", ""}}, // NOT IMPLEMENTED
    { JOKER_TYPE_HIKER            ,"\xCD\xBD\xB2\xBD\xD5\xDF",                 5, JOKER_RARITY_UNCOMMON, true,  0, 11,{ "\xC3\xBF\xD5\xC5\xB4\xF2\xB3\xF6\xB5\xC4 #5\xBF\xA8\xC5\xC6#-", "\xD3\xC0\xBE\xC3\xBB\xF1\xB5\xC3", "\xBC\xC6\xB7\xD6\xCA\xB1#2+5#- \xB3\xEF\xC2\xEB", "", "", ""}},
    { JOKER_TYPE_FACELESS_JOKER   ,"\xCE\xDE\xC1\xB3\xD0\xA1\xB3\xF3",        4, JOKER_RARITY_COMMON,   true , 1, 11,{ "\xC8\xF4#53#-\xD2\xD4\xC9\xCF\xBB\xF1\xB5\xC3#5$5#-", "#5\xC8\xCB\xCD\xB7\xC5\xC6#-\xBE\xF9", "\xC6\xFA\xB5\xF4\xCA\xB1", "\xCD\xAC\xCA\xB1", "", ""}},
    { JOKER_TYPE_GREEN_JOKER      ,"\xC2\xCC\xC9\xAB\xD0\xA1\xB3\xF3",           4, JOKER_RARITY_COMMON,   true , 2, 11,{ "\xC3\xBF\xCA\xD6\xB3\xF6\xC5\xC6 #2+1#- \xB1\xB6\xC2\xCA", "\xC3\xBF\xB4\xCE\xC6\xFA\xC5\xC6 #2-1#- \xB1\xB6\xC2\xCA", "\xA3\xA8\xB5\xB1\xC7\xB0 #2+#j#- \xB1\xB6\xC2\xCA\xA3\xA9", "", "", ""}},
    { JOKER_TYPE_SUPERPOSITION    ,"\xB5\xFE\xBC\xD3\xCC\xAC",         4, JOKER_RARITY_COMMON,   true , 3, 11,{ "\xC9\xFA\xB3\xC9\xD2\xBB\xD5\xC5 #6\xCB\xFE\xC2\xDE#- \xBF\xA8", "\xC8\xF4\xC5\xC6\xD0\xCD\xB0\xFC\xBA\xAC", "\xD2\xBB\xD5\xC5 #5A#- \xBA\xCD #5\xCB\xB3\xD7\xD3#-", "", "", ""}},
    { JOKER_TYPE_TO_DO_LIST       ,"\xB4\xFD\xB0\xEC\xC7\xE5\xB5\xA5",            4, JOKER_RARITY_COMMON,   true , 4, 11,{ "\xBB\xF1\xB5\xC3 #5$4#- \xC8\xF4", " \xC5\xC6\xD0\xCD\xCA\xC7", "#5#j#-", "", "\xA3\xA8\xC6\xCB\xBF\xCB\xC5\xC6\xD0\xCD\xB8\xC4\xB1\xE4", "\xBB\xD8\xBA\xCF\xBD\xE1\xCA\xF8\xCA\xB1\xA3\xA9"}},
    { JOKER_TYPE_CAVENDISH        ,"\xBF\xA8\xCE\xC4\xB5\xCF\xCA\xB2",             4, JOKER_RARITY_COMMON,   true , 5, 11,{ "#c#1x3#- \xB1\xB6\xC2\xCA", "#41/1000#- \xB8\xC5\xC2\xCA\xB4\xCB", "\xBF\xA8\xC5\xC6\xB1\xBB\xB4\xDD\xBB\xD9", "\xD4\xDA\xBB\xD8\xBA\xCF\xBD\xE1\xCA\xF8\xCA\xB1", "", ""}},
    { JOKER_TYPE_CARD_SHARP       ,"\xC0\xCF\xC7\xA7",            6, JOKER_RARITY_UNCOMMON, false, 6, 11,{ "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "", "", ""}}, // NOT IMPLEMENTED
    { JOKER_TYPE_RED_CARD         ,"\xBA\xEC\xC5\xC6",              5, JOKER_RARITY_COMMON,   false, 7, 11,{ "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "", "", ""}}, // NOT IMPLEMENTED
    { JOKER_TYPE_MADNESS          ,"\xB7\xE8\xBF\xF1",               7, JOKER_RARITY_UNCOMMON, false, 8, 11,{ "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "", "", ""}}, // NOT IMPLEMENTED
    { JOKER_TYPE_SQUARE_JOKER     ,"\xB7\xBD\xD0\xCE\xD0\xA1\xB3\xF3",          4, JOKER_RARITY_COMMON,   false, 9, 11,{ "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "", "", ""}}, // NOT IMPLEMENTED
    { JOKER_TYPE_SEANCE           ,"\xBD\xB5\xC9\xF1\xBB\xE1",                6, JOKER_RARITY_UNCOMMON, false, 0, 12,{ "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "", "", ""}}, // NOT IMPLEMENTED
    { JOKER_TYPE_RIFF_RAFF        ,"\xCE\xDA\xBA\xCF\xD6\xAE\xD6\xDA",             6, JOKER_RARITY_COMMON,   true , 1, 12,{ "\xD1\xA1\xD6\xD0 #5\xC3\xA4\xD7\xA2#- \xCA\xB1,", " \xB4\xB4\xBD\xA8 #52#- \xD5\xC5 #3\xC6\xD5\xCD\xA8#- #5\xD0\xA1\xB3\xF3#-", "", "", "", ""}},
    { JOKER_TYPE_VAMPIRE          ,"\xCE\xFC\xD1\xAA\xB9\xED",               7, JOKER_RARITY_UNCOMMON, false, 2, 12,{ "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "", "", ""}}, // NOT IMPLEMENTED
    { JOKER_TYPE_SHORTCUT         ,"\xBD\xDD\xBE\xB6",              7, JOKER_RARITY_UNCOMMON, false, 3, 12,{ "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "", "", ""}}, // NOT IMPLEMENTED
    { JOKER_TYPE_HOLOGRAM         ,"\xC8\xAB\xCF\xA2",              7, JOKER_RARITY_UNCOMMON, false, 4, 12,{ "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "", "", ""}}, // NOT IMPLEMENTED
    { JOKER_TYPE_VAGABOND         ,"\xC1\xF7\xC0\xCB\xD5\xDF",              8, JOKER_RARITY_RARE,     true , 5, 12,{ "\xC9\xFA\xB3\xC9\xD2\xBB\xD5\xC5 #6\xCB\xFE\xC2\xDE#- \xBF\xA8", "\xC8\xF4\xB4\xF2\xB3\xF6\xB4\xCB\xCA\xD6\xC5\xC6", "\xB3\xD6\xD3\xD0 #5$4#- \xBB\xF2\xB8\xFC\xC9\xD9", "", "", ""}},
    { JOKER_TYPE_BARON            ,"\xC4\xD0\xBE\xF4",                 8, JOKER_RARITY_RARE,     true , 6, 12,{ "\xC3\xBF\xD5\xC5\xB3\xD6\xD3\xD0\xB5\xC4 #5\xB9\xFA\xCD\xF5#-", "\xCA\xD6\xC5\xC6\xD6\xD0\xB8\xF8", "#c#1x1.5#- \xB1\xB6\xC2\xCA", "", "", ""}},
    { JOKER_TYPE_CLOUD_9          ,"\xBE\xC5\xCF\xF6",               7, JOKER_RARITY_UNCOMMON, false, 7, 12,{ "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "", "", ""}}, // NOT IMPLEMENTED
    { JOKER_TYPE_ROCKET           ,"\xBB\xF0\xBC\xFD",                6, JOKER_RARITY_UNCOMMON, true , 8, 12,{ "\xBB\xD8\xBA\xCF\xBD\xE1\xCA\xF8\xBB\xF1\xB5\xC3 #5$#j#-", "\xBB\xD8\xBA\xCF\xBD\xE1\xCA\xF8\xCA\xB1.\xCA\xD5\xD2\xE6", "\xD4\xF6\xBC\xD3 #5$2#-", "\xB5\xB1 #5Boss \xC3\xA4\xD7\xA2#- \xCA\xB1", "\xB1\xBB\xBB\xF7\xB0\xDC", ""}},
    { JOKER_TYPE_OBELISK          ,"\xB7\xBD\xBC\xE2\xB1\xAE",               8, JOKER_RARITY_RARE,     false, 9, 12,{ "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "", "", ""}}, // NOT IMPLEMENTED
    { JOKER_TYPE_MIDAS_MASK       ,"\xC2\xF5\xB4\xEF\xCB\xB9\xC3\xE6\xBE\xDF",            7, JOKER_RARITY_UNCOMMON, true , 0, 13,{ "\xCB\xF9\xD3\xD0\xB4\xF2\xB3\xF6\xB5\xC4 #5\xC8\xCB\xCD\xB7#- \xBF\xA8\xC5\xC6", "\xB1\xE4\xCE\xAA #5\xBB\xC6\xBD\xF0#- \xBF\xA8\xC5\xC6", "\xBC\xC6\xB7\xD6\xCA\xB1", "", "", ""}},
    { JOKER_TYPE_LUCHADOR         ,"\xCB\xA4\xBD\xC7\xCA\xD6",              5, JOKER_RARITY_UNCOMMON, false, 1, 13,{ "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "", "", ""}}, // NOT IMPLEMENTED
    { JOKER_TYPE_PHOTOGRAPH       ,"\xD5\xD5\xC6\xAC",            5, JOKER_RARITY_COMMON,   true , 2, 13,{ "\xCA\xD7\xB4\xCE\xB4\xF2\xB3\xF6\xB5\xC4#5\xC8\xCB\xCD\xB7#-", "\xBF\xA8\xC5\xC6\xB8\xF8\xD3\xE8 #c#1x2#- \xB1\xB6\xC2\xCA", "\xBC\xC6\xB7\xD6\xCA\xB1", "", "", ""}},
    { JOKER_TYPE_GIFT_CARD        ,"\xC0\xF1\xC8\xAF",             6, JOKER_RARITY_UNCOMMON, false, 3, 13,{ "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "", "", ""}}, // NOT IMPLEMENTED
    { JOKER_TYPE_TURTLE_BEAN      ,"\xB9\xEA\xB6\xB9",           6, JOKER_RARITY_UNCOMMON, false, 4, 13,{ "#5+5#- \xCA\xD6\xC5\xC6\xC9\xCF\xCF\xDE,", "\xBC\xF5\xC9\xD9 #21#-", "\xC3\xBF\xBB\xD8\xBA\xCF", "", "", ""}}, // NOT IMPLEMENTED
    { JOKER_TYPE_EROSION          ,"\xC7\xD6\xCA\xB4",               6, JOKER_RARITY_UNCOMMON, false, 5, 13,{ "#2+4#- \xB1\xB6\xC2\xCA\xC3\xBF", "\xCF\xC2\xB7\xBD\xB5\xC4\xC5\xC6", "#5[\xC5\xC6\xD7\xE9\xB3\xF5\xCA\xBC\xD5\xC5\xCA\xFD]#-", "\xD4\xDA\xC4\xE3\xB5\xC4\xD5\xFB\xB8\xB1\xC5\xC6\xD7\xE9\xD6\xD0", "\xA3\xA8\xB5\xB1\xC7\xB0 #2+#j#- \xB1\xB6\xC2\xCA\xA3\xA9", ""}}, // NOT IMPLEMENTED
    { JOKER_TYPE_RESERVED_PARKING ,"\xC3\xFB\xB3\xC6",                  5, JOKER_RARITY_UNCOMMON, false, 1, 13,{ "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "", "", ""}}, // NOT IMPLEMENTED
    { JOKER_TYPE_MAIL_IN_REBATE   ,"\xC3\xFB\xB3\xC6",                  5, JOKER_RARITY_UNCOMMON, false, 1, 13,{ "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "", "", ""}}, // NOT IMPLEMENTED
    { JOKER_TYPE_TO_THE_MOON      ,"\xB7\xC9\xCF\xF2\xD4\xC2\xC7\xF2",           5, JOKER_RARITY_UNCOMMON, true , 8, 13,{ "\xB6\xEE\xCD\xE2\xBB\xF1\xB5\xC3#5$1#-", "\xB5\xC4\xC0\xFB\xCF\xA2,\xC3\xBF", "\xC3\xBF\xD3\xB5\xD3\xD0 #5$5#-", "\xBB\xD8\xBA\xCF\xBD\xE1\xCA\xF8\xCA\xB1", "", ""}},
    { JOKER_TYPE_HALLUCINATION    ,"\xC3\xFB\xB3\xC6",                  5, JOKER_RARITY_UNCOMMON, false, 1, 13,{ "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "", "", ""}}, // NOT IMPLEMENTED
    { JOKER_TYPE_FORTUNE_TELLER   ,"\xC3\xFB\xB3\xC6",                  5, JOKER_RARITY_UNCOMMON, false, 1, 13,{ "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "", "", ""}}, // NOT IMPLEMENTED
    { JOKER_TYPE_JUGGLER          ,"\xD4\xD3\xCB\xA3\xD5\xDF",               4, JOKER_RARITY_COMMON,   true , 0,  1,{ "#5+1#- \xCA\xD6\xC5\xC6\xC9\xCF\xCF\xDE", "", "", "", "", ""}},
    { JOKER_TYPE_DRUNKARD         ,"\xD7\xED\xBA\xBA",              4, JOKER_RARITY_COMMON,   true , 1,  1,{ "#2+1#- \xC6\xFA\xC5\xC6", "\xC3\xBF\xBB\xD8\xBA\xCF", "", "", "", ""}},
    { JOKER_TYPE_STONE_JOKER      ,"\xC3\xFB\xB3\xC6",                  5, JOKER_RARITY_UNCOMMON, false, 1, 13,{ "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "", "", ""}}, // NOT IMPLEMENTED
    { JOKER_TYPE_GOLDEN_JOKER     ,"\xBB\xC6\xBD\xF0\xD0\xA1\xB3\xF3",          6, JOKER_RARITY_COMMON,   true,  9,  2,{ "\xBB\xF1\xB5\xC3 #5$4#-", "\xBB\xD8\xBA\xCF\xBD\xE1\xCA\xF8\xCA\xB1", "", "", "", ""}},
    { JOKER_TYPE_LUCKY_CAT        ,"\xD0\xD2\xD4\xCB\xC3\xA8",             6, JOKER_RARITY_UNCOMMON, false, 5, 14,{ "\xB1\xBE\xD0\xA1\xB3\xF3\xBB\xF1\xB5\xC3", "#c#1x0.25#- \xB1\xB6\xC2\xCA\xC3\xBF\xB4\xCE", "\xD2\xBB\xD5\xC5 #5\xD0\xD2\xD4\xCB#- \xBF\xA8\xC5\xC6", "#4\xB3\xC9\xB9\xA6#-\xB4\xA5\xB7\xA2", "(\xB5\xB1\xC7\xB0#c#1x#j#- \xB1\xB6\xC2\xCA)", ""}},
    { JOKER_TYPE_BASEBALL_CARD    ,"\xC3\xFB\xB3\xC6",                  5, JOKER_RARITY_UNCOMMON, false, 1, 13,{ "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "", "", ""}}, // NOT IMPLEMENTED
    { JOKER_TYPE_BULL             ,"\xB9\xAB\xC5\xA3",                  6, JOKER_RARITY_UNCOMMON, true , 7, 14,{ "\xC3\xBF\xB8\xF6\xB5\xC3 #3+2#- \xB3\xEF\xC2\xEB", "\xC4\xE3\xD3\xD0 #5$1#-", "(\xB5\xB1\xC7\xB0 #3+#j#- \xB3\xEF\xC2\xEB)", "", "", ""}},
    { JOKER_TYPE_DIET_COLA        ,"\xC3\xFB\xB3\xC6",                  5, JOKER_RARITY_UNCOMMON, false, 1, 13,{ "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "", "", ""}}, // NOT IMPLEMENTED
    { JOKER_TYPE_TRADING_CARD     ,"\xC3\xFB\xB3\xC6",                  5, JOKER_RARITY_UNCOMMON, false, 1, 13,{ "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "", "", ""}}, // NOT IMPLEMENTED
    { JOKER_TYPE_FLASH_CARD       ,"\xC3\xFB\xB3\xC6",                  5, JOKER_RARITY_UNCOMMON, false, 1, 13,{ "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "", "", ""}}, // NOT IMPLEMENTED
    { JOKER_TYPE_POPCORN          ,"\xB1\xAC\xC3\xD7\xBB\xA8",               5, JOKER_RARITY_COMMON,   true , 1, 15,{ "#2+#j#- \xB1\xB6\xC2\xCA", "#2-4#- \xB1\xB6\xC2\xCA\xC3\xBF", "\xB1\xBE\xBB\xD8\xBA\xCF\xD2\xD1\xB4\xF2\xB3\xF6", "", "", ""}},
    { JOKER_TYPE_SPARE_TROUSERS   ,"\xB1\xB8\xD3\xC3\xBF\xE3\xD7\xD3",        6, JOKER_RARITY_UNCOMMON, true , 4, 15,{ "\xB1\xBE\xD0\xA1\xB3\xF3\xBB\xF1\xB5\xC3", "#2+2#- \xB1\xB6\xC2\xCA,\xC8\xF4\xB3\xF6\xC5\xC6", "\xBA\xAC #5\xC1\xBD\xB6\xD4#-", "\xA3\xA8\xB5\xB1\xC7\xB0 #2+#j#- \xB1\xB6\xC2\xCA\xA3\xA9", "", ""}},
    { JOKER_TYPE_ANCIENT_JOKER    ,"\xD4\xB6\xB9\xC5\xD0\xA1\xB3\xF3",         8, JOKER_RARITY_RARE,     true , 7, 15,{ "\xC3\xBF\xD5\xC5\xB4\xF2\xB3\xF6\xB5\xC4\xC5\xC6\xB4\xF8", "#5#j#- \xCC\xE1\xB9\xA9", "\xBC\xC6\xB7\xD6\xCA\xB1#c#1x1.5#- \xB1\xB6\xC2\xCA", "", "(\xBB\xA8\xC9\xAB\xB8\xC4\xB1\xE4\xD3\xDA", "\xBB\xD8\xBA\xCF\xBD\xE1\xCA\xF8\xCA\xB1)"}},
    { JOKER_TYPE_RAMEN            ,"\xC3\xFB\xB3\xC6",                  5, JOKER_RARITY_UNCOMMON, false, 1, 13,{ "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "", "", ""}}, // NOT IMPLEMENTED
    { JOKER_TYPE_WALKIE_TALKIE    ,"\xB6\xD4\xBD\xB2\xBB\xFA",         4, JOKER_RARITY_COMMON,   true , 8, 15,{ "\xC3\xBF\xD5\xC5\xB4\xF2\xB3\xF6\xB5\xC4 #510#- \xBB\xF2 #54#-", "\xB8\xF8 #3+10#- \xB3\xEF\xC2\xEB\xBA\xCD", "\xBC\xC6\xB7\xD6\xCA\xB1 #2+4#- \xB1\xB6\xC2\xCA", "", "", ""}},
    { JOKER_TYPE_SELTZER          ,"\xC3\xFB\xB3\xC6",                  5, JOKER_RARITY_UNCOMMON, false, 1, 13,{ "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "", "", ""}}, // NOT IMPLEMENTED
    { JOKER_TYPE_CASTLE           ,"\xC3\xFB\xB3\xC6",                  5, JOKER_RARITY_UNCOMMON, false, 1, 13,{ "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "", "", ""}}, // NOT IMPLEMENTED
    { JOKER_TYPE_SMILEY_FACE      ,"\xD0\xA6\xC1\xB3",           4, JOKER_RARITY_COMMON,   true,  6, 15,{ "\xB4\xF2\xB3\xF6\xB5\xC4 #5\xC8\xCB\xCD\xB7#- \xC5\xC6", "\xB8\xF8\xD3\xE8 #2+5#- \xB1\xB6\xC2\xCA", "\xBC\xC6\xB7\xD6\xCA\xB1", "", "", ""}},
    { JOKER_TYPE_CAMPFIRE         ,"\xC3\xFB\xB3\xC6",                  5, JOKER_RARITY_UNCOMMON, false, 1, 13,{ "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "", "", ""}}, // NOT IMPLEMENTED
    { JOKER_TYPE_GOLDEN_TICKET    ,"\xBD\xF0\xC6\xB1",         5, JOKER_RARITY_COMMON,   false, 5,  3,{ "\xB4\xF2\xB3\xF6\xB5\xC4 #5\xBB\xC6\xBD\xF0#- \xBF\xA8\xC5\xC6", "\xBC\xC6\xB7\xD6\xCA\xB1\xBB\xF1\xB5\xC3 #5$4#-", "", "", "", ""}},
    { JOKER_TYPE_MR_BONES         ,"\xC3\xFB\xB3\xC6",                  5, JOKER_RARITY_UNCOMMON, false, 1, 13,{ "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "", "", ""}}, // NOT IMPLEMENTED
    { JOKER_TYPE_ACROBAT          ,"\xD4\xD3\xBC\xBC\xD1\xDD\xD4\xB1",               6, JOKER_RARITY_UNCOMMON, true,  2,  1,{ "#1#cx3#- \xB1\xB6\xC2\xCA,\xB5\xB1", "#5\xD7\xEE\xBA\xF3\xCA\xD6\xC5\xC6#-", "\xBB\xD8\xBA\xCF\xB5\xC4", "", "", ""}},
    { JOKER_TYPE_SOCK_AND_BUSKIN  ,"\xCF\xB2\xBE\xE7\xD3\xEB\xB1\xAF\xBE\xE7",       6, JOKER_RARITY_UNCOMMON, true,  3,  1,{ "\xD6\xD8\xD0\xC2\xB4\xA5\xB7\xA2\xCB\xF9\xD3\xD0\xB4\xF2\xB3\xF6\xB5\xC4", "#5\xC8\xCB\xCD\xB7#-\xC5\xC6", "", "", "", ""}},
    { JOKER_TYPE_SWASHBUCKLER     ,"\xC0\xCB\xBD?\xCD",          4, JOKER_RARITY_COMMON,   true,  9,  5,{ "\xD4\xF6\xBC\xD3\xB3\xF6\xCA\xDB\xBC\xDB\xD6\xB5", "\xCB\xF9\xD3\xD0\xC6\xE4\xCB\xFB\xD3\xB5\xD3\xD0\xB5\xC4", "#5\xD0\xA1\xB3\xF3#- \xCC\xE1\xC9\xFD\xB1\xB6\xC2\xCA", "", "\xA3\xA8\xB5\xB1\xC7\xB0 #2+#j#- \xB1\xB6\xC2\xCA\xA3\xA9", ""}},
    { JOKER_TYPE_TROUBADOUR       ,"\xD2\xF7\xD3\xCE\xCA\xAB\xC8\xCB",             6, JOKER_RARITY_UNCOMMON, true,  0,  2,{ "#5+2#- \xCA\xD6\xC5\xC6\xC9\xCF\xCF\xDE,", "#3-1#- \xCA\xD6\xC5\xC6\xC3\xBF\xBB\xD8\xBA\xCF", "", "", "", ""}},
    { JOKER_TYPE_CERTIFICATE      ,"\xC3\xFB\xB3\xC6",                  5, JOKER_RARITY_UNCOMMON, false, 1, 13,{ "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "", "", ""}}, // NOT IMPLEMENTED
    { JOKER_TYPE_SMEARED_JOKER    ,"\xCD\xBF\xC4\xA8\xD0\xA1\xB3\xF3",         7, JOKER_RARITY_UNCOMMON, true , 4,  6,{ "#5\xBA\xEC\xD0\xC4#- \xBA\xCD #5\xB7\xBD\xBF\xE9#-", "\xCA\xD3\xCE\xAA\xCD\xAC\xD2\xBB\xBB\xA8\xC9\xAB,", "#5\xBA\xDA\xCC\xD2#- \xBA\xCD #5\xC3\xB7\xBB\xA8#-", "\xCA\xD3\xCE\xAA\xCD\xAC\xD2\xBB\xBB\xA8\xC9\xAB", "", ""}},
    { JOKER_TYPE_THROWBACK        ,"\xC3\xFB\xB3\xC6",                  5, JOKER_RARITY_UNCOMMON, false, 1, 13,{ "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "", "", ""}}, // NOT IMPLEMENTED
    { JOKER_TYPE_HANGING_CHAD     ,"\xD0\xFC\xB9\xD2\xD6\xBD\xD0\xBC",          4, JOKER_RARITY_COMMON  , true , 9,  6,{ "\xD6\xD8\xD0\xC2\xB4\xA5\xB7\xA2 #5\xD7\xEE\xCF\xC8#- \xB4\xF2\xB3\xF6\xB5\xC4", "\xBC\xC6\xB7\xD6\xCA\xB1\xCA\xB9\xD3\xC3\xB5\xC4\xBF\xA8\xC5\xC6", "#52#- \xB4\xCE\xB6\xEE\xCD\xE2", "", "", ""}},
    { JOKER_TYPE_ROUGH_GEM        ,"\xB4\xD6\xB2\xDA\xB1\xA6\xCA\xAF",             7, JOKER_RARITY_UNCOMMON, true , 9,  7,{ "\xB4\xF2\xB3\xF6\xB5\xC4\xC5\xC6\xB4\xF8", "#5\xB7\xBD\xBF\xE9#-\xBB\xA8\xC9\xAB\xBB\xF1\xB5\xC3", "#5$1#- \xBC\xC6\xB7\xD6\xCA\xB1 ", "", "", ""}},
    { JOKER_TYPE_BLOODSTONE       ,"\xD1\xAA\xCA\xAF",            7, JOKER_RARITY_UNCOMMON, true , 0,  8,{ "#4\xB6\xFE\xB7\xD6\xD6\xAE\xD2\xBB#- \xBC\xB8\xC2\xCA", "\xB4\xF2\xB3\xF6\xB5\xC4\xB4\xF8\xD3\xD0", "#5\xBA\xEC\xD0\xC4#- \xBB\xA8\xC9\xAB\xCC\xE1\xB9\xA9", "\xBC\xC6\xB7\xD6\xCA\xB1 #1#cx1.5#- \xB1\xB6\xC2\xCA", "", ""}},
    { JOKER_TYPE_ARROWHEAD        ,"\xBC\xFD\xEF\xDF",             7, JOKER_RARITY_UNCOMMON, true , 1,  8,{ "\xB4\xF2\xB3\xF6\xB5\xC4\xC5\xC6\xB4\xF8", "#5\xBA\xDA\xCC\xD2#- \xBB\xA8\xC9\xAB\xB8\xF8\xD3\xE8", "\xBC\xC6\xB7\xD6\xCA\xB1 #3+50#- \xB3\xEF\xC2\xEB", "", "", ""}},
    { JOKER_TYPE_ONYX_AGATE       ,"\xBA\xDA\xC2\xEA\xE8\xA7",            7, JOKER_RARITY_UNCOMMON, true , 2,  8,{ "\xB4\xF2\xB3\xF6\xB5\xC4\xC5\xC6\xB4\xF8", "#5\xC3\xB7\xBB\xA8#- \xBB\xA8\xC9\xAB\xB8\xF8", "\xBC\xC6\xB7\xD6\xCA\xB1 #2+7#- \xB1\xB6\xC2\xCA", "", "", ""}},
    { JOKER_TYPE_GLASS_JOKER      ,"\xC3\xFB\xB3\xC6",                  5, JOKER_RARITY_UNCOMMON, false, 1, 13,{ "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "", "", ""}}, // NOT IMPLEMENTED
    { JOKER_TYPE_SHOWMAN          ,"\xC3\xFB\xB3\xC6",                  5, JOKER_RARITY_UNCOMMON, false, 1, 13,{ "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "", "", ""}}, // NOT IMPLEMENTED
    { JOKER_TYPE_FLOWERPOT        ,"\xC3\xFB\xB3\xC6",                  5, JOKER_RARITY_UNCOMMON, false, 1, 13,{ "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "", "", ""}}, // NOT IMPLEMENTED
    { JOKER_TYPE_BLUEPRINT        ,"\xC0\xB6\xCD\xBC",            10, JOKER_RARITY_RARE,     true , 0,  3,{ "\xB8\xB4\xD6\xC6\xC6\xE4\xC4\xDC\xC1\xA6", "\xD3\xD2\xB2\xE0\xB5\xC4 #5\xD0\xA1\xB3\xF3#-", "", "", "", ""}},
    { JOKER_TYPE_WEE_JOKER        ,"\xC3\xFB\xB3\xC6",                  5, JOKER_RARITY_UNCOMMON, false, 1, 13,{ "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "", "", ""}}, // NOT IMPLEMENTED
    { JOKER_TYPE_MERRY_ANDY       ,"\xBF\xEC\xC0\xD6\xB0\xB2\xB5\xCF",            7, JOKER_RARITY_UNCOMMON, false, 8,  0,{ "#2+3#- \xC6\xFA\xC5\xC6,\xC3\xBF", "\xBB\xD8\xBA\xCF,", "#2-1#- \xCA\xD6\xC5\xC6\xC9\xCF\xCF\xDE", "", "", ""}},
    { JOKER_TYPE_OOPS_ALL_6S      ,"\xB0\xA5\xD1\xBD!\xC8\xAB\xCA\xC76",          4, JOKER_RARITY_UNCOMMON, true , 5,  6,{ "\xCB\xF9\xD3\xD0 #5\xC1\xD0\xB3\xF6#- \xB7\xAD\xB1\xB6", "\xB8\xC5\xC2\xCA", "", "", "", ""}},
    { JOKER_TYPE_THE_IDOL         ,"\xC3\xFB\xB3\xC6",                  5, JOKER_RARITY_UNCOMMON, false, 1, 13,{ "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "", "", ""}}, // NOT IMPLEMENTED
    { JOKER_TYPE_SEEING_DOUBLE    ,"\xC3\xFB\xB3\xC6",                  5, JOKER_RARITY_UNCOMMON, false, 1, 13,{ "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "", "", ""}}, // NOT IMPLEMENTED
    { JOKER_TYPE_MATADOR          ,"\xC3\xFB\xB3\xC6",                  5, JOKER_RARITY_UNCOMMON, false, 1, 13,{ "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "", "", ""}}, // NOT IMPLEMENTED
    { JOKER_TYPE_HIT_THE_ROAD     ,"\xC3\xFB\xB3\xC6",                  5, JOKER_RARITY_UNCOMMON, false, 1, 13,{ "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "", "", ""}}, // NOT IMPLEMENTED
    { JOKER_TYPE_THE_DUO          ,"\xCB\xAB\xD7\xD3",               8, JOKER_RARITY_RARE,     true,  5,  4,{ "#1#cx2#- \xB1\xB6\xC2\xCA,\xC8\xF4\xB4\xF2\xB3\xF6", "\xCA\xD6\xC5\xC6\xBA\xAC #5\xB6\xD4\xD7\xD3#-", "", "", "", ""}},
    { JOKER_TYPE_THE_TRIO         ,"\xC8\xFD\xC8\xCB\xD7\xE9",              8, JOKER_RARITY_RARE,     true,  6,  4,{ "\xC8\xF4\xB4\xF2\xB3\xF6\xD4\xF2 #1#cx3#- \xB1\xB6\xC2\xCA", "\xCA\xD6\xC5\xC6\xB0\xFC\xBA\xAC", "#5\xC8\xFD\xCC\xF5#-", "", "", ""}},
    { JOKER_TYPE_THE_FAMILY       ,"\xBC\xD2\xD7\xE5",            8, JOKER_RARITY_RARE,     true,  7,  4,{ "#1#cx4#- \xB1\xB6\xC2\xCA,\xC8\xF4\xB4\xF2\xB3\xF6", "\xCA\xD6\xC5\xC6\xB0\xFC\xBA\xAC", "#5\xCB\xC4\xCC\xF5#-", "", "", ""}},
    { JOKER_TYPE_THE_ORDER        ,"\xD6\xC8\xD0\xF2",             8, JOKER_RARITY_RARE,     true,  8,  4,{ "\xC8\xF4\xB4\xF2\xB3\xF6\xD4\xF2 #1#cx3#- \xB1\xB6\xC2\xCA", "\xCA\xD6\xC5\xC6\xB0\xFC\xBA\xAC", "#5\xCB\xB3\xD7\xD3#-", "", "", ""}},
    { JOKER_TYPE_THE_TRIBE        ,"\xB2\xBF\xC2\xE4",             8, JOKER_RARITY_RARE,     true,  9,  4,{ "#1#cx2#- \xB1\xB6\xC2\xCA,\xC8\xF4\xB4\xF2\xB3\xF6", "\xCA\xD6\xC5\xC6\xB0\xFC\xBA\xAC", "#5\xCD\xAC\xBB\xA8#-", "", "", ""}},
    { JOKER_TYPE_STUNTMAN         ,"\xCC\xD8\xBC\xBC\xD1\xDD\xD4\xB1",              7, JOKER_RARITY_RARE,     true,  8,  6,{ "#3+250#- \xB3\xEF\xC2\xEB,", "#5-2#- \xCA\xD6\xC5\xC6\xC9\xCF\xCF\xDE", "", "", "", ""}},
    { JOKER_TYPE_INVISIBLE_JOKER  ,"\xC3\xFB\xB3\xC6",                  5, JOKER_RARITY_UNCOMMON, false, 1, 13,{ "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "", "", ""}}, // NOT IMPLEMENTED
    { JOKER_TYPE_BRAINSTORM       ,"\xCD\xB7\xC4\xD4\xB7\xE7\xB1\xA9",           10, JOKER_RARITY_RARE,     true,  7,  7,{ "\xB8\xB4\xD6\xC6\xC6\xE4\xC4\xDC\xC1\xA6", "\xD7\xEE\xD7\xF3\xB5\xC4 #5\xD0\xA1\xB3\xF3#-", "", "", "", ""}},
    { JOKER_TYPE_SATELLITE        ,"\xC3\xFB\xB3\xC6",                  5, JOKER_RARITY_UNCOMMON, false, 1, 13,{ "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "", "", ""}}, // NOT IMPLEMENTED
    { JOKER_TYPE_SHOOT_THE_MOON   ,"\xC3\xFB\xB3\xC6",                  5, JOKER_RARITY_UNCOMMON, false, 1, 13,{ "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "", "", ""}}, // NOT IMPLEMENTED
    { JOKER_TYPE_DRIVERS_LICENSE  ,"\xC3\xFB\xB3\xC6",                  5, JOKER_RARITY_UNCOMMON, false, 1, 13,{ "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "", "", ""}}, // NOT IMPLEMENTED
    { JOKER_TYPE_CARTOMANCER      ,"\xC3\xFB\xB3\xC6",                  5, JOKER_RARITY_UNCOMMON, false, 1, 13,{ "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "", "", ""}}, // NOT IMPLEMENTED
    { JOKER_TYPE_ASTRONOMER       ,"\xC3\xFB\xB3\xC6",                  5, JOKER_RARITY_UNCOMMON, false, 1, 13,{ "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "", "", ""}}, // NOT IMPLEMENTED
    { JOKER_TYPE_BURNT_JOKER      ,"\xC3\xFB\xB3\xC6",                  5, JOKER_RARITY_UNCOMMON, false, 1, 13,{ "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "", "", ""}}, // NOT IMPLEMENTED
    { JOKER_TYPE_BOOTSTRAPS       ,"\xC3\xFB\xB3\xC6",                  5, JOKER_RARITY_UNCOMMON, false, 1, 13,{ "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "", "", ""}}, // NOT IMPLEMENTED
    { JOKER_TYPE_CANIO            ,"\xC3\xFB\xB3\xC6",                  5, JOKER_RARITY_UNCOMMON, false, 1, 13,{ "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "", "", ""}}, // NOT IMPLEMENTED
    { JOKER_TYPE_TRIBOULET        ,"\xC3\xFB\xB3\xC6",                  5, JOKER_RARITY_UNCOMMON, false, 1, 13,{ "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "", "", ""}}, // NOT IMPLEMENTED
    { JOKER_TYPE_YORICK           ,"\xC3\xFB\xB3\xC6",                  5, JOKER_RARITY_UNCOMMON, false, 1, 13,{ "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "", "", ""}}, // NOT IMPLEMENTED
    { JOKER_TYPE_CHICOT           ,"\xC3\xFB\xB3\xC6",                  5, JOKER_RARITY_UNCOMMON, false, 1, 13,{ "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "", "", ""}}, // NOT IMPLEMENTED
    { JOKER_TYPE_PARKEO           ,"\xC3\xFB\xB3\xC6",                  5, JOKER_RARITY_UNCOMMON, false, 1, 13,{ "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "\xB2\xE2\xCA\xD4", "", "", ""}}  // NOT IMPLEMENTED
};

struct PlanetType g_planet_types[PLANET_TYPE_COUNT] = {
    { PLANET_TYPE_PLUTO   , "\xDA\xA4\xCD\xF5\xD0\xC7",    GAME_POKER_HAND_HIGH_CARD,       1, 10, 8, 3},
    { PLANET_TYPE_MERCURY , "\xCB\xAE\xD0\xC7",  GAME_POKER_HAND_PAIR,            1, 15, 0, 3},
    { PLANET_TYPE_URANUS  , "\xCC\xEC\xCD\xF5\xD0\xC7",   GAME_POKER_HAND_TWO_PAIR,        1, 20, 6, 3},
    { PLANET_TYPE_VENUS   , "\xCE\xAC\xC4\xC9\xCB\xB9",    GAME_POKER_HAND_THREE_OF_A_KIND, 2, 20, 1, 3},
    { PLANET_TYPE_SATURN  , "\xCD\xC1\xD0\xC7",   GAME_POKER_HAND_STRAIGHT,        4, 30, 5, 3},
    { PLANET_TYPE_JUPITER , "\xC4\xBE\xD0\xC7",  GAME_POKER_HAND_FLUSH,           2, 15, 4, 3},
    { PLANET_TYPE_EARTH   , "\xB5\xD8\xC7\xF2",    GAME_POKER_HAND_FULL_HOUSE,      2, 25, 2, 3},
    { PLANET_TYPE_MARS    , "\xBB\xF0\xD0\xC7",     GAME_POKER_HAND_FOUR_OF_A_KIND,  3, 30, 3, 3},
    { PLANET_TYPE_NEPTUNE , "\xBA\xA3\xCD\xF5\xD0\xC7",  GAME_POKER_HAND_STRAIGHT_FLUSH,  4, 40, 7, 3},
    { PLANET_TYPE_PLANET_X, "X\xD0\xD0\xD0\xC7", GAME_POKER_HAND_FIVE_OF_A_KIND,  3, 35, 9, 2},
    { PLANET_TYPE_CERES    ,"\xB9\xC8\xC9\xF1\xD0\xC7",    GAME_POKER_HAND_FLUSH_HOUSE,     4, 40, 8, 2},
    { PLANET_TYPE_ERIS     ,"\xB6\xF2\xC0\xEF\xCB\xB9",     GAME_POKER_HAND_FLUSH_FIVE,      3, 50, 3, 2}
};

struct TarotType g_tarot_types[TAROT_TYPE_COUNT] = {
    { TAROT_TYPE_FOOL         , "\xD3\xDE\xD5\xDF",             0, 0, 0, 0, { "\xB8\xB4\xD6\xC6\xD2\xBB\xD5\xC5", "\xC9\xCF\xD2\xBB\xD5\xC5\xCB\xFE\xC2\xDE\xBB\xF2", "\xCA\xB9\xD3\xC3\xD0\xC7\xC7\xF2\xC5\xC6\xCA\xB1.", "(#5#t#-)" } },
    { TAROT_TYPE_MAGICIAN     , "\xC4\xA7\xCA\xF5\xCA\xA6",         1, 2, 1, 0, { "\xC7\xBF\xBB\xAF #52#- \xD5\xC5\xD1\xA1\xB6\xA8", "\xC5\xC6\xB1\xE4\xCE\xAA #5\xD0\xD2\xD4\xCB\xC5\xC6#-", "", "" } },
    { TAROT_TYPE_PRIESTESS    , "\xC5\xAE\xBC\xC0\xCB\xBE",   0, 0, 2, 0, { "\xC9\xFA\xB3\xC9\xD6\xC1\xB6\xE0 #52#- \xD5\xC5\xCB\xE6\xBB\xFA", "\xD0\xC7\xC7\xF2\xBF\xA8", "", "" } },
    { TAROT_TYPE_EMPRESS      , "\xC5\xAE\xBB\xCA",          1, 2, 3, 0, { "\xC7\xBF\xBB\xAF #52#- \xD5\xC5\xD1\xA1\xB6\xA8", "\xBF\xA8\xC5\xC6\xB1\xE4\xB3\xC9\xB1\xB6\xC2\xCA\xC5\xC6", "", "" } },
    { TAROT_TYPE_EMPEROR      , "\xBB\xCA\xB5\xDB",          0, 0, 4, 0, { "\xD7\xEE\xB6\xE0\xC9\xFA\xB3\xC9", "#52#- \xD5\xC5\xCB\xE6\xBB\xFA #6\xCB\xFE\xC2\xDE#- \xC5\xC6", "", "" } },
    { TAROT_TYPE_HIEROPHANT   , "\xBD\xCC\xBB\xCA",       1, 2, 5, 0, { "\xC7\xBF\xBB\xAF #52#- \xD5\xC5\xD1\xA1\xB6\xA8", "\xBF\xA8\xC5\xC6\xD7\xAA\xCE\xAA #5\xBD\xB1\xC0\xF8\xC5\xC6#-", "", "" } },
    { TAROT_TYPE_LOVERS       , "\xC1\xB5\xC8\xCB",           1, 1, 6, 0, { "\xD4\xF6\xC7\xBF#51#-\xD5\xC5\xD1\xA1\xD6\xD0\xB5\xC4", "\xBF\xA8\xB1\xE4\xCE\xAA #5\xCD\xF2\xC4\xDC\xC5\xC6#-", "", "" } },
    { TAROT_TYPE_CHARIOT      , "\xD5\xBD\xB3\xB5",          1, 1, 7, 0, { "\xD4\xF6\xC7\xBF#51#-\xD5\xC5\xD1\xA1\xD6\xD0\xB5\xC4", "\xC5\xC6\xB1\xE4\xCE\xAA #5\xB8\xD6\xCC\xFA\xC5\xC6#-", "", "" } },
    { TAROT_TYPE_JUSTICE      , "\xD5\xFD\xD2\xE5",              1, 1, 8, 0, { "\xD4\xF6\xC7\xBF#51#-\xD5\xC5\xD1\xA1\xD6\xD0\xB5\xC4", "\xBF\xA8\xC5\xC6\xB1\xE4\xCE\xAA #5\xB2\xA3\xC1\xA7\xC5\xC6#-", "", "" } },
    { TAROT_TYPE_HERMIT       , "\xD2\xFE\xCA\xBF",           0, 0, 9, 0, { "\xBD\xF0\xC7\xAE\xB7\xAD\xB1\xB6", "", "\xA3\xA8\xD7\xEE\xB6\xE0 #5$20#-\xA3\xA9", "" } },
    { TAROT_TYPE_WHEEL_FORTUNE, "\xC3\xFC\xD4\xCB\xD6\xAE\xC2\xD6",    0, 0, 0, 1, { "#41/4#- \xB8\xC5\xC2\xCA\xD4\xF6\xBC\xD3", "\xC9\xC1\xB2\xAD\xA1\xA2\xC8\xAB\xCF\xA2\xA1\xA2", "\xBB\xF2\xB2\xCA\xBA\xE7\xB0\xE6\xB1\xBE", "\xB8\xF8\xCB\xE6\xBB\xFA #5\xD0\xA1\xB3\xF3#-" } },
    { TAROT_TYPE_STRENGTH     , "\xC1\xA6\xC1\xBF",             1, 2, 1, 1, { "\xD7\xEE\xB6\xE0\xCC\xE1\xC9\xFD\xB5\xE3\xCA\xFD", "\xB8\xF8 #52#- \xD5\xC5\xD1\xA1\xD6\xD0\xC5\xC6\xBC\xD3 #51#-", "", "" } },
    { TAROT_TYPE_HANGED_MAN   , "\xB5\xB9\xB5\xF5\xC8\xCB",           1, 2, 2, 1, { "\xD7\xEE\xB6\xE0\xB4\xDD\xBB\xD9", "\xD1\xA1\xD6\xD0 #52#- \xD5\xC5\xBF\xA8\xC5\xC6", "", "" } },
    { TAROT_TYPE_DEATH        , "\xCB\xC0\xC9\xF1",                2, 2, 3, 1, { "\xD1\xA1\xD4\xF1 #52#- \xD5\xC5\xC5\xC6,", "\xBD\xAB #5\xD7\xF3\xB2\xE0#- \xC5\xC6\xD7\xAA\xBB\xBB", "\xB7\xC5\xC8\xEB #5\xD3\xD2\xB2\xE0#- \xBF\xA8\xC5\xC6", "" } },
    { TAROT_TYPE_TEMPERANCE   , "\xBD\xDA\xD6\xC6",           0, 0, 4, 1, { "\xCC\xE1\xB9\xA9\xD7\xDC", "\xCB\xF9\xD3\xD0\xB3\xF6\xCA\xDB\xBC\xDB\xD6\xB5", "\xB5\xB1\xC7\xB0 #5\xD0\xA1\xB3\xF3#-", "(\xD7\xEE\xB6\xE0 #5$50#-)" } },
    { TAROT_TYPE_DEVIL        , "\xB6\xF1\xC4\xA7",            1, 1, 5, 1, { "\xD4\xF6\xC7\xBF#51#-\xD5\xC5\xD1\xA1\xD6\xD0\xB5\xC4", "\xBF\xA8\xC5\xC6\xB1\xE4\xCE\xAA #5\xBB\xC6\xBD\xF0\xC5\xC6#-", "", "" } },
    { TAROT_TYPE_TOWER        , "\xB8\xDF\xCB\xFE",            1, 1, 6, 1, { "\xD4\xF6\xC7\xBF#51#-\xD5\xC5\xD1\xA1\xD6\xD0\xB5\xC4", "\xBF\xA8\xC5\xC6\xB1\xE4\xCE\xAA #5\xCA\xAF\xCD\xB7\xC5\xC6#-", "", "" } },
    { TAROT_TYPE_STAR         , "\xD0\xC7\xD0\xC7",             1, 3, 7, 1, { "\xD7\xEE\xB6\xE0\xD7\xAA\xBB\xAF #53#-", "\xD1\xA1\xD6\xD0\xB5\xC4\xBF\xA8\xC5\xC6", "\xD6\xC1 #5\xB7\xBD\xBF\xE9#-", "" } },
    { TAROT_TYPE_MOON         , "\xD4\xC2\xC1\xC1",             1, 3, 8, 1, { "\xD7\xEE\xB6\xE0\xD7\xAA\xBB\xAF #53#-", "\xD1\xA1\xD6\xD0\xB5\xC4\xBF\xA8\xC5\xC6", "\xD6\xC1 #5\xC3\xB7\xBB\xA8#-", "" } },
    { TAROT_TYPE_SUN          , "\xCC\xAB\xD1\xF4",              1, 3, 9, 1, { "\xD7\xEE\xB6\xE0\xD7\xAA\xBB\xAF #53#-", "\xD1\xA1\xD6\xD0\xB5\xC4\xBF\xA8\xC5\xC6", "\xD7\xAA\xCE\xAA #5\xBA\xEC\xD0\xC4#-", "" } },
    { TAROT_TYPE_JUDGEMENT    , "\xC9\xF3\xC5\xD0",            0, 0, 0, 2, { "\xC9\xFA\xB3\xC9\xD2\xBB\xB8\xF6\xCB\xE6\xBB\xFA", "#5\xD0\xA1\xB3\xF3#-\xBF\xA8\xC5\xC6", "", "" } },
    { TAROT_TYPE_WORLD        , "\xCA\xC0\xBD\xE7",            1, 3, 1, 2, { "\xD7\xEE\xB6\xE0\xD7\xAA\xBB\xAF #53#-", "\xD1\xA1\xD6\xD0\xB5\xC4\xBF\xA8\xC5\xC6", "\xD6\xC1 #5\xBA\xDA\xCC\xD2#-", "" } }
};

struct SpectralType g_spectral_types[SPECTRAL_TYPE_COUNT] = {
    { SPECTRAL_TYPE_FAMILIAR   , "\xCA\xB9\xC4\xA7",     0, 0, 0, 4, { "\xB4\xDD\xBB\xD9 #51#- \xD5\xC5\xCB\xE6\xBB\xFA\xBF\xA8\xC5\xC6", "\xCC\xED\xBC\xD3#53#-\xD5\xC5\xCB\xE6\xBB\xFA\xC7\xBF\xBB\xAF", "\xC8\xCB\xCD\xB7\xC5\xC6\xBC\xD3\xC8\xEB\xCA\xD6\xC5\xC6", "" } },
    { SPECTRAL_TYPE_GRIM       , "\xC0\xE4\xBF\xE1",         0, 0, 1, 4, { "\xB4\xDD\xBB\xD9 #51#- \xD5\xC5\xCB\xE6\xBB\xFA\xBF\xA8\xC5\xC6", "\xCC\xED\xBC\xD3 #52#- \xD5\xC5\xCB\xE6\xBB\xFA\xC7\xBF\xBB\xAF", "A\xBC\xD3\xC8\xEB\xCA\xD6\xC5\xC6", "" } },
    { SPECTRAL_TYPE_INCANTATION, "\xD6\xE4\xD3\xEF",  0, 0, 2, 4, { "\xB4\xDD\xBB\xD9 #51#- \xD5\xC5\xCB\xE6\xBB\xFA\xBF\xA8\xC5\xC6", "\xCC\xED\xBC\xD3 #54#- \xD5\xC5\xCB\xE6\xBB\xFA\xD4\xF6\xC7\xBF", "\xCA\xFD\xD7\xD6\xC5\xC6\xBC\xD3\xC8\xEB\xCA\xD6\xC5\xC6", "" } },
    { SPECTRAL_TYPE_TALISMAN   , "\xBB\xA4\xC9\xED\xB7\xFB",     1, 1, 3, 4, { "\xCC\xED\xBC\xD3 #5\xBB\xC6\xBD\xF0\xC0\xAF\xB7\xE2#-", "\xB8\xF8 #51#- \xD5\xC5\xD1\xA1\xB6\xA8\xBF\xA8\xC5\xC6", "\xD4\xDA\xC4\xE3\xCA\xD6\xD6\xD0", "" } },
    { SPECTRAL_TYPE_AURA       , "\xB9\xE2\xBB\xB7",         1, 1, 4, 4, { "\xCC\xED\xBC\xD3\xC9\xC1\xB2\xAD\xA1\xA2\xC8\xAB\xCF\xA2", "\xBB\xF2\xB2\xCA\xBA\xE7\xB0\xE6\xB1\xBE", "\xB8\xF8 #51#- \xD5\xC5\xD1\xA1\xB6\xA8\xBF\xA8\xC5\xC6", "" } },
    { SPECTRAL_TYPE_WRAITH     , "\xD3\xC4\xC1\xE9",       0, 0, 5, 4, { "\xC9\xFA\xB3\xC9\xD2\xBB\xB8\xF6\xCB\xE6\xBB\xFA", "#5\xCF\xA1\xD3\xD0\xD0\xA1\xB3\xF3#-", "\xBD\xF0\xC7\xAE\xC9\xE8\xCE\xAA#5$0#-", "" } },
    { SPECTRAL_TYPE_SIGIL      , "\xB7\xFB\xD3\xA1",        0, 0, 6, 4, { "\xD7\xAA\xBB\xBB\xCB\xF9\xD3\xD0\xBF\xA8\xC5\xC6", "\xCA\xD6\xC5\xC6\xD6\xD0\xB5\xBD\xB5\xA5\xD5\xC5", "\xCB\xE6\xBB\xFA #5\xBB\xA8\xC9\xAB#-", "" } },
    { SPECTRAL_TYPE_OUIJA      , "\xCD\xA8\xC1\xE9\xB0\xE5",        0, 0, 7, 4, { "\xD7\xAA\xBB\xBB\xCB\xF9\xD3\xD0\xBF\xA8\xC5\xC6", "\xCA\xD6\xC5\xC6\xD6\xD0\xB5\xBD\xB5\xA5\xD5\xC5", "\xCB\xE6\xBB\xFA #5\xB5\xE3\xCA\xFD#-", "#2-1#- \xCA\xD6\xC5\xC6\xC9\xCF\xCF\xDE" } },
    { SPECTRAL_TYPE_ECTOPLASM  , "\xC1\xE9\xD6\xCA",    0, 0, 8, 4, { "\xBD\xAB#5\xB8\xBA\xC6\xAC#-\xCC\xED\xBC\xD3\xB5\xBD", "\xCB\xE6\xBB\xFA\xD2\xBB\xD5\xC5\xD0\xA1\xB3\xF3,", "#2-1#- \xCA\xD6\xC5\xC6\xC9\xCF\xCF\xDE", "" } },
    { SPECTRAL_TYPE_IMMOLATE   , "\xCF\xD7\xBC\xC0",     0, 0, 9, 4, { "\xB4\xDD\xBB\xD9 #55#- \xD5\xC5\xCB\xE6\xBB\xFA", "\xCA\xD6\xC5\xC6\xD6\xD0\xB5\xC4,", "\xBB\xF1\xB5\xC3 #5$20#-", "" } },
    { SPECTRAL_TYPE_ANKH       , "\xB0\xB2\xBF\xA8",         0, 0, 0, 5, { "\xB4\xB4\xBD\xA8\xD2\xBB\xD5\xC5\xB8\xB1\xB1\xBE", "\xCB\xE6\xBB\xFA #5\xD0\xA1\xB3\xF3#-,\xB4\xDD\xBB\xD9", "\xCB\xF9\xD3\xD0\xC6\xE4\xCB\xFB\xD0\xA1\xB3\xF3", "" } },
    { SPECTRAL_TYPE_DEJA_VU    , "\xBC\xC8\xCA\xD3\xB8\xD0",      1, 1, 1, 5, { "\xCC\xED\xBC\xD3\xD2\xBB\xB8\xF6#5\xBA\xEC\xC9\xAB\xC0\xAF\xB7\xE2#-", "\xB8\xF8 #51#- \xD5\xC5\xD1\xA1\xB6\xA8\xBF\xA8\xC5\xC6", "\xD4\xDA\xC4\xE3\xCA\xD6\xD6\xD0", "" } },
    { SPECTRAL_TYPE_HEX        , "\xD1\xFD\xCA\xF5",          0, 0, 2, 5, { "\xCC\xED\xBC\xD3 #5\xB6\xE0\xB2\xCA#- \xB5\xBD", "\xCB\xE6\xBB\xFA\xD0\xA1\xB3\xF3,\xB4\xDD\xBB\xD9", "\xCB\xF9\xD3\xD0\xC6\xE4\xCB\xFB\xD0\xA1\xB3\xF3", "" } },
    { SPECTRAL_TYPE_TRANCE     , "\xBB\xD0\xE3\xB1",       1, 1, 3, 5, { "\xCC\xED\xBC\xD3\xD2\xBB\xB8\xF6 #5\xC0\xB6\xC9\xAB\xC0\xAF\xB7\xE2#-", "\xB8\xF8 #51#- \xD5\xC5\xD1\xA1\xB6\xA8\xBF\xA8\xC5\xC6", "\xD4\xDA\xC4\xE3\xCA\xD6\xD6\xD0", "" } },
    { SPECTRAL_TYPE_MEDIUM     , "\xC1\xE9\xC3\xBD",       1, 1, 4, 5, { "\xCC\xED\xBC\xD3 #5\xD7\xCF\xC9\xAB\xC0\xAF\xB7\xE2#-", "\xB8\xF8 #51#- \xD5\xC5\xD1\xA1\xB6\xA8\xBF\xA8\xC5\xC6", "\xD4\xDA\xC4\xE3\xCA\xD6\xD6\xD0", "" } },
    { SPECTRAL_TYPE_CRYPTID    , "\xC9\xF1\xC3\xD8\xC9\xFA\xCE\xEF",      1, 1, 5, 5, { "\xC9\xFA\xB3\xC9#52#-\xB7\xDD\xB8\xB4\xD6\xC6", "#51#- \xD5\xC5\xD1\xA1\xD6\xD0\xC5\xC6", "\xD4\xDA\xC4\xE3\xCA\xD6\xD6\xD0", "" } },
    { SPECTRAL_TYPE_SOUL       , "\xC1\xE9\xBB\xEA",     0, 0, 2, 2, { "\xC9\xFA\xB3\xC9\xD2\xBB\xD5\xC5", "#5\xB4\xAB\xC6\xE6\xD0\xA1\xB3\xF3#-", "(\xD0\xE8\xD3\xD0\xBF\xD5\xCE\xBB)", "" } },
    { SPECTRAL_TYPE_BLACK_HOLE , "\xBA\xDA\xB6\xB4",   0, 0, 9, 3, { "\xC9\xFD\xBC\xB6\xC3\xBF\xD5\xC5", "#5\xC5\xC6\xD0\xCD#-", "\xCC\xE1\xC9\xFD #51#- \xBC\xB6", "" } }
};

struct BoosterPackType g_booster_types[BOOSTER_PACK_TYPE_COUNT][BOOSTER_PACK_SIZE_COUNT][BOOSTER_PACK_MAX_IMAGES] = {
    {
        {
            {BOOSTER_PACK_TYPE_STANDARD, BOOSTER_PACK_SIZE_NORMAL, 0, 0, 6, "\xB1\xEA\xD7\xBC\xB0\xFC", { "\xB4\xD3\xD7\xEE\xB6\xE0 3 \xB8\xF6\xD6\xD0\xD1\xA1\xD4\xF1 1 \xB8\xF6", "\xC6\xCB\xBF\xCB\xC5\xC6\xD6\xC1", "\xBC\xD3\xC8\xEB\xC4\xE3\xB5\xC4\xC5\xC6\xD7\xE9" }},
            {BOOSTER_PACK_TYPE_STANDARD, BOOSTER_PACK_SIZE_NORMAL, 1, 1, 6, "\xB1\xEA\xD7\xBC\xB0\xFC", { "\xB4\xD3\xD7\xEE\xB6\xE0 3 \xB8\xF6\xD6\xD0\xD1\xA1\xD4\xF1 1 \xB8\xF6", "\xC6\xCB\xBF\xCB\xC5\xC6\xD6\xC1", "\xBC\xD3\xC8\xEB\xC4\xE3\xB5\xC4\xC5\xC6\xD7\xE9" }},
            {BOOSTER_PACK_TYPE_STANDARD, BOOSTER_PACK_SIZE_NORMAL, 2, 2, 6, "\xB1\xEA\xD7\xBC\xB0\xFC", { "\xB4\xD3\xD7\xEE\xB6\xE0 3 \xB8\xF6\xD6\xD0\xD1\xA1\xD4\xF1 1 \xB8\xF6", "\xC6\xCB\xBF\xCB\xC5\xC6\xD6\xC1", "\xBC\xD3\xC8\xEB\xC4\xE3\xB5\xC4\xC5\xC6\xD7\xE9" }},
            {BOOSTER_PACK_TYPE_STANDARD, BOOSTER_PACK_SIZE_NORMAL, 3, 3, 6, "\xB1\xEA\xD7\xBC\xB0\xFC", { "\xB4\xD3\xD7\xEE\xB6\xE0 3 \xB8\xF6\xD6\xD0\xD1\xA1\xD4\xF1 1 \xB8\xF6", "\xC6\xCB\xBF\xCB\xC5\xC6\xD6\xC1", "\xBC\xD3\xC8\xEB\xC4\xE3\xB5\xC4\xC5\xC6\xD7\xE9" }}
        },
        {
            {BOOSTER_PACK_TYPE_STANDARD, BOOSTER_PACK_SIZE_JUMBO, 0, 0, 7, "\xBE\xDE\xD0\xCD\xB1\xEA\xD7\xBC\xB0\xFC", { "\xB4\xD3\xD7\xEE\xB6\xE0 5 \xB8\xF6\xD6\xD0\xD1\xA1 1 \xB8\xF6", "\xC6\xCB\xBF\xCB\xC5\xC6\xD6\xC1", "\xBC\xD3\xC8\xEB\xC4\xE3\xB5\xC4\xC5\xC6\xD7\xE9" }},
            {BOOSTER_PACK_TYPE_STANDARD, BOOSTER_PACK_SIZE_JUMBO, 1, 1, 7, "\xBE\xDE\xD0\xCD\xB1\xEA\xD7\xBC\xB0\xFC", { "\xB4\xD3\xD7\xEE\xB6\xE0 5 \xB8\xF6\xD6\xD0\xD1\xA1 1 \xB8\xF6", "\xC6\xCB\xBF\xCB\xC5\xC6\xD6\xC1", "\xBC\xD3\xC8\xEB\xC4\xE3\xB5\xC4\xC5\xC6\xD7\xE9" }},
            {BOOSTER_PACK_TYPE_STANDARD, BOOSTER_PACK_SIZE_JUMBO, 2, 0, 7, "\xBE\xDE\xD0\xCD\xB1\xEA\xD7\xBC\xB0\xFC", { "\xB4\xD3\xD7\xEE\xB6\xE0 5 \xB8\xF6\xD6\xD0\xD1\xA1 1 \xB8\xF6", "\xC6\xCB\xBF\xCB\xC5\xC6\xD6\xC1", "\xBC\xD3\xC8\xEB\xC4\xE3\xB5\xC4\xC5\xC6\xD7\xE9" }},
            {BOOSTER_PACK_TYPE_STANDARD, BOOSTER_PACK_SIZE_JUMBO, 3, 1, 7, "\xBE\xDE\xD0\xCD\xB1\xEA\xD7\xBC\xB0\xFC", { "\xB4\xD3\xD7\xEE\xB6\xE0 5 \xB8\xF6\xD6\xD0\xD1\xA1 1 \xB8\xF6", "\xC6\xCB\xBF\xCB\xC5\xC6\xD6\xC1", "\xBC\xD3\xC8\xEB\xC4\xE3\xB5\xC4\xC5\xC6\xD7\xE9" }}
        },
        {
            {BOOSTER_PACK_TYPE_STANDARD, BOOSTER_PACK_SIZE_MEGA, 0, 2, 7, "\xBE\xDE\xD0\xCD\xB1\xEA\xD7\xBC\xB0\xFC", { "\xB4\xD3\xD7\xEE\xB6\xE0 5 \xB8\xF6\xD6\xD0\xD1\xA1 2 \xB8\xF6", "\xC6\xCB\xBF\xCB\xC5\xC6\xD6\xC1", "\xBC\xD3\xC8\xEB\xC4\xE3\xB5\xC4\xC5\xC6\xD7\xE9" }},
            {BOOSTER_PACK_TYPE_STANDARD, BOOSTER_PACK_SIZE_MEGA, 1, 3, 7, "\xBE\xDE\xD0\xCD\xB1\xEA\xD7\xBC\xB0\xFC", { "\xB4\xD3\xD7\xEE\xB6\xE0 5 \xB8\xF6\xD6\xD0\xD1\xA1 2 \xB8\xF6", "\xC6\xCB\xBF\xCB\xC5\xC6\xD6\xC1", "\xBC\xD3\xC8\xEB\xC4\xE3\xB5\xC4\xC5\xC6\xD7\xE9" }},
            {BOOSTER_PACK_TYPE_STANDARD, BOOSTER_PACK_SIZE_MEGA, 2, 2, 7, "\xBE\xDE\xD0\xCD\xB1\xEA\xD7\xBC\xB0\xFC", { "\xB4\xD3\xD7\xEE\xB6\xE0 5 \xB8\xF6\xD6\xD0\xD1\xA1 2 \xB8\xF6", "\xC6\xCB\xBF\xCB\xC5\xC6\xD6\xC1", "\xBC\xD3\xC8\xEB\xC4\xE3\xB5\xC4\xC5\xC6\xD7\xE9" }},
            {BOOSTER_PACK_TYPE_STANDARD, BOOSTER_PACK_SIZE_MEGA, 3, 3, 7, "\xBE\xDE\xD0\xCD\xB1\xEA\xD7\xBC\xB0\xFC", { "\xB4\xD3\xD7\xEE\xB6\xE0 5 \xB8\xF6\xD6\xD0\xD1\xA1 2 \xB8\xF6", "\xC6\xCB\xBF\xCB\xC5\xC6\xD6\xC1", "\xBC\xD3\xC8\xEB\xC4\xE3\xB5\xC4\xC5\xC6\xD7\xE9" }}
        }
    },
    {
        {
            {BOOSTER_PACK_TYPE_ARCANA, BOOSTER_PACK_SIZE_NORMAL, 0, 0, 0, "\xCB\xFE\xC2\xDE\xB0\xFC", { "\xB4\xD3\xD7\xEE\xB6\xE0 #51#- \xB8\xF6\xD6\xD0\xD1\xA1\xD4\xF1", "\xD6\xC1 #53#- \xD5\xC5 #6\xCB\xFE\xC2\xDE#- \xC5\xC6", "\xC1\xA2\xBC\xB4\xCA\xB9\xD3\xC3" }},
            {BOOSTER_PACK_TYPE_ARCANA, BOOSTER_PACK_SIZE_NORMAL, 1, 1, 0, "\xCB\xFE\xC2\xDE\xB0\xFC", { "\xB4\xD3\xD7\xEE\xB6\xE0 #51#- \xB8\xF6\xD6\xD0\xD1\xA1\xD4\xF1", "\xD6\xC1 #53#- \xD5\xC5 #6\xCB\xFE\xC2\xDE#- \xC5\xC6", "\xC1\xA2\xBC\xB4\xCA\xB9\xD3\xC3" }},
            {BOOSTER_PACK_TYPE_ARCANA, BOOSTER_PACK_SIZE_NORMAL, 2, 2, 0, "\xCB\xFE\xC2\xDE\xB0\xFC", { "\xB4\xD3\xD7\xEE\xB6\xE0 #51#- \xB8\xF6\xD6\xD0\xD1\xA1\xD4\xF1", "\xD6\xC1 #53#- \xD5\xC5 #6\xCB\xFE\xC2\xDE#- \xC5\xC6", "\xC1\xA2\xBC\xB4\xCA\xB9\xD3\xC3" }},
            {BOOSTER_PACK_TYPE_ARCANA, BOOSTER_PACK_SIZE_NORMAL, 3, 3, 0, "\xCB\xFE\xC2\xDE\xB0\xFC", { "\xB4\xD3\xD7\xEE\xB6\xE0 #51#- \xB8\xF6\xD6\xD0\xD1\xA1\xD4\xF1", "\xD6\xC1 #53#- \xD5\xC5 #6\xCB\xFE\xC2\xDE#- \xC5\xC6", "\xC1\xA2\xBC\xB4\xCA\xB9\xD3\xC3" }}
        },
        {
            {BOOSTER_PACK_TYPE_ARCANA, BOOSTER_PACK_SIZE_JUMBO, 0, 0, 2, "\xCC\xD8\xB4\xF3\xCB\xFE\xC2\xDE\xB0\xFC", { "\xB4\xD3\xD7\xEE\xB6\xE0 #51#- \xB8\xF6\xD6\xD0\xD1\xA1\xD4\xF1", "#55#- \xD5\xC5 #6Tarot#- \xC5\xC6", "\xC1\xA2\xBC\xB4\xCA\xB9\xD3\xC3" }},
            {BOOSTER_PACK_TYPE_ARCANA, BOOSTER_PACK_SIZE_JUMBO, 1, 1, 2, "\xCC\xD8\xB4\xF3\xCB\xFE\xC2\xDE\xB0\xFC", { "\xB4\xD3\xD7\xEE\xB6\xE0 #51#- \xB8\xF6\xD6\xD0\xD1\xA1\xD4\xF1", "#55#- \xD5\xC5 #6Tarot#- \xC5\xC6", "\xC1\xA2\xBC\xB4\xCA\xB9\xD3\xC3" }},
            {BOOSTER_PACK_TYPE_ARCANA, BOOSTER_PACK_SIZE_JUMBO, 2, 0, 2, "\xCC\xD8\xB4\xF3\xCB\xFE\xC2\xDE\xB0\xFC", { "\xB4\xD3\xD7\xEE\xB6\xE0 #51#- \xB8\xF6\xD6\xD0\xD1\xA1\xD4\xF1", "#55#- \xD5\xC5 #6Tarot#- \xC5\xC6", "\xC1\xA2\xBC\xB4\xCA\xB9\xD3\xC3" }},
            {BOOSTER_PACK_TYPE_ARCANA, BOOSTER_PACK_SIZE_JUMBO, 3, 1, 2, "\xCC\xD8\xB4\xF3\xCB\xFE\xC2\xDE\xB0\xFC", { "\xB4\xD3\xD7\xEE\xB6\xE0 #51#- \xB8\xF6\xD6\xD0\xD1\xA1\xD4\xF1", "#55#- \xD5\xC5 #6Tarot#- \xC5\xC6", "\xC1\xA2\xBC\xB4\xCA\xB9\xD3\xC3" }}
        },
        {
            {BOOSTER_PACK_TYPE_ARCANA, BOOSTER_PACK_SIZE_MEGA, 0, 2, 2, "\xBE\xDE\xD0\xCD\xCB\xFE\xC2\xDE\xB0\xFC", { "\xD7\xEE\xB6\xE0\xD1\xA1\xD4\xF1 #52#- \xD5\xC5", "#55#- \xD5\xC5 #6Tarot#- \xC5\xC6", "\xC1\xA2\xBC\xB4\xCA\xB9\xD3\xC3" }},
            {BOOSTER_PACK_TYPE_ARCANA, BOOSTER_PACK_SIZE_MEGA, 1, 3, 2, "\xBE\xDE\xD0\xCD\xCB\xFE\xC2\xDE\xB0\xFC", { "\xD7\xEE\xB6\xE0\xD1\xA1\xD4\xF1 #52#- \xD5\xC5", "#55#- \xD5\xC5 #6Tarot#- \xC5\xC6", "\xC1\xA2\xBC\xB4\xCA\xB9\xD3\xC3" }},
            {BOOSTER_PACK_TYPE_ARCANA, BOOSTER_PACK_SIZE_MEGA, 2, 2, 2, "\xBE\xDE\xD0\xCD\xCB\xFE\xC2\xDE\xB0\xFC", { "\xD7\xEE\xB6\xE0\xD1\xA1\xD4\xF1 #52#- \xD5\xC5", "#55#- \xD5\xC5 #6Tarot#- \xC5\xC6", "\xC1\xA2\xBC\xB4\xCA\xB9\xD3\xC3" }},
            {BOOSTER_PACK_TYPE_ARCANA, BOOSTER_PACK_SIZE_MEGA, 3, 3, 2, "\xBE\xDE\xD0\xCD\xCB\xFE\xC2\xDE\xB0\xFC", { "\xD7\xEE\xB6\xE0\xD1\xA1\xD4\xF1 #52#- \xD5\xC5", "#55#- \xD5\xC5 #6Tarot#- \xC5\xC6", "\xC1\xA2\xBC\xB4\xCA\xB9\xD3\xC3" }}
        }
    },
    {
        {
            {BOOSTER_PACK_TYPE_CELESTIAL, BOOSTER_PACK_SIZE_NORMAL, 0, 0, 1, "\xCC\xEC\xBD\xE7\xB0\xFC", { "\xB4\xD3\xD7\xEE\xB6\xE0 #51#- \xB8\xF6\xD6\xD0\xD1\xA1\xD4\xF1", "\xB5\xBD #53#- \xD5\xC5 #7\xD0\xD0\xD0\xC7#- \xC5\xC6", "\xC1\xA2\xBC\xB4\xCA\xB9\xD3\xC3" }},
            {BOOSTER_PACK_TYPE_CELESTIAL, BOOSTER_PACK_SIZE_NORMAL, 1, 1, 1, "\xCC\xEC\xBD\xE7\xB0\xFC", { "\xB4\xD3\xD7\xEE\xB6\xE0 #51#- \xB8\xF6\xD6\xD0\xD1\xA1\xD4\xF1", "\xB5\xBD #53#- \xD5\xC5 #7\xD0\xD0\xD0\xC7#- \xC5\xC6", "\xC1\xA2\xBC\xB4\xCA\xB9\xD3\xC3" }},
            {BOOSTER_PACK_TYPE_CELESTIAL, BOOSTER_PACK_SIZE_NORMAL, 2, 2, 1, "\xCC\xEC\xBD\xE7\xB0\xFC", { "\xB4\xD3\xD7\xEE\xB6\xE0 #51#- \xB8\xF6\xD6\xD0\xD1\xA1\xD4\xF1", "\xB5\xBD #53#- \xD5\xC5 #7\xD0\xD0\xD0\xC7#- \xC5\xC6", "\xC1\xA2\xBC\xB4\xCA\xB9\xD3\xC3" }},
            {BOOSTER_PACK_TYPE_CELESTIAL, BOOSTER_PACK_SIZE_NORMAL, 3, 3, 1, "\xCC\xEC\xBD\xE7\xB0\xFC", { "\xB4\xD3\xD7\xEE\xB6\xE0 #51#- \xB8\xF6\xD6\xD0\xD1\xA1\xD4\xF1", "\xB5\xBD #53#- \xD5\xC5 #7\xD0\xD0\xD0\xC7#- \xC5\xC6", "\xC1\xA2\xBC\xB4\xCA\xB9\xD3\xC3" }}
        },
        {
            {BOOSTER_PACK_TYPE_CELESTIAL, BOOSTER_PACK_SIZE_JUMBO, 0, 0, 3, "\xB4\xF3\xD0\xCD\xCC\xEC\xCC\xE5\xB0\xFC", { "\xB4\xD3\xD7\xEE\xB6\xE0 #51#- \xB8\xF6\xD6\xD0\xD1\xA1\xD4\xF1", "\xD6\xC1 #55#- #7\xD0\xD0\xD0\xC7#- \xC5\xC6", "\xC1\xA2\xBC\xB4\xCA\xB9\xD3\xC3" }},
            {BOOSTER_PACK_TYPE_CELESTIAL, BOOSTER_PACK_SIZE_JUMBO, 1, 1, 3, "\xB4\xF3\xD0\xCD\xCC\xEC\xCC\xE5\xB0\xFC", { "\xB4\xD3\xD7\xEE\xB6\xE0 #51#- \xB8\xF6\xD6\xD0\xD1\xA1\xD4\xF1", "\xD6\xC1 #55#- #7\xD0\xD0\xD0\xC7#- \xC5\xC6", "\xC1\xA2\xBC\xB4\xCA\xB9\xD3\xC3" }},
            {BOOSTER_PACK_TYPE_CELESTIAL, BOOSTER_PACK_SIZE_JUMBO, 2, 0, 3, "\xB4\xF3\xD0\xCD\xCC\xEC\xCC\xE5\xB0\xFC", { "\xB4\xD3\xD7\xEE\xB6\xE0 #51#- \xB8\xF6\xD6\xD0\xD1\xA1\xD4\xF1", "\xD6\xC1 #55#- #7\xD0\xD0\xD0\xC7#- \xC5\xC6", "\xC1\xA2\xBC\xB4\xCA\xB9\xD3\xC3" }},
            {BOOSTER_PACK_TYPE_CELESTIAL, BOOSTER_PACK_SIZE_JUMBO, 3, 1, 3, "\xB4\xF3\xD0\xCD\xCC\xEC\xCC\xE5\xB0\xFC", { "\xB4\xD3\xD7\xEE\xB6\xE0 #51#- \xB8\xF6\xD6\xD0\xD1\xA1\xD4\xF1", "\xD6\xC1 #55#- #7\xD0\xD0\xD0\xC7#- \xC5\xC6", "\xC1\xA2\xBC\xB4\xCA\xB9\xD3\xC3" }}
        },
        {
            {BOOSTER_PACK_TYPE_CELESTIAL, BOOSTER_PACK_SIZE_MEGA, 0, 2, 3, "\xBE\xDE\xD0\xCD\xCC\xEC\xBD\xE7\xB0\xFC", { "\xD7\xEE\xB6\xE0\xD1\xA1\xD4\xF1 #52#- \xD5\xC5", "\xD6\xC1 #55#- #7\xD0\xD0\xD0\xC7#- \xC5\xC6", "\xC1\xA2\xBC\xB4\xCA\xB9\xD3\xC3" }},
            {BOOSTER_PACK_TYPE_CELESTIAL, BOOSTER_PACK_SIZE_MEGA, 1, 3, 3, "\xBE\xDE\xD0\xCD\xCC\xEC\xBD\xE7\xB0\xFC", { "\xD7\xEE\xB6\xE0\xD1\xA1\xD4\xF1 #52#- \xD5\xC5", "\xD6\xC1 #55#- #7\xD0\xD0\xD0\xC7#- \xC5\xC6", "\xC1\xA2\xBC\xB4\xCA\xB9\xD3\xC3" }},
            {BOOSTER_PACK_TYPE_CELESTIAL, BOOSTER_PACK_SIZE_MEGA, 2, 2, 3, "\xBE\xDE\xD0\xCD\xCC\xEC\xBD\xE7\xB0\xFC", { "\xD7\xEE\xB6\xE0\xD1\xA1\xD4\xF1 #52#- \xD5\xC5", "\xD6\xC1 #55#- #7\xD0\xD0\xD0\xC7#- \xC5\xC6", "\xC1\xA2\xBC\xB4\xCA\xB9\xD3\xC3" }},
            {BOOSTER_PACK_TYPE_CELESTIAL, BOOSTER_PACK_SIZE_MEGA, 3, 3, 3, "\xBE\xDE\xD0\xCD\xCC\xEC\xBD\xE7\xB0\xFC", { "\xD7\xEE\xB6\xE0\xD1\xA1\xD4\xF1 #52#- \xD5\xC5", "\xD6\xC1 #55#- #7\xD0\xD0\xD0\xC7#- \xC5\xC6", "\xC1\xA2\xBC\xB4\xCA\xB9\xD3\xC3" }}
        }
    },
    {
        {
            {BOOSTER_PACK_TYPE_BUFFOON, BOOSTER_PACK_SIZE_NORMAL, 0, 0, 8, "\xD0\xA1\xB3\xF3\xB0\xFC", { "\xB4\xD3\xD7\xEE\xB6\xE0 #51#- \xB8\xF6\xD6\xD0\xD1\xA1\xD4\xF1", "\xD6\xC1 #52#- \xD5\xC5\xD0\xA1\xB3\xF3\xC5\xC6", "" }},
            {BOOSTER_PACK_TYPE_BUFFOON, BOOSTER_PACK_SIZE_NORMAL, 1, 1, 8, "\xD0\xA1\xB3\xF3\xB0\xFC", { "\xB4\xD3\xD7\xEE\xB6\xE0 #51#- \xB8\xF6\xD6\xD0\xD1\xA1\xD4\xF1", "\xD6\xC1 #52#- \xD5\xC5\xD0\xA1\xB3\xF3\xC5\xC6", "" }},
            {BOOSTER_PACK_TYPE_BUFFOON, BOOSTER_PACK_SIZE_NORMAL, 2, 0, 8, "\xD0\xA1\xB3\xF3\xB0\xFC", { "\xB4\xD3\xD7\xEE\xB6\xE0 #51#- \xB8\xF6\xD6\xD0\xD1\xA1\xD4\xF1", "\xD6\xC1 #52#- \xD5\xC5\xD0\xA1\xB3\xF3\xC5\xC6", "" }},
            {BOOSTER_PACK_TYPE_BUFFOON, BOOSTER_PACK_SIZE_NORMAL, 3, 1, 8, "\xD0\xA1\xB3\xF3\xB0\xFC", { "\xB4\xD3\xD7\xEE\xB6\xE0 #51#- \xB8\xF6\xD6\xD0\xD1\xA1\xD4\xF1", "\xD6\xC1 #52#- \xD5\xC5\xD0\xA1\xB3\xF3\xC5\xC6", "" }}
        },
        {
            {BOOSTER_PACK_TYPE_BUFFOON, BOOSTER_PACK_SIZE_JUMBO, 0, 2, 8, "\xB4\xF3\xD0\xCD\xD0\xA1\xB3\xF3\xB0\xFC", { "\xB4\xD3\xD7\xEE\xB6\xE0 #51#- \xB8\xF6\xD6\xD0\xD1\xA1\xD4\xF1", "#54#- \xD5\xC5\xD0\xA1\xB3\xF3\xC5\xC6", "" }},
            {BOOSTER_PACK_TYPE_BUFFOON, BOOSTER_PACK_SIZE_JUMBO, 1, 2, 8, "\xB4\xF3\xD0\xCD\xD0\xA1\xB3\xF3\xB0\xFC", { "\xB4\xD3\xD7\xEE\xB6\xE0 #51#- \xB8\xF6\xD6\xD0\xD1\xA1\xD4\xF1", "#54#- \xD5\xC5\xD0\xA1\xB3\xF3\xC5\xC6", "" }},
            {BOOSTER_PACK_TYPE_BUFFOON, BOOSTER_PACK_SIZE_JUMBO, 2, 2, 8, "\xB4\xF3\xD0\xCD\xD0\xA1\xB3\xF3\xB0\xFC", { "\xB4\xD3\xD7\xEE\xB6\xE0 #51#- \xB8\xF6\xD6\xD0\xD1\xA1\xD4\xF1", "#54#- \xD5\xC5\xD0\xA1\xB3\xF3\xC5\xC6", "" }},
            {BOOSTER_PACK_TYPE_BUFFOON, BOOSTER_PACK_SIZE_JUMBO, 3, 2, 8, "\xB4\xF3\xD0\xCD\xD0\xA1\xB3\xF3\xB0\xFC", { "\xB4\xD3\xD7\xEE\xB6\xE0 #51#- \xB8\xF6\xD6\xD0\xD1\xA1\xD4\xF1", "#54#- \xD5\xC5\xD0\xA1\xB3\xF3\xC5\xC6", "" }}
        },
        {
            {BOOSTER_PACK_TYPE_BUFFOON, BOOSTER_PACK_SIZE_MEGA, 0, 3, 8, "\xBE\xDE\xD0\xCD\xD0\xA1\xB3\xF3\xB0\xFC", { "\xD7\xEE\xB6\xE0\xD1\xA1\xD4\xF1 #52#- \xD5\xC5", "#54#- \xD5\xC5\xD0\xA1\xB3\xF3\xC5\xC6", "" }},
            {BOOSTER_PACK_TYPE_BUFFOON, BOOSTER_PACK_SIZE_MEGA, 1, 3, 8, "\xBE\xDE\xD0\xCD\xD0\xA1\xB3\xF3\xB0\xFC", { "\xD7\xEE\xB6\xE0\xD1\xA1\xD4\xF1 #52#- \xD5\xC5", "#54#- \xD5\xC5\xD0\xA1\xB3\xF3\xC5\xC6", "" }},
            {BOOSTER_PACK_TYPE_BUFFOON, BOOSTER_PACK_SIZE_MEGA, 2, 3, 8, "\xBE\xDE\xD0\xCD\xD0\xA1\xB3\xF3\xB0\xFC", { "\xD7\xEE\xB6\xE0\xD1\xA1\xD4\xF1 #52#- \xD5\xC5", "#54#- \xD5\xC5\xD0\xA1\xB3\xF3\xC5\xC6", "" }},
            {BOOSTER_PACK_TYPE_BUFFOON, BOOSTER_PACK_SIZE_MEGA, 3, 3, 8, "\xBE\xDE\xD0\xCD\xD0\xA1\xB3\xF3\xB0\xFC", { "\xD7\xEE\xB6\xE0\xD1\xA1\xD4\xF1 #52#- \xD5\xC5", "#54#- \xD5\xC5\xD0\xA1\xB3\xF3\xC5\xC6", "" }}
        }
    },
    {
        {
            {BOOSTER_PACK_TYPE_SPECTRAL, BOOSTER_PACK_SIZE_NORMAL, 0, 0, 4, "\xBB\xC3\xC1\xE9\xB0\xFC", { "\xB4\xD3\xD7\xEE\xB6\xE0 #51#- \xB8\xF6\xD6\xD0\xD1\xA1\xD4\xF1", "\xB5\xBD #52#- \xD5\xC5 #3\xBB\xC3\xC1\xE9#- \xC5\xC6", "\xC1\xA2\xBC\xB4\xCA\xB9\xD3\xC3" }},
            {BOOSTER_PACK_TYPE_SPECTRAL, BOOSTER_PACK_SIZE_NORMAL, 1, 1, 4, "\xBB\xC3\xC1\xE9\xB0\xFC", { "\xB4\xD3\xD7\xEE\xB6\xE0 #51#- \xB8\xF6\xD6\xD0\xD1\xA1\xD4\xF1", "\xB5\xBD #52#- \xD5\xC5 #3\xBB\xC3\xC1\xE9#- \xC5\xC6", "\xC1\xA2\xBC\xB4\xCA\xB9\xD3\xC3" }},
            {BOOSTER_PACK_TYPE_SPECTRAL, BOOSTER_PACK_SIZE_NORMAL, 2, 0, 4, "\xBB\xC3\xC1\xE9\xB0\xFC", { "\xB4\xD3\xD7\xEE\xB6\xE0 #51#- \xB8\xF6\xD6\xD0\xD1\xA1\xD4\xF1", "\xB5\xBD #52#- \xD5\xC5 #3\xBB\xC3\xC1\xE9#- \xC5\xC6", "\xC1\xA2\xBC\xB4\xCA\xB9\xD3\xC3" }},
            {BOOSTER_PACK_TYPE_SPECTRAL, BOOSTER_PACK_SIZE_NORMAL, 3, 1, 4, "\xBB\xC3\xC1\xE9\xB0\xFC", { "\xB4\xD3\xD7\xEE\xB6\xE0 #51#- \xB8\xF6\xD6\xD0\xD1\xA1\xD4\xF1", "\xB5\xBD #52#- \xD5\xC5 #3\xBB\xC3\xC1\xE9#- \xC5\xC6", "\xC1\xA2\xBC\xB4\xCA\xB9\xD3\xC3" }}
        },
        {
            {BOOSTER_PACK_TYPE_SPECTRAL, BOOSTER_PACK_SIZE_JUMBO, 0, 2, 4, "\xCC\xD8\xB4\xF3\xBB\xC3\xC1\xE9\xB0\xFC", { "\xB4\xD3\xD7\xEE\xB6\xE0 #51#- \xB8\xF6\xD6\xD0\xD1\xA1\xD4\xF1", "\xD6\xC1 #54#- #3\xBB\xC3\xC1\xE9#- \xC5\xC6", "\xC1\xA2\xBC\xB4\xCA\xB9\xD3\xC3" }},
            {BOOSTER_PACK_TYPE_SPECTRAL, BOOSTER_PACK_SIZE_JUMBO, 1, 2, 4, "\xCC\xD8\xB4\xF3\xBB\xC3\xC1\xE9\xB0\xFC", { "\xB4\xD3\xD7\xEE\xB6\xE0 #51#- \xB8\xF6\xD6\xD0\xD1\xA1\xD4\xF1", "\xD6\xC1 #54#- #3\xBB\xC3\xC1\xE9#- \xC5\xC6", "\xC1\xA2\xBC\xB4\xCA\xB9\xD3\xC3" }},
            {BOOSTER_PACK_TYPE_SPECTRAL, BOOSTER_PACK_SIZE_JUMBO, 2, 2, 4, "\xCC\xD8\xB4\xF3\xBB\xC3\xC1\xE9\xB0\xFC", { "\xB4\xD3\xD7\xEE\xB6\xE0 #51#- \xB8\xF6\xD6\xD0\xD1\xA1\xD4\xF1", "\xD6\xC1 #54#- #3\xBB\xC3\xC1\xE9#- \xC5\xC6", "\xC1\xA2\xBC\xB4\xCA\xB9\xD3\xC3" }},
            {BOOSTER_PACK_TYPE_SPECTRAL, BOOSTER_PACK_SIZE_JUMBO, 3, 2, 4, "\xCC\xD8\xB4\xF3\xBB\xC3\xC1\xE9\xB0\xFC", { "\xB4\xD3\xD7\xEE\xB6\xE0 #51#- \xB8\xF6\xD6\xD0\xD1\xA1\xD4\xF1", "\xD6\xC1 #54#- #3\xBB\xC3\xC1\xE9#- \xC5\xC6", "\xC1\xA2\xBC\xB4\xCA\xB9\xD3\xC3" }}
        },
        {
            {BOOSTER_PACK_TYPE_SPECTRAL, BOOSTER_PACK_SIZE_MEGA, 0, 3, 4, "\xBE\xDE\xD0\xCD\xBB\xC3\xC1\xE9\xB0\xFC", { "\xD7\xEE\xB6\xE0\xD1\xA1\xD4\xF1 #52#- \xD5\xC5", "\xD6\xC1 #54#- #3\xBB\xC3\xC1\xE9#- \xC5\xC6", "\xC1\xA2\xBC\xB4\xCA\xB9\xD3\xC3" }},
            {BOOSTER_PACK_TYPE_SPECTRAL, BOOSTER_PACK_SIZE_MEGA, 1, 3, 4, "\xBE\xDE\xD0\xCD\xBB\xC3\xC1\xE9\xB0\xFC", { "\xD7\xEE\xB6\xE0\xD1\xA1\xD4\xF1 #52#- \xD5\xC5", "\xD6\xC1 #54#- #3\xBB\xC3\xC1\xE9#- \xC5\xC6", "\xC1\xA2\xBC\xB4\xCA\xB9\xD3\xC3" }},
            {BOOSTER_PACK_TYPE_SPECTRAL, BOOSTER_PACK_SIZE_MEGA, 2, 3, 4, "\xBE\xDE\xD0\xCD\xBB\xC3\xC1\xE9\xB0\xFC", { "\xD7\xEE\xB6\xE0\xD1\xA1\xD4\xF1 #52#- \xD5\xC5", "\xD6\xC1 #54#- #3\xBB\xC3\xC1\xE9#- \xC5\xC6", "\xC1\xA2\xBC\xB4\xCA\xB9\xD3\xC3" }},
            {BOOSTER_PACK_TYPE_SPECTRAL, BOOSTER_PACK_SIZE_MEGA, 3, 3, 4, "\xBE\xDE\xD0\xCD\xBB\xC3\xC1\xE9\xB0\xFC", { "\xD7\xEE\xB6\xE0\xD1\xA1\xD4\xF1 #52#- \xD5\xC5", "\xD6\xC1 #54#- #3\xBB\xC3\xC1\xE9#- \xC5\xC6", "\xC1\xA2\xBC\xB4\xCA\xB9\xD3\xC3" }}
        }
    }
};

double g_booster_packs_weights[BOOSTER_PACK_TYPE_COUNT][BOOSTER_PACK_SIZE_COUNT] = {
    // BOOSTER_PACK_SIZE_NORMAL, BOOSTER_PACK_SIZE_JUMBO, BOOSTER_PACK_SIZE_MEGA
    {4, 2, 0.5},        // BOOSTER_PACK_TYPE_STANDARD
    {4, 2, 0.5},        // BOOSTER_PACK_TYPE_ARCANA
    {4, 2, 0.5},        // BOOSTER_PACK_TYPE_CELESTIAL
    {1.2, 0.6, 0.15},   // BOOSTER_PACK_TYPE_BUFFOON
    {0.6, 0.3, 0.07}    // BOOSTER_PACK_TYPE_SPECTRAL
};

double g_booster_packs_weights_total = 0.0;

const char *g_enhancement_names[CARD_ENHANCEMENT_COUNT] = {
    "\xCE\xDE",
    "\xBD\xB1\xC0\xF8\xC5\xC6",
    "\xB1\xB6\xC2\xCA\xC5\xC6",
    "\xCD\xF2\xC4\xDC\xC5\xC6",
    "\xB2\xA3\xC1\xA7\xC5\xC6",
    "\xB8\xD6\xCC\xFA\xC5\xC6",
    "\xCA\xAF\xCD\xB7\xC5\xC6",
    "\xBB\xC6\xBD\xF0\xC5\xC6",
    "\xD0\xD2\xD4\xCB\xC5\xC6"
};

const char *g_enhancement_hint[CARD_ENHANCEMENT_COUNT] = {
    "",
    "#d#1Bonus Card#-",
    "#d#1Mult Card#-",
    "#d#1Wild Card#-",
    "#d#1Glass Card#-",
    "#d#1Steel Card#-",
    "#d#1Stone Card#-",
    "#d#1Gold Card#-",
    "#d#1Lucky Card#-"
};

const char *g_edition_names[CARD_EDITION_COUNT] = {
    "\xB1\xEA\xD7\xBC",
    "\xC9\xC1\xB2\xAD",
    "\xC8\xAB\xCF\xA2",
    "\xB6\xE0\xB2\xCA",
    "\xB8\xBA\xC6\xAC"
};

const char *g_edition_hint[CARD_EDITION_COUNT] = {
    "",
    "#d#1Foil#- (#3+50#- Chips)",
    "#d#1Holographic#- (#2+10#- Mult)",
    "#d#1Polychrome#- (#1#cx1.5#- Mult)",
    "#d#1Negative#-"
};

const char *g_rarity_hint[JOKER_RARITY_COUNT] = {
    "#e#1Common#-",
    "#f#1Uncommon#-",
    "#g#1Rare#-",
    "#d#1Legendary#-"
};

const char *g_short_rank_name[CARD_RANK_COUNT] = {
    "2",
    "3",
    "4",
    "5",
    "6",
    "7",
    "8",
    "9",
    "10",
    "J",
    "Q",
    "K",
    "A"
};

double game_get_ante_base_score()
{
    static const double ante_score[3][39] = {
        {
            100, 300, 800, 2000, 5000, 11000, 20000, 35000, 50000, 110000,
            560000, 7200000, 300000000, 47000000000.0, 2.9e13, 7.7e16,
            8.6e20, 4.2e25, 9.2e30, 9.2e36, 4.3e43, 9.7e50, 1.0e59,
            5.8e67, 1.6e77, 2.4e87, 1.9e98, 8.4e109, 2.0e122,
            2.7e135, 2.1e149, 9.9e163, 2.7e179, 4.4e195, 4.4e212,
            2.8e230, 1.1e249, 2.7e268, 4.5e288
        },
        {
            100, 300, 900, 2600, 8000, 20000, 36000, 60000, 100000, 230000,
            1100000, 14000000, 600000000, 94000000000.0, 5.8e13, 1.5e17,
            1.7e21, 8.4e25, 1.8e31, 1.8e37, 8.6e43, 1.9e51, 2.1e59,
            1.1e68, 3.3e77, 4.9e87, 3.9e98, 1.6e110, 4.0e122,
            5.5e135, 4.3e149, 1.9e164, 5.4e179, 8.9e195, 8.9e212,
            5.6e230, 2.2e249, 5.5e268, 9.0e288
        },
        {
            100, 300, 1000, 3200, 9000, 25000, 60000, 110000, 200000, 460000,
            2200000, 29000000, 1200000000, 1.8e11, 1.1e14, 3.0e17,
            3.4e21, 1.6e26, 3.7e31, 3.7e37, 1.7e44, 3.8e51, 4.2e59,
            2.3e68, 6.6e77, 9.8e87, 7.8e98, 3.3e110, 8.1e122,
            1.1e136, 8.6e149, 3.9e164, 1.0e180, 1.7e196, 1.7e213,
            1.1e231, 4.4e249, 1.1e269, 1.8e289
        }
    };

    int scaling = CLAMP(g_game_state.ante_score_scaling, 0, 2);
    int ante = CLAMP(g_game_state.ante, 0, 38);
    if (g_game_state.ante > 38) return DBL_MAX;
    return ante_score[scaling][ante];
}

void game_select_new_boss_blind()
{
    int candidates[BOSS_BLIND_COUNT];
    int candidate_count = 0;
    bool showdown = g_game_state.ante > 0 && g_game_state.ante % 8 == 0;

    for (int i = 0; i < BOSS_BLIND_COUNT; i++)
    {
        struct BossBlindType *boss = &g_boss_blind_types[i];
        if (boss->showdown != showdown) continue;
        if (g_game_state.ante < boss->min_ante) continue;
        candidates[candidate_count++] = i;
    }

    if (candidate_count == 0)
    {
        for (int i = 0; i < BOSS_BLIND_COUNT; i++)
        {
            if (g_boss_blind_types[i].showdown == showdown)
            {
                candidates[candidate_count++] = i;
            }
        }
    }

    g_game_state.boss_blind_type = candidate_count > 0 ? candidates[game_util_rand(0, candidate_count - 1)] : BOSS_BLIND_HOOK;
}

static int game_get_next_blind_tag()
{
    int candidates[BLIND_TAG_COUNT];
    int candidate_count = 0;
    for (int i = 0; i < BLIND_TAG_COUNT; i++)
    {
        if (g_game_state.ante < g_blind_tag_types[i].min_ante) continue;
        if (strcmp(g_blind_tag_types[i].name, "\xCB\xD9\xB6\xC8\xB1\xEA\xC7\xA9") &&
            strcmp(g_blind_tag_types[i].name, "\xBE\xAD\xBC\xC3\xB1\xEA\xC7\xA9") &&
            strcmp(g_blind_tag_types[i].name, "Boss \xB1\xEA\xC7\xA9"))
        {
            continue;
        }
        candidates[candidate_count++] = i;
    }
    return candidate_count > 0 ? candidates[game_util_rand(0, candidate_count - 1)] : 0;
}

static void game_select_new_blind_tags()
{
    g_game_state.blind_tags[GAME_BLIND_SMALL] = game_get_next_blind_tag();
    g_game_state.blind_tags[GAME_BLIND_LARGE] = game_get_next_blind_tag();
    g_game_state.blind_tags[GAME_BLIND_BOSS] = -1;
}

static void game_apply_skip_tag(int tag_type)
{
    if (tag_type < 0 || tag_type >= BLIND_TAG_COUNT) return;

    g_game_state.skipped_blinds++;
    if (!strcmp(g_blind_tag_types[tag_type].name, "\xCB\xD9\xB6\xC8\xB1\xEA\xC7\xA9"))
    {
        g_game_state.wealth += g_game_state.skipped_blinds * 5;
    }
    else if (!strcmp(g_blind_tag_types[tag_type].name, "\xBE\xAD\xBC\xC3\xB1\xEA\xC7\xA9"))
    {
        g_game_state.wealth += MIN(g_game_state.wealth, 40);
    }
    else if (!strcmp(g_blind_tag_types[tag_type].name, "Boss \xB1\xEA\xC7\xA9"))
    {
        game_select_new_boss_blind();
    }
}

void game_init_joker(struct Joker *joker)
{
    joker->param1 = 0;
    joker->repeat = 0;
    joker->value = g_joker_types[joker->type].value;
    joker->disabled = false;
    joker->face_down = false;
    game_init_draw_object(&(joker->draw));
    switch(joker->type)
    {
        case JOKER_TYPE_LOYALTY_CARD:
            joker->param1 = 5;
            break;
        case JOKER_TYPE_POPCORN:
            joker->param1 = 5;
            break;
        case JOKER_TYPE_ANCIENT_JOKER:
            joker->param1 = game_util_rand(0, 3);
            break;
        case JOKER_TYPE_TO_DO_LIST:
            joker->param1 = game_util_get_random_poker_hand();
            break;
        case JOKER_TYPE_ICE_CREAM:
            joker->param1 = 20;
            break;
        case JOKER_TYPE_LUCKY_CAT:
            joker->param1 = 100;
            break;
        case JOKER_TYPE_ROCKET:
            joker->param1 = 1;
            break;
        case JOKER_TYPE_GREEN_JOKER:
            joker->param1 = 0;
            break;
        default:
            break;
    }
}

double game_get_current_blind_score()
{
    return game_get_blind_score(g_game_state.blind);
}

double game_get_blind_score(int blind)
{
    double score = game_get_ante_base_score();
    if (g_game_state.deck_type == DECK_TYPE_PLASMA) score *= 2.0;

    if (blind == GAME_BLIND_BOSS &&
        g_game_state.boss_blind_type >= 0 &&
        g_game_state.boss_blind_type < BOSS_BLIND_COUNT)
    {
        return score * g_boss_blind_types[g_game_state.boss_blind_type].score_mult;
    }

    return score * (1.0 + (double)blind * 0.5);
}

void game_set_card_name(struct Card *card, char *name)
{
    char rank[10];

    if (card->enhancement == CARD_ENHANCEMENT_STONE)
    {
        strcpy(name, "\xCA\xAF\xCD\xB7\xC5\xC6");
        return;
    }

    switch (card->rank)
    {
        case CARD_RANK_JACK:
            strcpy(rank, "J");
            break;
        case CARD_RANK_QUEEN:
            strcpy(rank, "Q");
            break;
        case CARD_RANK_KING:
            strcpy(rank, "K");
            break;
        case CARD_RANK_ACE:
            strcpy(rank, "A");
            break;
        default:
            sprintf(rank, "%d", card->rank + 2);
    }

    char suit[10];

    switch (card->suit)
    {
        case CARD_SUIT_HEARTS:
            strcpy(suit, "\xBA\xEC\xCC\xD2");
            break;
        case CARD_SUIT_DIAMONDS:
            strcpy(suit, "\xB7\xBD\xBF\xE9");
            break;
        case CARD_SUIT_CLUBS:
            strcpy(suit, "\xC3\xB7\xBB\xA8");
            break;
        case CARD_SUIT_SPADES:
            strcpy(suit, "\xBA\xDA\xCC\xD2");
            break;
    }

    sprintf(name, "%s of %s", rank, suit);
}

int game_poker_hand_sort_by_rank(const void *a, const void *b)
{
    struct CardIndex card_a = *((struct CardIndex *)a);
    struct CardIndex card_b = *((struct CardIndex *)b);

    if (card_a.card == NULL) return 1;
    if (card_b.card == NULL) return -1;

    int rank_a = card_a.card->enhancement == CARD_ENHANCEMENT_STONE ? -1 : card_a.card->rank;
    int rank_b = card_b.card->enhancement == CARD_ENHANCEMENT_STONE ? -1 : card_b.card->rank;

    return rank_a - rank_b;
}

// Get selected cards poker hand
//
// cards -> Array of card pointers to get the poker hand from
// card_count -> Length of the array of card pointers
// scoring_cards -> Array of indexes, used as an output
// scoring_cards_count -> Length of the array of indexes, used as an output

int game_get_selected_poker_hand(struct Card *cards[], int card_count, int scoring_cards[], int *scoring_cards_count)
{
    int i;
    bool skip = false;

    struct CardIndex selected_cards[5];
    int current_select_card = 0;

    // get selected cards
    for(i = 0; i < card_count; i++)
    {
        selected_cards[current_select_card].card = cards[i];
        selected_cards[current_select_card++].index = i;
    }
    for(i = card_count; i < 5; i++)
    {
        selected_cards[current_select_card].card = NULL;
        selected_cards[current_select_card++].index = -1;
    }

    // sort selected cards by rank
    qsort((void*)selected_cards, 5, sizeof(struct CardIndex), game_poker_hand_sort_by_rank);

    // Set by default the scoring cards to all cards if card_count is 5
    if (card_count == 5)
    {
        for (int i = 0; i < 5; i++)
        {
            scoring_cards[i] = i;
        }
        *scoring_cards_count = 5;
    }

    // Check for flush five
    if (card_count == 5)
    {
        skip = false;
        for(i = 1; i < 5; i++)
        {
            if (!game_util_are_2_cards_same_rank(selected_cards[i].card, selected_cards[i-1].card))
            {
                skip = true;
                break;
            }
        }
        if (!game_util_are_cards_same_suit(cards, 5)) skip = true;
        if (!skip) return GAME_POKER_HAND_FLUSH_FIVE;
    }

    // Check for five of a kind
    if (card_count == 5)
    {
        skip = false;
        for(i = 1; i < 5; i++)
        {
            if (!game_util_are_2_cards_same_rank(selected_cards[i].card, selected_cards[i-1].card))
            {
                skip = true;
                break;
            }
        }
        if (!skip) return GAME_POKER_HAND_FIVE_OF_A_KIND;
    }

    // Check for flush five
    // XXYYY or XXXYY
    if (card_count == 5)
    {
        if (((game_util_are_2_cards_same_rank(selected_cards[0].card, selected_cards[1].card) &&
              game_util_are_2_cards_same_rank(selected_cards[2].card, selected_cards[3].card) &&
              game_util_are_2_cards_same_rank(selected_cards[3].card, selected_cards[4].card)) ||
            (game_util_are_2_cards_same_rank(selected_cards[0].card, selected_cards[1].card) &&
             game_util_are_2_cards_same_rank(selected_cards[1].card, selected_cards[2].card) &&
             game_util_are_2_cards_same_rank(selected_cards[3].card, selected_cards[4].card))) &&
            game_util_are_cards_same_suit(cards, 5))
        {
            return GAME_POKER_HAND_FLUSH_FIVE;
        }
    }

    // Check for straight flush
    if (card_count == 5)
    {
        skip = false;
        for(i = 1; i < 5; i++)
        {
            if (!game_util_are_cards_rank_consecutive(selected_cards[i].card, selected_cards[i-1].card))
            {
                skip = true;
                break;
            }
        }
        if (!skip && game_util_are_cards_same_suit(cards, 5)) return GAME_POKER_HAND_STRAIGHT_FLUSH;
    }

    // Check for four of a kind
    if (card_count >= 4)
    {
        int same_rank_count = 0;
        for(i = 1; i < card_count; i++)
        {
            if (game_util_are_2_cards_same_rank(selected_cards[i].card, selected_cards[i-1].card))
            {
                if (same_rank_count == 0) same_rank_count = 2; else same_rank_count++;

                if (same_rank_count == 4)
                {
                    scoring_cards[0] = selected_cards[i-3].index;
                    scoring_cards[1] = selected_cards[i-2].index;
                    scoring_cards[2] = selected_cards[i-1].index;
                    scoring_cards[3] = selected_cards[i].index;
                    *scoring_cards_count = 4;

                    if (selected_cards[0].card->enhancement == CARD_ENHANCEMENT_STONE)
                    {
                        scoring_cards[4] = selected_cards[0].index;
                        *scoring_cards_count = 5;
                    }

                    return GAME_POKER_HAND_FOUR_OF_A_KIND;
                }
            }
            else
            {
                same_rank_count = 0;
            }
        }
    }

    // Check for flush
    if (card_count == 5)
    {
        if (game_util_are_cards_same_suit(cards, 5))
        {
            return GAME_POKER_HAND_FLUSH;
        }
    }

    // Check for full house
    // XXYYY or XXXYY
    if (card_count == 5)
    {
        if ((game_util_are_2_cards_same_rank(selected_cards[0].card, selected_cards[1].card) &&
        game_util_are_2_cards_same_rank(selected_cards[2].card, selected_cards[3].card) &&
        game_util_are_2_cards_same_rank(selected_cards[3].card, selected_cards[4].card)) ||
      (game_util_are_2_cards_same_rank(selected_cards[0].card, selected_cards[1].card) &&
       game_util_are_2_cards_same_rank(selected_cards[1].card, selected_cards[2].card) &&
       game_util_are_2_cards_same_rank(selected_cards[3].card, selected_cards[4].card)))
        {
            return GAME_POKER_HAND_FULL_HOUSE;
        }
    }

    // Check for straight
    if (card_count == 5)
    {
        skip = false;
        for(i = 1; i < 5; i++)
        {
            if (!game_util_are_cards_rank_consecutive(selected_cards[i].card, selected_cards[i-1].card))
            {
                skip = true;
                break;
            }
        }
        if (!skip) return GAME_POKER_HAND_STRAIGHT;
    }

    // Check for three of a kind
    if (card_count >= 3)
    {
        int same_rank_count = 0;
        for(i = 1; i < card_count; i++)
        {
            if (game_util_are_2_cards_same_rank(selected_cards[i].card, selected_cards[i-1].card))
            {
                if (same_rank_count == 0) same_rank_count = 2; else same_rank_count++;

                if (same_rank_count == 3)
                {
                    scoring_cards[0] = selected_cards[i-2].index;
                    scoring_cards[1] = selected_cards[i-1].index;
                    scoring_cards[2] = selected_cards[i].index;
                    *scoring_cards_count = 3;

                    for(int j = 0; j < card_count - 3; j++)
                    {
                        if (selected_cards[j].card->enhancement == CARD_ENHANCEMENT_STONE)
                        {
                            scoring_cards[*scoring_cards_count] = selected_cards[j].index;
                            *scoring_cards_count = *scoring_cards_count + 1;
                        }
                    }

                    return GAME_POKER_HAND_THREE_OF_A_KIND;
                }
            }
            else
            {
                same_rank_count = 0;
            }
        }
    }

    // Check for two pairs
    if (card_count >= 4)
    {
        int same_rank_count = 0;
        int pair_count = 0;
        for(i = 1; i < card_count; i++)
        {
            if (game_util_are_2_cards_same_rank(selected_cards[i].card, selected_cards[i-1].card))
            {
                if (same_rank_count == 0) same_rank_count = 2; else same_rank_count++;

                if (same_rank_count == 2 && pair_count == 1)
                {
                    scoring_cards[2] = selected_cards[i-1].index;
                    scoring_cards[3] = selected_cards[i].index;
                    *scoring_cards_count = 4;

                    if (selected_cards[0].card->enhancement == CARD_ENHANCEMENT_STONE)
                    {
                        scoring_cards[4] = selected_cards[0].index;
                        *scoring_cards_count = 5;
                    }

                    return GAME_POKER_HAND_TWO_PAIR;
                }
            }
            else
            {
                if (same_rank_count == 2)
                {
                    if (pair_count == 0)
                    {
                        scoring_cards[0] = selected_cards[i-2].index;
                        scoring_cards[1] = selected_cards[i-1].index;
                    }
                    pair_count++;
                }
                same_rank_count = 0;
            }
        }
    }

    // Check for pair
    if (card_count >= 2)
    {
        for(i = 1; i < card_count; i++)
        {
            if (game_util_are_2_cards_same_rank(selected_cards[i].card, selected_cards[i-1].card))
            {
                scoring_cards[0] = selected_cards[i-1].index;
                scoring_cards[1] = selected_cards[i].index;
                *scoring_cards_count = 2;

                for(int j = 0; j < card_count - 2; j++)
                {
                    if (selected_cards[j].card->enhancement == CARD_ENHANCEMENT_STONE)
                    {
                        scoring_cards[*scoring_cards_count] = selected_cards[j].index;
                        *scoring_cards_count = *scoring_cards_count + 1;
                    }
                }

                return GAME_POKER_HAND_PAIR;
            }
        }
    }

    // Check high card
    if (card_count > 0)
    {
        scoring_cards[0] = selected_cards[card_count-1].index;
        *scoring_cards_count = 1;

        for(int j = 0; j < card_count - 1; j++)
        {
            if (selected_cards[j].card->enhancement == CARD_ENHANCEMENT_STONE)
            {
                scoring_cards[*scoring_cards_count] = selected_cards[j].index;
                *scoring_cards_count = *scoring_cards_count + 1;
            }
        }

        return GAME_POKER_HAND_HIGH_CARD;
    }

    return GAME_POKER_HAND_NONE;
}

void game_discard_card(int i)
{
    for(int j = i+1; j < g_game_state.hand.card_count; j++)
    {
        g_game_state.hand.cards[j - 1] = g_game_state.hand.cards[j];
    }

    g_game_state.hand.card_count--;
}

void game_set_card_hand_positions()
{
    // set cards positions in hand
    for(int i = 0; i < g_game_state.hand.card_count; i++)
    {
        g_game_state.hand.cards[i]->draw.initial_x = g_game_state.hand.cards[i]->draw.final_x = g_game_state.hand.cards[i]->draw.x = DRAW_HAND_X - (CARD_WIDTH / 2.0f) + (i + 1) * DRAW_HAND_WIDTH / ((float)g_game_state.hand.card_count + 1.0f);
        g_game_state.hand.cards[i]->draw.initial_y = g_game_state.hand.cards[i]->draw.final_y = g_game_state.hand.cards[i]->draw.y = g_game_state.hand.cards[i]->selected ? game_get_hand_y() - 10.0f : game_get_hand_y();
    }
}

bool game_buy_booster()
{
    struct BoosterPack *booster = &(g_game_state.shop.boosters[g_game_state.highlighted_item].booster);
    if (!game_util_can_buy(game_util_get_booster_price(booster))) return false;
    automated_event_push(AUTOMATED_EVENT_OPEN_BOOSTER, 0);
    return true;
}

float g_hand_y = DRAW_HAND_Y;

void game_set_hand_y(float y)
{
    g_hand_y = y;
}

float game_get_hand_y()
{
    return g_hand_y;
}

void game_set_initial_position(struct DrawObject *draw)
{
    draw->initial_x = draw->x;
    draw->initial_y = draw->y;
}

void game_set_card_hand_initial_positions()
{
    // set cards positions in hand
    for(int i = 0; i < g_game_state.hand.card_count; i++)
    {
        g_game_state.hand.cards[i]->draw.initial_x = g_game_state.hand.cards[i]->draw.x;
        g_game_state.hand.cards[i]->draw.initial_y = g_game_state.hand.cards[i]->draw.y;
    }
}

void game_set_card_hand_final_positions()
{
    // set cards positions in hand
    for(int i = 0; i < g_game_state.hand.card_count; i++)
    {
        g_game_state.hand.cards[i]->draw.final_x = DRAW_HAND_X - (CARD_WIDTH / 2.0f) + (i + 1) * DRAW_HAND_WIDTH / ((float)g_game_state.hand.card_count + 1.0f);
        g_game_state.hand.cards[i]->draw.final_y = g_game_state.hand.cards[i]->selected ? game_get_hand_y() - 10.0f : game_get_hand_y();
    }
}

void game_draw_card_into_hand()
{
    struct Card *card = g_game_state.current_deck.cards[g_game_state.current_deck.card_count - 1];
    card->selected = false;
    card->face_down = false;

    if (game_util_is_boss_blind_active(BOSS_BLIND_HOUSE) &&
        g_game_state.hands_played_in_round == 0)
    {
        card->face_down = true;
    }
    if (game_util_is_boss_blind_active(BOSS_BLIND_FISH) &&
        g_game_state.hands_played_in_round > 0)
    {
        card->face_down = true;
    }
    if (game_util_is_boss_blind_active(BOSS_BLIND_WHEEL) &&
        game_util_chance_occurs(1, 7))
    {
        card->face_down = true;
    }
    if (game_util_is_boss_blind_active(BOSS_BLIND_MARK) &&
        game_util_is_card_face(card))
    {
        card->face_down = true;
    }

    g_game_state.hand.cards[g_game_state.hand.card_count] = card;
    g_game_state.hand.cards[g_game_state.hand.card_count]->draw.x = g_game_state.hand.cards[g_game_state.hand.card_count]->draw.initial_x = 400;
    g_game_state.hand.cards[g_game_state.hand.card_count]->draw.y = g_game_state.hand.cards[g_game_state.hand.card_count]->draw.initial_y = 200;
    g_game_state.hand.card_count++;
    g_game_state.current_deck.card_count--;

    // game_set_card_hand_positions();
}

void game_ingame_discard_played_hand()
{
    g_game_state.played_hand.card_count = 0;
}

bool game_shop_buy_highlighted_item(bool use_item)
{
    if (g_game_state.shop.items[g_game_state.highlighted_item].type == ITEM_TYPE_JOKER)
    {
        if (g_game_state.shop.items[g_game_state.highlighted_item].info.joker.edition != CARD_EDITION_NEGATIVE && !game_util_is_joker_slot_available()) return false;

        struct Joker *joker = &(g_game_state.shop.items[g_game_state.highlighted_item].info.joker);

        if (!game_util_can_buy(game_util_get_joker_buy_price(joker))) return false;

        g_game_state.wealth -= game_util_get_joker_buy_price(joker);
        audio_play_sfx(AUDIO_SFX_COIN);

        if (!use_item) automated_event_set(AUTOMATED_EVENT_BUY_JOKER, 0);

        return true;
    }
    else if (g_game_state.shop.items[g_game_state.highlighted_item].type == ITEM_TYPE_PLANET)
    {
        if (!use_item && !game_util_is_consumable_slot_available()) return false;

        struct Planet *planet = &(g_game_state.shop.items[g_game_state.highlighted_item].info.planet);

        if (!game_util_can_buy(game_util_get_planet_buy_price(planet))) return false;

        g_game_state.wealth -= game_util_get_planet_buy_price(planet);
        audio_play_sfx(use_item ? AUDIO_SFX_TAROT : AUDIO_SFX_COIN);

        if (!use_item) automated_event_set(AUTOMATED_EVENT_BUY_CONSUMABLE, 0);
        if (use_item) automated_event_set(AUTOMATED_EVENT_USE_PLANET, 0);

        return true;
    }
    else if (g_game_state.shop.items[g_game_state.highlighted_item].type == ITEM_TYPE_TAROT)
    {
        if (!use_item && !game_util_is_consumable_slot_available()) return false;

        struct Tarot *tarot = &(g_game_state.shop.items[g_game_state.highlighted_item].info.tarot);

        if (!use_item)
        {
            if (!game_util_can_buy(game_util_get_tarot_buy_price(tarot))) return false;
            g_game_state.wealth -= game_util_get_tarot_buy_price(tarot);
            audio_play_sfx(AUDIO_SFX_COIN);
            automated_event_set(AUTOMATED_EVENT_BUY_CONSUMABLE, 0);
        }

        if (use_item)
        {
            if (!game_util_can_tarot_be_used(tarot->type)) return false;
            if (!game_util_can_buy(game_util_get_tarot_buy_price(tarot))) return false;
            g_game_state.wealth -= game_util_get_tarot_buy_price(tarot);
            audio_play_sfx(AUDIO_SFX_TAROT);
            automated_event_set(AUTOMATED_EVENT_USE_TAROT, 0);
        }

        return true;
    }
    else if (g_game_state.shop.items[g_game_state.highlighted_item].type == ITEM_TYPE_SPECTRAL)
    {
        if (!use_item && !game_util_is_consumable_slot_available()) return false;

        struct Spectral *spectral = &(g_game_state.shop.items[g_game_state.highlighted_item].info.spectral);

        if (!use_item)
        {
            if (!game_util_can_buy(game_util_get_spectral_buy_price(spectral))) return false;
            g_game_state.wealth -= game_util_get_spectral_buy_price(spectral);
            audio_play_sfx(AUDIO_SFX_COIN);
            automated_event_set(AUTOMATED_EVENT_BUY_CONSUMABLE, 0);
        }

        if (use_item)
        {
            if (!game_util_can_spectral_be_used(spectral->type)) return false;
            if (!game_util_can_buy(game_util_get_spectral_buy_price(spectral))) return false;
            g_game_state.wealth -= game_util_get_spectral_buy_price(spectral);
            audio_play_sfx(AUDIO_SFX_TAROT);
            automated_event_set(AUTOMATED_EVENT_USE_SPECTRAL, 0);
        }

        return true;
    }

    return false;
}

void game_discard_selected_cards()
{
    if (g_game_state.selected_cards_count > 0 && g_game_state.current_discards > 0)
    {
        g_game_state.current_poker_hand = GAME_POKER_HAND_NONE;
        g_game_state.current_base_chips = 0;
        g_game_state.current_base_mult = 0;

        g_game_state.stats.cards_discarded += g_game_state.selected_cards_count;

        automated_event_set(AUTOMATED_EVENT_DISCARD, 0);
        g_game_state.current_discards--;
    }
}

void game_set_shop_item_position()
{
    for(int i = 0; i < g_game_state.shop.total_items; i++)
    {
        if (g_game_state.shop.items[i].available)
        {
            struct DrawObject *draw = NULL;
            switch (g_game_state.shop.items[i].type)
            {
                case ITEM_TYPE_JOKER:
                {
                    draw = &(g_game_state.shop.items[i].info.joker.draw);
                    break;
                }
                case ITEM_TYPE_PLANET:
                {
                    draw = &(g_game_state.shop.items[i].info.planet.draw);
                    break;
                }
                case ITEM_TYPE_TAROT:
                {
                    draw = &(g_game_state.shop.items[i].info.tarot.draw);
                    break;
                }
                case ITEM_TYPE_SPECTRAL:
                {
                    draw = &(g_game_state.shop.items[i].info.spectral.draw);
                    break;
                }
                case ITEM_TYPE_CARD:
                {
                    draw = &(g_game_state.shop.items[i].info.card.draw);
                    break;
                }
            }
            game_init_draw_object(draw);
            draw->initial_x = draw->final_x = draw->x = DRAW_SHOP_SINGLE_X - (CARD_WIDTH / 2.0f) + (i + 1) * DRAW_SHOP_SINGLE_WIDTH / ((float)g_game_state.shop.total_items + 1.0f);
            draw->initial_y = draw->final_y = draw->y = DRAW_SHOP_SINGLE_Y;
        }
    }
}

void game_set_shop_booster_position()
{
    for(int i = 0; i < g_game_state.shop.total_boosters; i++)
    {
        if (g_game_state.shop.boosters[i].available)
        {
            struct DrawObject *draw = &(g_game_state.shop.boosters[i].booster.draw);
            game_init_draw_object(draw);
            draw->initial_x = draw->final_x = draw->x = DRAW_SHOP_BOOSTER_X - (BOOSTER_WIDTH / 2.0f) + (i + 1) * DRAW_SHOP_BOOSTER_WIDTH / ((float)g_game_state.shop.total_boosters + 1.0f);
            draw->initial_y = draw->final_y = draw->y = DRAW_SHOP_BOOSTER_Y;
        }
    }
}

void game_set_initial_final_shop_booster_item_position()
{
    for (int i = 0; i < g_game_state.shop.booster_item_count; i++)
    {
        if (g_game_state.shop.booster_items[i].available)
        {
            struct DrawObject *draw = NULL;
            switch (g_game_state.shop.booster_items[i].type)
            {
                case ITEM_TYPE_CARD:
                    draw = &(g_game_state.shop.booster_items[i].info.card.draw);
                    break;
                case ITEM_TYPE_JOKER:
                    draw = &(g_game_state.shop.booster_items[i].info.joker.draw);
                    break;
                case ITEM_TYPE_PLANET:
                    draw = &(g_game_state.shop.booster_items[i].info.planet.draw);
                    break;
                case ITEM_TYPE_TAROT:
                    draw = &(g_game_state.shop.booster_items[i].info.tarot.draw);
                    break;
                case ITEM_TYPE_SPECTRAL:
                    draw = &(g_game_state.shop.booster_items[i].info.spectral.draw);
                    break;
            }
            game_init_draw_object(draw);
            draw->initial_x = draw->final_x = draw->x = game_util_get_item_position(i, g_game_state.shop.booster_item_count, DRAW_BOOSTER_ITEMS_X, DRAW_BOOSTER_ITEMS_WIDTH, CARD_WIDTH);
            draw->initial_y = draw->final_y = draw->y = DRAW_BOOSTER_ITEMS_Y;
        }
    }
}

void game_init_booster_items()
{
    switch(g_game_state.shop.opened_booster.type)
    {
        case BOOSTER_PACK_TYPE_ARCANA:
        {
            int excluded_tarots[200];
            int excluded_tarots_count = 0;

            g_game_state.shop.booster_total_items = g_game_state.shop.booster_item_count = 3;
            if (g_game_state.shop.opened_booster.size != BOOSTER_PACK_SIZE_NORMAL) g_game_state.shop.booster_total_items = g_game_state.shop.booster_item_count = 5;
            for(int i = 0; i < g_game_state.shop.booster_item_count; i++)
            {
                g_game_state.shop.booster_items[i].available = true;
                g_game_state.shop.booster_items[i].type = ITEM_TYPE_TAROT;
                g_game_state.shop.booster_items[i].info.tarot.type =  game_util_get_new_tarot_type(excluded_tarots, excluded_tarots_count);
                g_game_state.shop.booster_items[i].info.tarot.edition = CARD_EDITION_BASE;
                profile_discover_tarot(g_game_state.shop.booster_items[i].info.tarot.type);

                excluded_tarots[excluded_tarots_count++] = g_game_state.shop.booster_items[i].info.tarot.type;
            }
            break;
        }
        case BOOSTER_PACK_TYPE_BUFFOON:
        {
            int excluded_joker_types[200];
            int excluded_joker_types_count = 0;
            for(int j = 0; j < g_game_state.jokers.joker_count; j++)
            {
                excluded_joker_types[excluded_joker_types_count++] = g_game_state.jokers.jokers[j].type;
            }

            g_game_state.shop.booster_total_items = g_game_state.shop.booster_item_count = 2;
            if (g_game_state.shop.opened_booster.size != BOOSTER_PACK_SIZE_NORMAL) g_game_state.shop.booster_total_items = g_game_state.shop.booster_item_count = 4;
            for(int i = 0; i < g_game_state.shop.booster_item_count; i++)
            {
                g_game_state.shop.booster_items[i].available = true;
                g_game_state.shop.booster_items[i].type = ITEM_TYPE_JOKER;
                g_game_state.shop.booster_items[i].info.joker.type = game_util_get_new_joker_type(excluded_joker_types, excluded_joker_types_count, false);
                g_game_state.shop.booster_items[i].info.joker.edition = game_util_get_shop_joker_edition();
                game_init_joker(&(g_game_state.shop.booster_items[i].info.joker));
                profile_discover_joker(g_game_state.shop.booster_items[i].info.joker.type);

                excluded_joker_types[excluded_joker_types_count++] = g_game_state.shop.booster_items[i].info.joker.type;
            }
            break;
        }
        case BOOSTER_PACK_TYPE_CELESTIAL:
        {
            int excluded_planets[200];
            int excluded_planets_count = 0;
            int telescope_planet = -1;
            if (g_game_state.deck_type == DECK_TYPE_NEBULA &&
                g_game_state.stats.most_played_poker_hand != GAME_POKER_HAND_NONE)
            {
                telescope_planet = game_util_get_planet_type_of_poker_hand(g_game_state.stats.most_played_poker_hand);
            }

            g_game_state.shop.booster_total_items = g_game_state.shop.booster_item_count = 3;
            if (g_game_state.shop.opened_booster.size != BOOSTER_PACK_SIZE_NORMAL) g_game_state.shop.booster_total_items = g_game_state.shop.booster_item_count = 5;
            for(int i = 0; i < g_game_state.shop.booster_item_count; i++)
            {
                g_game_state.shop.booster_items[i].available = true;
                g_game_state.shop.booster_items[i].type = ITEM_TYPE_PLANET;
                if (i == 0 && telescope_planet >= 0)
                    g_game_state.shop.booster_items[i].info.planet.type = telescope_planet;
                else
                    g_game_state.shop.booster_items[i].info.planet.type = game_util_get_new_planet_type(excluded_planets, excluded_planets_count);
                g_game_state.shop.booster_items[i].info.planet.edition = CARD_EDITION_BASE;
                profile_discover_planet(g_game_state.shop.booster_items[i].info.planet.type);

                excluded_planets[excluded_planets_count++] = g_game_state.shop.booster_items[i].info.planet.type;
            }
            break;
        }
        case BOOSTER_PACK_TYPE_SPECTRAL:
        {
            int excluded_spectrals[200];
            int excluded_spectrals_count = 0;

            g_game_state.shop.booster_total_items = g_game_state.shop.booster_item_count = 2;
            if (g_game_state.shop.opened_booster.size != BOOSTER_PACK_SIZE_NORMAL) g_game_state.shop.booster_total_items = g_game_state.shop.booster_item_count = 4;
            for(int i = 0; i < g_game_state.shop.booster_item_count; i++)
            {
                g_game_state.shop.booster_items[i].available = true;
                g_game_state.shop.booster_items[i].type = ITEM_TYPE_SPECTRAL;
                g_game_state.shop.booster_items[i].info.spectral.type = game_util_get_new_spectral_type(excluded_spectrals, excluded_spectrals_count, true);
                g_game_state.shop.booster_items[i].info.spectral.edition = CARD_EDITION_BASE;
                profile_discover_spectral(g_game_state.shop.booster_items[i].info.spectral.type);

                excluded_spectrals[excluded_spectrals_count++] = g_game_state.shop.booster_items[i].info.spectral.type;
            }
            break;
        }
        case BOOSTER_PACK_TYPE_STANDARD:
        {
            g_game_state.shop.booster_total_items = g_game_state.shop.booster_item_count = 3;
            if (g_game_state.shop.opened_booster.size != BOOSTER_PACK_SIZE_NORMAL) g_game_state.shop.booster_total_items = g_game_state.shop.booster_item_count = 5;
            for(int i = 0; i < g_game_state.shop.booster_item_count; i++)
            {
                g_game_state.shop.booster_items[i].available = true;
                g_game_state.shop.booster_items[i].type = ITEM_TYPE_CARD;
                g_game_state.shop.booster_items[i].info.card.rank = rand() % 13;
                g_game_state.shop.booster_items[i].info.card.suit = rand() % 4;
                g_game_state.shop.booster_items[i].info.card.edition = game_util_get_random_booster_card_edition();
                int enhancement = (rand() % (CARD_ENHANCEMENT_COUNT + 3)) - 3;
                g_game_state.shop.booster_items[i].info.card.enhancement = MAX(0, enhancement);
                g_game_state.shop.booster_items[i].info.card.extra_chips = 0;
                g_game_state.shop.booster_items[i].info.card.seal = (rand() % 100 < 20) ? (rand() % (CARD_SEAL_COUNT - 1) + 1) : CARD_SEAL_NONE;
                g_game_state.shop.booster_items[i].info.card.selected = false;
            }
            break;
        }
    }

    game_set_initial_final_shop_booster_item_position();

    g_game_state.highlighted_item = 0;
    g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_BOOSTER_ITEMS;
}

void game_set_initial_final_shop_item_position()
{
    for(int i = 0; i < g_game_state.shop.item_count; i++)
    {
        if (g_game_state.shop.items[i].available)
        {
            switch (g_game_state.shop.items[i].type)
            {
                case ITEM_TYPE_JOKER:
                {
                    g_game_state.shop.items[i].info.joker.draw.initial_x = g_game_state.shop.items[i].info.joker.draw.x;
                    g_game_state.shop.items[i].info.joker.draw.final_x = game_util_get_item_position(i, g_game_state.shop.item_count, DRAW_SHOP_SINGLE_X, DRAW_SHOP_SINGLE_WIDTH, CARD_WIDTH); // DRAW_SHOP_SINGLE_X - (CARD_WIDTH / 2.0f) + (i + 1) * DRAW_SHOP_SINGLE_WIDTH / ((float)g_game_state.shop.item_count + 1.0f);
                    g_game_state.shop.items[i].info.joker.draw.final_y = DRAW_SHOP_SINGLE_Y;
                    g_game_state.shop.items[i].info.joker.draw.initial_y = g_game_state.shop.items[i].info.joker.draw.y;
                    g_game_state.shop.items[i].info.joker.draw.angle = 0.0f;
                    g_game_state.shop.items[i].info.joker.draw.scale = 1.0f;
                    g_game_state.shop.items[i].info.joker.draw.white_factor = 0.0f;
                    g_game_state.shop.items[i].info.joker.draw.alpha = 1.0f;
                }
                    break;
                default:
                    break;
            }
        }
    }
}

void game_sell_consumable()
{
    automated_event_set(AUTOMATED_EVENT_SELL_CONSUMABLE, 0);
}

bool game_use_consumable()
{
    if (g_game_state.consumables.items[g_game_state.highlighted_item].type == ITEM_TYPE_PLANET)
    {
        audio_play_sfx(AUDIO_SFX_TAROT);
        automated_event_set(AUTOMATED_EVENT_USE_PLANET, 0);
    }
    else if (g_game_state.consumables.items[g_game_state.highlighted_item].type == ITEM_TYPE_TAROT)
    {
        struct Tarot *tarot = &(g_game_state.consumables.items[g_game_state.highlighted_item].tarot);
        if (!game_util_can_tarot_be_used(tarot->type))
        {
            return false;
        }
        audio_play_sfx(AUDIO_SFX_TAROT);
        automated_event_set(AUTOMATED_EVENT_USE_TAROT, 0);
    }
    else if (g_game_state.consumables.items[g_game_state.highlighted_item].type == ITEM_TYPE_SPECTRAL)
    {
        struct Spectral *spectral = &(g_game_state.consumables.items[g_game_state.highlighted_item].spectral);
        if (!game_util_can_spectral_be_used(spectral->type))
        {
            return false;
        }
        audio_play_sfx(AUDIO_SFX_TAROT);
        automated_event_set(AUTOMATED_EVENT_USE_SPECTRAL, 0);
    }

    return true;
}

bool game_use_booster_item()
{
    switch (g_game_state.shop.booster_items[g_game_state.highlighted_item].type)
    {
        case ITEM_TYPE_CARD:
        {
            audio_play_sfx(AUDIO_SFX_CARD);
            automated_event_push(AUTOMATED_EVENT_ADD_BOOSTER_CARD, 0);
            break;
        }
        case ITEM_TYPE_JOKER:
        {
            if (g_game_state.shop.booster_items[g_game_state.highlighted_item].info.joker.edition != CARD_EDITION_NEGATIVE && !game_util_is_joker_slot_available()) return false;

            audio_play_sfx(AUDIO_SFX_COIN);
            automated_event_set(AUTOMATED_EVENT_BUY_JOKER, 0);
            break;
        }
        case ITEM_TYPE_PLANET:
        {
            audio_play_sfx(AUDIO_SFX_TAROT);
            automated_event_set(AUTOMATED_EVENT_USE_PLANET, 0);
            break;
        }
        case ITEM_TYPE_TAROT:
        {
            struct Tarot *tarot = &(g_game_state.shop.booster_items[g_game_state.highlighted_item].info.tarot);
            if (!game_util_can_tarot_be_used(tarot->type))
            {
                return false;
            }
            audio_play_sfx(AUDIO_SFX_TAROT);
            automated_event_set(AUTOMATED_EVENT_USE_TAROT, 0);
            break;
        }
        case ITEM_TYPE_SPECTRAL:
        {
            struct Spectral *spectral = &(g_game_state.shop.booster_items[g_game_state.highlighted_item].info.spectral);
            if (!game_util_can_spectral_be_used(spectral->type))
            {
                return false;
            }
            audio_play_sfx(AUDIO_SFX_TAROT);
            automated_event_set(AUTOMATED_EVENT_USE_SPECTRAL, 0);
            break;
        }
    }

    return true;
}

void game_sell_joker()
{
    automated_event_set(AUTOMATED_EVENT_SELL_JOKER, 0);
}

void game_remove_joker(int index)
{
    if (g_game_state.jokers.jokers[index].edition == CARD_EDITION_NEGATIVE) g_game_state.jokers.negative_count--;
    for(int j = index+1; j < g_game_state.jokers.joker_count; j++)
    {
        g_game_state.jokers.jokers[j - 1] = g_game_state.jokers.jokers[j];
    }
    g_game_state.jokers.joker_count--;
}

void game_set_initial_final_joker_position()
{
    for(int i = 0; i < g_game_state.jokers.joker_count; i++)
    {
        g_game_state.jokers.jokers[i].draw.initial_x = g_game_state.jokers.jokers[i].draw.x;
        g_game_state.jokers.jokers[i].draw.final_x = game_util_get_item_position(i, g_game_state.jokers.joker_count, DRAW_JOKERS_X, DRAW_JOKERS_WIDTH, CARD_WIDTH); // DRAW_JOKERS_X - (CARD_WIDTH / 2.0f) + (i + 1) * DRAW_JOKERS_WIDTH / ((float)g_game_state.jokers.joker_count + 1.0f);
        g_game_state.jokers.jokers[i].draw.final_y = DRAW_JOKERS_Y;
        g_game_state.jokers.jokers[i].draw.initial_y = g_game_state.jokers.jokers[i].draw.y;
        g_game_state.jokers.jokers[i].draw.angle = 0.0f;
        g_game_state.jokers.jokers[i].draw.scale = 1.0f;
    }
}

void game_set_joker_position()
{
    for(int i = 0; i < g_game_state.jokers.joker_count; i++)
    {
        g_game_state.jokers.jokers[i].draw.initial_x = g_game_state.jokers.jokers[i].draw.final_x = g_game_state.jokers.jokers[i].draw.x = game_util_get_item_position(i, g_game_state.jokers.joker_count, DRAW_JOKERS_X, DRAW_JOKERS_WIDTH, CARD_WIDTH); //DRAW_JOKERS_X - (CARD_WIDTH / 2.0f) + (i + 1) * DRAW_JOKERS_WIDTH / ((float)g_game_state.jokers.joker_count + 1.0f);
        g_game_state.jokers.jokers[i].draw.initial_y = g_game_state.jokers.jokers[i].draw.final_y = g_game_state.jokers.jokers[i].draw.y = DRAW_JOKERS_Y;
        g_game_state.jokers.jokers[i].draw.angle = 0.0f;
        g_game_state.jokers.jokers[i].draw.scale = 1.0f;
    }
}

void game_set_initial_final_consumable_position()
{
    struct DrawObject *draw = NULL;
    for(int i = 0; i < g_game_state.consumables.item_count; i++)
    {
        if (g_game_state.consumables.items[i].type == ITEM_TYPE_PLANET)
            draw = &(g_game_state.consumables.items[i].planet.draw);
        else if (g_game_state.consumables.items[i].type == ITEM_TYPE_TAROT)
            draw = &(g_game_state.consumables.items[i].tarot.draw);
        else
            draw = &(g_game_state.consumables.items[i].spectral.draw);
        draw->initial_x = draw->x;
        draw->final_x = game_util_get_item_position(i, g_game_state.consumables.item_count, DRAW_CONSUMABLES_X, DRAW_CONSUMABLES_WIDTH, CARD_WIDTH); //DRAW_CONSUMABLES_X - (CARD_WIDTH / 2.0f) + (i + 1) * DRAW_CONSUMABLES_WIDTH / ((float)g_game_state.consumables.item_count + 1.0f);
        draw->final_y = DRAW_JOKERS_Y;
        draw->initial_y = draw->y;
        draw->angle = 0.0f;
        draw->scale = 1.0f;
    }
}

void game_set_card_played_hand_final_position()
{
    for(int i = 0; i < g_game_state.played_hand.card_count; i++)
    {
        g_game_state.played_hand.cards[i]->draw.initial_x = g_game_state.played_hand.cards[i]->draw.x;
        g_game_state.played_hand.cards[i]->draw.initial_y = g_game_state.played_hand.cards[i]->draw.y;
        g_game_state.played_hand.cards[i]->draw.final_x = DRAW_HAND_X - (CARD_WIDTH / 2.0f) + (i + 1) * DRAW_HAND_WIDTH / ((float)g_game_state.played_hand.card_count + 1.0f);
        g_game_state.played_hand.cards[i]->draw.final_y = (g_game_state.played_hand.cards[i]->selected ? DRAW_SCORING_CARDS_Y : DRAW_PLAYED_CARDS_Y);
    }
}

void game_move_selected_cards_to_played_cards()
{
    struct Card *new_hand[MAX_CARDS];
    int count = 0;
    g_game_state.played_hand.card_count = 0;
    for(int i = 0; i < g_game_state.hand.card_count; i++)
    {
        if (g_game_state.hand.cards[i]->selected)
        {
            g_game_state.hand.cards[i]->selected = false;
            g_game_state.hand.cards[i]->face_down = false;
            g_game_state.played_hand.cards[g_game_state.played_hand.card_count++] = g_game_state.hand.cards[i];
        }
        else
        {
            new_hand[count++] = g_game_state.hand.cards[i];
        }
    }

    g_game_state.selected_cards_count = 0;
    for(int i = 0; i < count; i++)
    {
        g_game_state.hand.cards[i] = new_hand[i];
    }
    g_game_state.hand.card_count = count;
}

void game_set_scoring_cards_in_played_hand()
{
    int scoring_cards[5];
    int scoring_card_count = 0;

    struct Card *cards[5];
    for(int i = 0; i < g_game_state.played_hand.card_count; i++)
    {
        cards[i] = g_game_state.played_hand.cards[i];
    }

    g_game_state.current_poker_hand = game_get_selected_poker_hand(cards, g_game_state.played_hand.card_count, scoring_cards, &scoring_card_count);
    if (game_util_has_joker_type(JOKER_TYPE_SPLASH))
    {
        for(int i = 0; i < g_game_state.played_hand.card_count; i++)
        {
            g_game_state.played_hand.cards[i]->selected = true;
        }
        g_game_state.scoring_card_count = g_game_state.played_hand.card_count;
    }
    else
    {
        for(int i = 0; i < scoring_card_count; i++)
        {
            g_game_state.played_hand.cards[scoring_cards[i]]->selected = true;
        }
        g_game_state.scoring_card_count = scoring_card_count;
    }
}

int game_cmp_sort_by_rank(const void *a, const void *b)
{
    int rank_a = (*(struct Card **)a)->enhancement == CARD_ENHANCEMENT_STONE ? -1 : (*(struct Card **)a)->rank;
    int rank_b = (*(struct Card **)b)->enhancement == CARD_ENHANCEMENT_STONE ? -1 : (*(struct Card **)b)->rank;
    int suit_a = (*(struct Card **)a)->enhancement == CARD_ENHANCEMENT_STONE ? -1 : (*(struct Card **)a)->suit;
    int suit_b = (*(struct Card **)b)->enhancement == CARD_ENHANCEMENT_STONE ? -1 : (*(struct Card **)b)->suit;
    int r_a = (int)(*(struct Card **)a)->draw.r;
    int r_b = (int)(*(struct Card **)b)->draw.r;
    return (rank_a == rank_b ? (suit_a == suit_b ? r_b - r_a : suit_b - suit_a) : rank_b - rank_a);
}

void game_sort_hand_by_rank()
{
    qsort(g_game_state.hand.cards, g_game_state.hand.card_count, sizeof(struct Card*), game_cmp_sort_by_rank);
}

int game_cmp_sort_by_suit(const void *a, const void *b)
{
    int suit_a = (*(struct Card **)a)->enhancement == CARD_ENHANCEMENT_STONE ? -1 : (*(struct Card **)a)->suit;
    int suit_b = (*(struct Card **)b)->enhancement == CARD_ENHANCEMENT_STONE ? -1 : (*(struct Card **)b)->suit;
    int rank_a = (*(struct Card **)a)->enhancement == CARD_ENHANCEMENT_STONE ? -1 : (*(struct Card **)a)->rank;
    int rank_b = (*(struct Card **)b)->enhancement == CARD_ENHANCEMENT_STONE ? -1 : (*(struct Card **)b)->rank;
    int r_a = (int)(*(struct Card **)a)->draw.r;
    int r_b = (int)(*(struct Card **)b)->draw.r;
    return suit_a == suit_b ? (rank_a == rank_b ? r_b - r_a : rank_b - rank_a) : suit_b - suit_a;
}

void game_sort_hand_by_suit()
{
    qsort(g_game_state.hand.cards, g_game_state.hand.card_count, sizeof(struct Card*), game_cmp_sort_by_suit);
}

void game_sort_hand()
{
    switch (g_game_state.sort_criteria)
    {
        case SORT_CRITERIA_RANK:
            game_sort_hand_by_rank();
            break;
        case SORT_CRITERIA_SUIT:
            game_sort_hand_by_suit();
            break;
    }
}

void game_reset_round_hands_and_discards()
{
    g_game_state.current_hands = game_util_get_hands();
    g_game_state.current_discards = game_util_get_discards();
    if (game_util_is_boss_blind_active(BOSS_BLIND_WATER)) g_game_state.current_discards = 0;
    if (game_util_is_boss_blind_active(BOSS_BLIND_NEEDLE)) g_game_state.current_hands = 1;
}

void game_start_ingame()
{
    g_hand_not_allowed = false;
    g_game_state.stage = GAME_STAGE_INGAME;
    g_game_state.sub_stage = GAME_SUBSTAGE_INGAME_PICK_HAND;
    g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_HAND;
    game_util_copy_deck(&g_game_state.full_deck, &g_game_state.current_deck);
    game_util_shuffle_deck(&g_game_state.current_deck);
    g_game_state.hand.card_count = 0;
    g_game_state.played_hand.card_count = 0;
    g_game_state.highlighted_item = 0;
    g_game_state.selected_cards_count = 0;
    g_game_state.current_poker_hand = GAME_POKER_HAND_NONE;
    g_game_state.score = 0;
    g_game_state.current_base_chips = 0;
    g_game_state.current_base_mult = 0;
    g_game_state.show_highlighted_card = true;
    g_game_state.cash_out_value = 0;
    g_game_state.cash_out_blind = -1;
    g_game_state.cash_out_hands = -1;
    g_game_state.cash_out_interest = -1;
    g_game_state.cash_out_jokers = -1;
    g_game_state.cash_out_done = false;
    g_game_state.round++;

    g_game_state.hands_played_in_round = 0;
    g_game_state.boss_played_hand_mask = 0;
    g_game_state.boss_verdant_leaf_joker_sold = false;
    g_game_state.boss_forced_selected_card_index = -1;
    g_game_state.boss_forced_selected_card = NULL;
    for (int i = 0; i < g_game_state.jokers.joker_count; i++)
    {
        g_game_state.jokers.jokers[i].disabled = false;
        g_game_state.jokers.jokers[i].face_down = false;
    }

    g_game_state.score_number.show_score_number = false;
    g_game_state.cash_out_panel_y = SCREEN_HEIGHT;

    g_game_state.moving_card = false;

    game_reset_round_hands_and_discards();

    game_set_hand_y(DRAW_HAND_Y);

    automated_event_push(AUTOMATED_EVENT_DRAW, 1, game_util_get_hand_size());
}

void game_init_full_deck()
{
    int card_count = 0;
    for(int suit = 0; suit < 4; suit++)
    {
        for(int rank = 0; rank < 13; rank++)
        {
            g_game_state.all_cards.cards[card_count].rank = rank;
            g_game_state.all_cards.cards[card_count].suit = suit;
            g_game_state.all_cards.cards[card_count].extra_chips = 0;
            g_game_state.all_cards.cards[card_count].enhancement = CARD_ENHANCEMENT_NONE; // rand() % CARD_ENHANCEMENT_COUNT;
            g_game_state.all_cards.cards[card_count].edition =  CARD_EDITION_BASE;
            g_game_state.all_cards.cards[card_count].seal = CARD_SEAL_NONE;
            g_game_state.all_cards.cards[card_count].played_this_ante = false;
            g_game_state.all_cards.cards[card_count].face_down = false;
            game_init_draw_object(&(g_game_state.all_cards.cards[card_count].draw));
            g_game_state.full_deck.cards[card_count] = &(g_game_state.all_cards.cards[card_count]);
            card_count++;
        }
    }

    g_game_state.all_cards.card_count = card_count;
    g_game_state.full_deck.card_count = card_count;
}

void game_start_shop(bool init);

bool game_init_load_file_values()
{
    char buffer[128];

    game_draw_loading_text("Loading \"settings.ini\"", COLOR_WHITE, COLOR_BLACK);
    if (!ini_open("settings.ini"))
    {
        game_draw_loading_text("Could not open \"settings.ini\"", COLOR_TEXT_YELLOW, COLOR_BLACK);
        return true;
    }

    enum IniTokenType token_type;
    do
    {
        token_type = ini_read_token(buffer, 128);
        if (token_type == INI_TOKEN_KEY)
        {
            if (!strcmp(buffer, "archive_file_name"))
            {
                token_type = ini_read_token(buffer, 128);
                if (token_type != INI_TOKEN_VALUE) return false;
                strcpy(g_settings.archive_file_name, buffer);
            }
            else if (!strcmp(buffer, "hand_size"))
            {
                token_type = ini_read_token(buffer, 128);
                if (token_type != INI_TOKEN_VALUE) return false;
                int value = atoi(buffer);
                g_settings.hand_size = CLAMP(value, 1, 100);
            }
            else if (!strcmp(buffer, "\xCA\xD6\xC5\xC6"))
            {
                token_type = ini_read_token(buffer, 128);
                if (token_type != INI_TOKEN_VALUE) return false;
                int value = atoi(buffer);
                g_settings.hands = CLAMP(value, 1, 100);
            }
            else if (!strcmp(buffer, "\xC6\xFA\xC5\xC6"))
            {
                token_type = ini_read_token(buffer, 128);
                if (token_type != INI_TOKEN_VALUE) return false;
                int value = atoi(buffer);
                g_settings.discards = CLAMP(value, 1, 100);
            }
            else if (!strcmp(buffer, "\xB2\xC6\xB8\xBB"))
            {
                token_type = ini_read_token(buffer, 128);
                if (token_type != INI_TOKEN_VALUE) return false;
                int value = atoi(buffer);
                g_settings.wealth = CLAMP(value, 0, 10000);
            }
            else if (!strcmp(buffer, "joker_slots"))
            {
                token_type = ini_read_token(buffer, 128);
                if (token_type != INI_TOKEN_VALUE) return false;
                int value = atoi(buffer);
                g_settings.joker_slots = CLAMP(value, 0, 100);
            }
            else if (!strcmp(buffer, "consumable_slots"))
            {
                token_type = ini_read_token(buffer, 128);
                if (token_type != INI_TOKEN_VALUE) return false;
                int value = atoi(buffer);
                g_settings.consumable_slots = CLAMP(value, 0, MAX_CONSUMABLES - 1);
            }
            else if (!strcmp(buffer, "shop_item_slots"))
            {
                token_type = ini_read_token(buffer, 128);
                if (token_type != INI_TOKEN_VALUE) return false;
                int value = atoi(buffer);
                g_settings.shop_item_slots = CLAMP(value, 0, MAX_ITEM_TYPES - 1);
            }
            else if (!strcmp(buffer, "shop_booster_slots"))
            {
                token_type = ini_read_token(buffer, 128);
                if (token_type != INI_TOKEN_VALUE) return false;
                int value = atoi(buffer);
                g_settings.shop_booster_slots = CLAMP(value, 0, MAX_ITEM_TYPES - 1);
            }
            else if (!strcmp(buffer, "\xD2\xF4\xC6\xB5"))
            {
                token_type = ini_read_token(buffer, 128);
                if (token_type != INI_TOKEN_VALUE) return false;
                g_settings.audio = !strcmp(buffer, "true") || !strcmp(buffer, "1");
            }
            else if (!strcmp(buffer, "move_cards"))
            {
                token_type = ini_read_token(buffer, 128);
                if (token_type != INI_TOKEN_VALUE) return false;
                g_settings.move_cards = !(!strcmp(buffer, "false") || !strcmp(buffer, "0"));
            }
            else if (!strcmp(buffer, "debug_tools"))
            {
                token_type = ini_read_token(buffer, 128);
                if (token_type != INI_TOKEN_VALUE) return false;
                g_settings.debug_tools = !strcmp(buffer, "true") || !strcmp(buffer, "1");
            }
            else if (!strcmp(buffer, "overclock"))
            {
                token_type = ini_read_token(buffer, 128);
                if (token_type != INI_TOKEN_VALUE) return false;
                g_settings.overclock = (!strcmp(buffer, "true") || !strcmp(buffer, "1"));
            }
            else if (!strcmp(buffer, "ante_score_scaling"))
            {
                token_type = ini_read_token(buffer, 128);
                if (token_type != INI_TOKEN_VALUE) return false;
                int value = atoi(buffer);
                g_settings.ante_score_scaling = CLAMP(value, 1, 3);
            }
            else if (!strcmp(buffer, "\xCB\xD9\xB6\xC8"))
            {
                token_type = ini_read_token(buffer, 128);
                if (token_type != INI_TOKEN_VALUE) return false;
                int value = atoi(buffer);
                g_settings.speed = CLAMP(value, 1, 5);
            }
            else if (!strcmp(buffer, "music_volume"))
            {
                token_type = ini_read_token(buffer, 128);
                if (token_type != INI_TOKEN_VALUE) return false;
                int value = atoi(buffer);
                g_settings.music_volume = CLAMP(value, 0, 10);
            }
            else if (!strcmp(buffer, "sfx_volume"))
            {
                token_type = ini_read_token(buffer, 128);
                if (token_type != INI_TOKEN_VALUE) return false;
                int value = atoi(buffer);
                g_settings.sfx_volume = CLAMP(value, 0, 10);
            }
        }
        else if (token_type == INI_TOKEN_ERROR)
        {
            game_draw_loading_text("Error reading \"settings.ini\"", COLOR_TEXT_RED, COLOR_BLACK);
            return false;
        }
    } while (token_type != INI_TOKEN_EOF);

    ini_close();

    return true;
}

static void game_add_starting_tarot(int tarot_type)
{
    if (g_game_state.consumables.item_count >= g_game_state.consumable_slots) return;
    int index = g_game_state.consumables.item_count++;
    g_game_state.consumables.items[index].type = ITEM_TYPE_TAROT;
    game_init_tarot(&g_game_state.consumables.items[index].tarot, tarot_type, CARD_EDITION_BASE);
    profile_discover_tarot(tarot_type);
}

static void game_add_starting_spectral(int spectral_type)
{
    if (g_game_state.consumables.item_count >= g_game_state.consumable_slots) return;
    int index = g_game_state.consumables.item_count++;
    g_game_state.consumables.items[index].type = ITEM_TYPE_SPECTRAL;
    game_init_spectral(&g_game_state.consumables.items[index].spectral, spectral_type, CARD_EDITION_BASE);
    profile_discover_spectral(spectral_type);
}

static void game_set_starting_consumable_positions()
{
    for (int i = 0; i < g_game_state.consumables.item_count; i++)
    {
        struct DrawObject *draw = NULL;
        if (g_game_state.consumables.items[i].type == ITEM_TYPE_PLANET)
            draw = &(g_game_state.consumables.items[i].planet.draw);
        else if (g_game_state.consumables.items[i].type == ITEM_TYPE_TAROT)
            draw = &(g_game_state.consumables.items[i].tarot.draw);
        else
            draw = &(g_game_state.consumables.items[i].spectral.draw);

        draw->x = draw->initial_x = draw->final_x = game_util_get_item_position(i, g_game_state.consumables.item_count, DRAW_CONSUMABLES_X, DRAW_CONSUMABLES_WIDTH, CARD_WIDTH);
        draw->y = draw->initial_y = draw->final_y = DRAW_JOKERS_Y;
        draw->angle = 0.0f;
        draw->scale = 1.0f;
    }
}

static void game_remove_face_cards_from_full_deck()
{
    int write = 0;
    for (int i = 0; i < g_game_state.full_deck.card_count; i++)
    {
        struct Card *card = g_game_state.full_deck.cards[i];
        if (card->rank == CARD_RANK_JACK || card->rank == CARD_RANK_QUEEN || card->rank == CARD_RANK_KING)
        {
            continue;
        }
        g_game_state.full_deck.cards[write++] = card;
    }
    g_game_state.full_deck.card_count = write;
}

static void game_make_checkered_deck()
{
    int index = 0;
    for (int copy = 0; copy < 2; copy++)
    {
        for (int rank = 0; rank < CARD_RANK_COUNT; rank++)
        {
            g_game_state.all_cards.cards[index].rank = rank;
            g_game_state.all_cards.cards[index].suit = CARD_SUIT_HEARTS;
            index++;
            g_game_state.all_cards.cards[index].rank = rank;
            g_game_state.all_cards.cards[index].suit = CARD_SUIT_SPADES;
            index++;
        }
    }
}

static void game_make_erratic_deck()
{
    for (int i = 0; i < g_game_state.full_deck.card_count; i++)
    {
        g_game_state.full_deck.cards[i]->rank = random_int(0, CARD_RANK_COUNT - 1);
        g_game_state.full_deck.cards[i]->suit = random_int(0, 3);
    }
}

static void game_apply_deck_effects()
{
    switch (g_game_state.deck_type)
    {
        case DECK_TYPE_RED:
            g_game_state.total_discards++;
            break;
        case DECK_TYPE_BLUE:
            g_game_state.total_hands++;
            break;
        case DECK_TYPE_YELLOW:
            g_game_state.wealth += 10;
            break;
        case DECK_TYPE_BLACK:
            g_game_state.joker_slots++;
            g_game_state.total_hands = MAX(1, g_game_state.total_hands - 1);
            break;
        case DECK_TYPE_MAGIC:
            g_game_state.consumable_slots++;
            game_add_starting_tarot(TAROT_TYPE_FOOL);
            game_add_starting_tarot(TAROT_TYPE_FOOL);
            break;
        case DECK_TYPE_NEBULA:
            g_game_state.consumable_slots = MAX(0, g_game_state.consumable_slots - 1);
            break;
        case DECK_TYPE_GHOST:
            game_add_starting_spectral(SPECTRAL_TYPE_HEX);
            break;
        case DECK_TYPE_ABANDONED:
            game_remove_face_cards_from_full_deck();
            break;
        case DECK_TYPE_CHECKERED:
            game_make_checkered_deck();
            break;
        case DECK_TYPE_PAINTED:
            g_game_state.base_hand_size += 2;
            g_game_state.joker_slots = MAX(0, g_game_state.joker_slots - 1);
            break;
        case DECK_TYPE_ERRATIC:
            game_make_erratic_deck();
            break;
        default:
            break;
    }
}

void game_init_logic()
{
    srand(time(0));

    g_booster_packs_weights_total = 0.0;
    for (int i = 0; i < BOOSTER_PACK_TYPE_COUNT; i++)
    {
        for (int j = 0; j < BOOSTER_PACK_SIZE_COUNT; j++)
        {
            g_booster_packs_weights_total += g_booster_packs_weights[i][j];
        }
    }

    // Jokers locked by default
    g_joker_types[JOKER_TYPE_CAVENDISH].enabled = false;
    g_joker_types[JOKER_TYPE_STEEL_JOKER].enabled = false;
    g_joker_types[JOKER_TYPE_GOLDEN_TICKET].enabled = false;
    g_joker_types[JOKER_TYPE_LUCKY_CAT].enabled = false;

    g_game_state.score = 0.0;
    g_game_state.deck_type = g_new_run_deck_type;
    g_game_state.ante = 1;
    g_game_state.blind = GAME_BLIND_SMALL;
    game_select_new_boss_blind();
    game_select_new_blind_tags();
    g_game_state.blind_focused_action = BLIND_ACTION_SELECT;
    g_game_state.blind_tag_description_open = false;
    g_game_state.skipped_blinds = 0;
    g_game_state.boss_played_hand_mask = 0;
    g_game_state.boss_verdant_leaf_joker_sold = false;
    g_game_state.boss_forced_selected_card_index = -1;
    g_game_state.boss_forced_selected_card = NULL;
    g_game_state.total_hands = g_settings.hands;
    g_game_state.total_discards = g_settings.discards;
    g_game_state.round = 0;
    g_game_state.wealth = g_settings.wealth;
    g_game_state.base_hand_size = g_settings.hand_size;
    g_game_state.joker_slots = g_settings.joker_slots;
    g_game_state.consumable_slots = g_settings.consumable_slots;

    g_game_state.last_used_consumable_item_type = -1;
    g_game_state.last_used_consumable_tarot_planet_type = -1;

    g_game_state.stage = GAME_STAGE_BLINDS;
    g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_BLIND;

    g_game_state.sort_criteria = SORT_CRITERIA_RANK;

    g_game_state.flush_five_enabled = false;
    g_game_state.flush_house_enabled = false;
    g_game_state.five_of_a_kind_enabled = false;

    g_game_state.ante_score_scaling = g_settings.ante_score_scaling - 1;

    g_game_state.hand.card_count = 0;

    g_game_state.poker_hand_base_chips[GAME_POKER_HAND_NONE] = 0;
    g_game_state.poker_hand_base_mult[GAME_POKER_HAND_NONE] = 0;
    g_game_state.poker_hand_level[GAME_POKER_HAND_NONE] = 1;
    g_game_state.poker_hand_base_chips[GAME_POKER_HAND_HIGH_CARD] = 5;
    g_game_state.poker_hand_base_mult[GAME_POKER_HAND_HIGH_CARD] = 1;
    g_game_state.poker_hand_level[GAME_POKER_HAND_HIGH_CARD] = 1;
    g_game_state.poker_hand_base_chips[GAME_POKER_HAND_PAIR] = 10;
    g_game_state.poker_hand_base_mult[GAME_POKER_HAND_PAIR] = 2;
    g_game_state.poker_hand_level[GAME_POKER_HAND_PAIR] = 1;
    g_game_state.poker_hand_base_chips[GAME_POKER_HAND_TWO_PAIR] = 20;
    g_game_state.poker_hand_base_mult[GAME_POKER_HAND_TWO_PAIR] = 2;
    g_game_state.poker_hand_level[GAME_POKER_HAND_TWO_PAIR] = 1;
    g_game_state.poker_hand_base_chips[GAME_POKER_HAND_THREE_OF_A_KIND] = 30;
    g_game_state.poker_hand_base_mult[GAME_POKER_HAND_THREE_OF_A_KIND] = 3;
    g_game_state.poker_hand_level[GAME_POKER_HAND_THREE_OF_A_KIND] = 1;
    g_game_state.poker_hand_base_chips[GAME_POKER_HAND_STRAIGHT] = 30;
    g_game_state.poker_hand_base_mult[GAME_POKER_HAND_STRAIGHT] = 4;
    g_game_state.poker_hand_level[GAME_POKER_HAND_STRAIGHT] = 1;
    g_game_state.poker_hand_base_chips[GAME_POKER_HAND_FLUSH] = 35;
    g_game_state.poker_hand_base_mult[GAME_POKER_HAND_FLUSH] = 4;
    g_game_state.poker_hand_level[GAME_POKER_HAND_FLUSH] = 1;
    g_game_state.poker_hand_base_chips[GAME_POKER_HAND_FULL_HOUSE] = 40;
    g_game_state.poker_hand_base_mult[GAME_POKER_HAND_FULL_HOUSE] = 4;
    g_game_state.poker_hand_level[GAME_POKER_HAND_FULL_HOUSE] = 1;
    g_game_state.poker_hand_base_chips[GAME_POKER_HAND_FOUR_OF_A_KIND] = 60;
    g_game_state.poker_hand_base_mult[GAME_POKER_HAND_FOUR_OF_A_KIND] = 7;
    g_game_state.poker_hand_level[GAME_POKER_HAND_FOUR_OF_A_KIND] = 1;
    g_game_state.poker_hand_base_chips[GAME_POKER_HAND_STRAIGHT_FLUSH] = 100;
    g_game_state.poker_hand_base_mult[GAME_POKER_HAND_STRAIGHT_FLUSH] = 8;
    g_game_state.poker_hand_level[GAME_POKER_HAND_STRAIGHT_FLUSH] = 1;
    g_game_state.poker_hand_base_chips[GAME_POKER_HAND_FIVE_OF_A_KIND] = 120;
    g_game_state.poker_hand_base_mult[GAME_POKER_HAND_FIVE_OF_A_KIND] = 12;
    g_game_state.poker_hand_level[GAME_POKER_HAND_FIVE_OF_A_KIND] = 1;
    g_game_state.poker_hand_base_chips[GAME_POKER_HAND_FLUSH_HOUSE] = 140;
    g_game_state.poker_hand_base_mult[GAME_POKER_HAND_FLUSH_HOUSE] = 14;
    g_game_state.poker_hand_level[GAME_POKER_HAND_FLUSH_HOUSE] = 1;
    g_game_state.poker_hand_base_chips[GAME_POKER_HAND_FLUSH_FIVE] = 160;
    g_game_state.poker_hand_base_mult[GAME_POKER_HAND_FLUSH_FIVE] = 16;
    g_game_state.poker_hand_level[GAME_POKER_HAND_FLUSH_FIVE] = 1;

    // For testing purposes
    g_game_state.jokers.jokers[0].type = JOKER_TYPE_FACELESS_JOKER;
    g_game_state.jokers.jokers[0].edition = CARD_EDITION_BASE;
    g_game_state.jokers.jokers[0].param1 = 0;
    g_game_state.jokers.jokers[1].type = JOKER_TYPE_GREEN_JOKER;
    g_game_state.jokers.jokers[1].edition = CARD_EDITION_BASE;
    g_game_state.jokers.jokers[2].type = JOKER_TYPE_SOCK_AND_BUSKIN;
    g_game_state.jokers.jokers[2].edition = CARD_EDITION_BASE;
    g_game_state.jokers.jokers[3].type = JOKER_TYPE_BLUEPRINT;
    g_game_state.jokers.jokers[3].edition = CARD_EDITION_BASE;
    g_game_state.jokers.jokers[4].type = JOKER_TYPE_SMILEY_FACE;
    g_game_state.jokers.jokers[4].edition = CARD_EDITION_BASE;
    g_game_state.jokers.joker_count = 0;
    g_game_state.jokers.negative_count = 0;

    for (int i = 0; i < g_game_state.jokers.joker_count; i++)
    {
        game_init_joker(&(g_game_state.jokers.jokers[i]));
    }

    g_game_state.consumables.item_count = 0;

    game_init_full_deck();
    game_apply_deck_effects();
    game_set_starting_consumable_positions();
    game_util_copy_deck(&g_game_state.full_deck, &g_game_state.current_deck);
    profile_discover_deck(g_game_state.deck_type);

    game_set_joker_position();

    // Shop stuff
    g_game_state.shop.total_items = g_settings.shop_item_slots;
    g_game_state.shop.total_boosters = g_settings.shop_booster_slots;
    g_game_state.shop.reroll_cost = 5;
    // game_start_shop(true);

    // TEMP
    // game_start_ingame();

    // Initialize stats
    g_game_state.stats.cards_played = 0;
    g_game_state.stats.cards_discarded = 0;
    g_game_state.stats.cards_purchased = 0;
    g_game_state.stats.max_score = 0.0;
    g_game_state.stats.times_rerolled = 0;
    g_game_state.stats.most_played_poker_hand = GAME_POKER_HAND_NONE;
    for(int i = 0; i < GAME_POKER_HAND_COUNT; i++)
    {
        g_game_state.stats.poker_hands_played[i] = 0;
    }

    g_game_state.deck_info.partial = false;
    g_game_state.deck_info.effective = false;
}

void game_restart_game()
{
    game_init_logic();
}

void game_show_title_menu()
{
    automated_event_clear();
    event_init();
    audio_set_score_flame_intensity(0.0f);
    g_game_state.previous_stage = g_game_state.stage;
    g_game_state.previous_sub_stage = g_game_state.sub_stage;
    g_game_state.stage = GAME_STAGE_TITLE;
    g_game_state.sub_stage = 0;
    g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_TITLE_MENU;
    g_game_state.highlighted_item = save_autosave_exists() ? 0 : 2;
}

void game_start_new_run(int deck_type)
{
    g_new_run_deck_type = CLAMP(deck_type, 0, DECK_TYPE_COUNT - 1);
    game_init_logic();
    event_init();
    save_write_autosave();
}

void game_increment_played_poker_hand(int poker_hand)
{
    g_game_state.stats.poker_hands_played[poker_hand]++;
    if (g_game_state.stats.poker_hands_played[poker_hand] > g_game_state.stats.poker_hands_played[g_game_state.stats.most_played_poker_hand])
    {
        g_game_state.stats.most_played_poker_hand = poker_hand;
    }
}

void game_reset_cards_played_this_ante()
{
    for (int i = 0; i < g_game_state.all_cards.card_count; i++)
    {
        g_game_state.all_cards.cards[i].played_this_ante = false;
    }
}

void game_go_to_next_blind()
{
    g_game_state.stage = GAME_STAGE_BLINDS;
    g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_BLIND;
    g_game_state.blind_focused_action = BLIND_ACTION_SELECT;
    g_game_state.blind_tag_description_open = false;
    g_game_state.blind++;
    if (g_game_state.blind > GAME_BLIND_BOSS)
    {
        g_game_state.blind = GAME_BLIND_SMALL;
        g_game_state.ante++;
        game_reset_cards_played_this_ante();
        game_select_new_boss_blind();
        game_select_new_blind_tags();
    }
}

void game_repair_loaded_state(bool reset_blind_tags)
{
    g_game_state.blind = CLAMP(g_game_state.blind, GAME_BLIND_SMALL, GAME_BLIND_BOSS);
    g_game_state.deck_type = CLAMP(g_game_state.deck_type, 0, DECK_TYPE_COUNT - 1);
    g_game_state.stage = CLAMP(g_game_state.stage, GAME_STAGE_BLINDS, GAME_STAGE_TITLE);
    g_game_state.blind_focused_action = BLIND_ACTION_SELECT;
    g_game_state.blind_tag_description_open = false;

    if (g_game_state.skipped_blinds < 0 || g_game_state.skipped_blinds > 1000)
    {
        g_game_state.skipped_blinds = 0;
    }

    bool invalid_tags = reset_blind_tags;
    for (int i = 0; i < 2; i++)
    {
        if (g_game_state.blind_tags[i] < 0 || g_game_state.blind_tags[i] >= BLIND_TAG_COUNT)
        {
            invalid_tags = true;
        }
    }

    if (invalid_tags)
    {
        game_select_new_blind_tags();
    }
    else
    {
        g_game_state.blind_tags[GAME_BLIND_BOSS] = -1;
    }
}

void game_skip_current_blind()
{
    if (g_game_state.blind == GAME_BLIND_BOSS) return;

    game_apply_skip_tag(g_game_state.blind_tags[g_game_state.blind]);
    game_go_to_next_blind();
}

#define CHANCE_JOKER_SHOP_SINGLE 71
#define CHANCE_TAROT_SHOP_SINGLE 14

void game_shop_set_singles()
{
    int excluded_joker_types[200];
    int excluded_joker_types_count = 0;
    for(int j = 0; j < g_game_state.jokers.joker_count; j++)
    {
        excluded_joker_types[excluded_joker_types_count++] = g_game_state.jokers.jokers[j].type;
    }

    int excluded_tarots[200];
    int excluded_tarots_count = 0;
    int excluded_planets[200];
    int excluded_planets_count = 0;
    for(int j = 0; j < g_game_state.consumables.item_count; j++)
    {
        if (g_game_state.consumables.items[j].type == ITEM_TYPE_TAROT)
        {
            excluded_tarots[excluded_tarots_count++] = g_game_state.consumables.items[j].tarot.type;
        }
        else if (g_game_state.consumables.items[j].type == ITEM_TYPE_PLANET)
        {
            excluded_planets[excluded_planets_count++] = g_game_state.consumables.items[j].planet.type;
        }
    }

    g_game_state.shop.item_count = g_game_state.shop.total_items;
    for (int i = 0; i < g_game_state.shop.total_items; i++)
    {
        g_game_state.shop.items[i].available = true;
        int r = game_util_rand(1, 100);
        if (r <= CHANCE_JOKER_SHOP_SINGLE)
        {
            g_game_state.shop.items[i].type = ITEM_TYPE_JOKER;
            g_game_state.shop.items[i].info.joker.type = game_util_get_new_joker_type(excluded_joker_types, excluded_joker_types_count, false);
            game_init_joker(&g_game_state.shop.items[i].info.joker);
            g_game_state.shop.items[i].info.joker.edition = game_util_get_shop_joker_edition();
            excluded_joker_types[excluded_joker_types_count++] = g_game_state.shop.items[i].info.joker.type;
            profile_discover_joker(g_game_state.shop.items[i].info.joker.type);
        }
        else if (r <= CHANCE_JOKER_SHOP_SINGLE + CHANCE_TAROT_SHOP_SINGLE)
        {
            g_game_state.shop.items[i].type = ITEM_TYPE_TAROT;
            g_game_state.shop.items[i].info.tarot.type = game_util_get_new_tarot_type(excluded_tarots, excluded_tarots_count);
            excluded_tarots[excluded_tarots_count++] = g_game_state.shop.items[i].info.tarot.type;
            profile_discover_tarot(g_game_state.shop.items[i].info.tarot.type);
        }
        else if (g_game_state.deck_type == DECK_TYPE_GHOST && r > 90)
        {
            int excluded_spectrals[200];
            int excluded_spectrals_count = 0;
            g_game_state.shop.items[i].type = ITEM_TYPE_SPECTRAL;
            g_game_state.shop.items[i].info.spectral.type = game_util_get_new_spectral_type(excluded_spectrals, excluded_spectrals_count, true);
            g_game_state.shop.items[i].info.spectral.edition = CARD_EDITION_BASE;
            profile_discover_spectral(g_game_state.shop.items[i].info.spectral.type);
        }
        else
        {
            g_game_state.shop.items[i].type = ITEM_TYPE_PLANET;
            g_game_state.shop.items[i].info.planet.type = game_util_get_new_planet_type(excluded_planets, excluded_planets_count);
            excluded_planets[excluded_planets_count++] = g_game_state.shop.items[i].info.planet.type;
            profile_discover_planet(g_game_state.shop.items[i].info.planet.type);
        }
    }
    game_set_shop_item_position();
}

void game_shop_set_boosters()
{
    g_game_state.shop.booster_count = g_game_state.shop.total_boosters;
    for (int i = 0; i < g_game_state.shop.total_boosters; i++)
    {
        g_game_state.shop.boosters[i].available = true;
        if (i == 0 && g_game_state.round == 1 && g_game_state.ante == 1)
        {
            g_game_state.shop.boosters[i].booster.type = BOOSTER_PACK_TYPE_BUFFOON;
            g_game_state.shop.boosters[i].booster.size = BOOSTER_PACK_SIZE_NORMAL;
        }
        else
        {
            game_util_get_new_booster_pack(&(g_game_state.shop.boosters[i].booster.type), &(g_game_state.shop.boosters[i].booster.size));
        }
        profile_discover_booster(g_game_state.shop.boosters[i].booster.type);
        g_game_state.shop.boosters[i].booster.image = random_int(0, BOOSTER_PACK_MAX_IMAGES - 1);
    }

    game_set_shop_booster_position();
}

void game_start_shop(bool init)
{
    g_game_state.score = 0.0;
    g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_SHOP_NEXT_ROUND;

    if (init)
    {
        // Undo per-round boss blind effects (Amber Acorn, Crimson Heart, Cerulean Bell)
        for (int i = 0; i < g_game_state.jokers.joker_count; i++)
        {
            g_game_state.jokers.jokers[i].face_down = false;
            g_game_state.jokers.jokers[i].disabled = false;
        }
        g_game_state.boss_forced_selected_card_index = -1;
        g_game_state.boss_forced_selected_card = NULL;

        g_game_state.shop.rerolls = 0;

        game_shop_set_singles();
        game_shop_set_boosters();
    }
}

void game_shop_reroll()
{
    if (!game_util_can_buy(game_util_get_reroll_cost())) return;

    g_game_state.wealth -= game_util_get_reroll_cost();

    g_game_state.shop.rerolls++;

    game_shop_set_singles();

    g_game_state.stats.times_rerolled++;
}

void game_remove_card_from_played_hand(int index)
{
    if (g_game_state.played_hand.cards[index]->selected)
    {
        g_game_state.scoring_card_count--;
    }

    for (int i = index + 1; i < g_game_state.played_hand.card_count; i++)
    {
        g_game_state.played_hand.cards[i - 1] = g_game_state.played_hand.cards[i];
    }
    g_game_state.played_hand.card_count--;
}

void game_remove_card_from_full_deck(struct Card *card)
{
    bool found = false;
    for (int i = 0; i < g_game_state.full_deck.card_count; i++)
    {
        if (card == g_game_state.full_deck.cards[i])
        {
            found = true;
        }

        if (found && i < g_game_state.full_deck.card_count - 1)
        {
            g_game_state.full_deck.cards[i] = g_game_state.full_deck.cards[i+1];
        }
    }

    if (found)
    {
        g_game_state.full_deck.card_count--;
    }
}

void game_init_draw_object(struct DrawObject *draw)
{
    draw->alpha = 1.0f;
    draw->angle = 0.0f;
    draw->scale = 1.0f;
    draw->white_factor = 0.0f;
    draw->r = random_float(0.0f, 1000.0f);
}

struct Card *game_set_new_card()
{
    // TODO: Check if over the limit
    g_game_state.all_cards.card_count++;
    g_game_state.all_cards.cards[g_game_state.all_cards.card_count - 1].played_this_ante = false;
    g_game_state.all_cards.cards[g_game_state.all_cards.card_count - 1].face_down = false;
    return &g_game_state.all_cards.cards[g_game_state.all_cards.card_count - 1];
}

void game_add_card_to_full_deck(struct Card *card)
{
    g_game_state.full_deck.cards[g_game_state.full_deck.card_count] = card;
    g_game_state.full_deck.card_count++;
}

void game_add_card_to_hand(struct Card *card)
{
    g_game_state.hand.cards[g_game_state.hand.card_count] = card;
    g_game_state.hand.card_count++;
}

void game_add_card_shuffled_to_current_deck(struct Card *card)
{
    g_game_state.current_deck.card_count++;
    int card_position = rand() % g_game_state.current_deck.card_count;

    if (card_position < g_game_state.current_deck.card_count - 1)
    {
        for (int i = g_game_state.current_deck.card_count - 1; i > g_game_state.current_deck.card_count - 1; i--)
        {
            g_game_state.current_deck.cards[i] = g_game_state.current_deck.cards[i - 1];
        }
    }
    g_game_state.current_deck.cards[card_position] = card;
}

void game_init_tarot(struct Tarot *tarot, int type, int edition)
{
    tarot->type = type;
    tarot->edition = edition;
    game_init_draw_object(&(tarot->draw));
}

void game_init_planet(struct Planet *planet, int type, int edition)
{
    planet->type = type;
    planet->edition = edition;
    game_init_draw_object(&(planet->draw));
}

void game_init_spectral(struct Spectral *spectral, int type, int edition)
{
    spectral->type = type;
    spectral->edition = edition;
    game_init_draw_object(&(spectral->draw));
}

void game_add_joker(struct Joker *joker)
{
    g_game_state.jokers.jokers[g_game_state.jokers.joker_count] = *joker;
    game_init_joker(&(g_game_state.jokers.jokers[g_game_state.jokers.joker_count]));
    g_game_state.jokers.joker_count++;
    if (joker->edition == CARD_EDITION_NEGATIVE) g_game_state.jokers.negative_count++;
}

void game_set_object_off_screen(struct DrawObject *draw)
{
    draw->initial_x = draw->x = (SCREEN_WIDTH - CARD_WIDTH) / 2.0f;
    draw->initial_y = draw->y = -CARD_HEIGHT;
}

void game_go_back_to_previous_stage()
{
    g_game_state.stage = g_game_state.previous_stage;
    g_game_state.sub_stage = g_game_state.previous_sub_stage;
    g_game_state.input_focused_zone = g_game_state.previous_input_focused_zone;
}

void game_go_to_stage(int stage, int sub_stage)
{
    g_game_state.previous_stage = g_game_state.stage;
    g_game_state.previous_sub_stage = g_game_state.sub_stage;
    g_game_state.previous_input_focused_zone = g_game_state.input_focused_zone;
    g_game_state.stage = stage;
    g_game_state.sub_stage = sub_stage;

    if (sub_stage == GAME_SUBSTAGE_DECK_INFO && g_game_state.previous_sub_stage != sub_stage)
    {
        game_draw_offscreen_deck_info();
        g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_DECK_INFO_CLOSE;
        g_game_state.deck_info.current_card_x = -1;
        g_game_state.deck_info.current_card_y = -1;
    }

    if (sub_stage == GAME_SUBSTAGE_RUN_INFO)
    {
        g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_RUN_INFO_CLOSE;
    }

    if (stage == GAME_STAGE_PAUSE_MENU)
    {
        g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_PAUSE_MENU;
        g_game_state.highlighted_item = 0;
    }

    switch(stage)
    {
        case GAME_STAGE_INGAME:
        {
            switch(sub_stage)
            {
                case GAME_SUBSTAGE_INGAME_PICK_HAND:
                {
                    game_start_ingame();
                    break;
                }
                case GAME_SUBSTAGE_INGAME_WON:
                {
                    g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_CASH_OUT_PANEL;
                    break;
                }
                case GAME_SUBSTAGE_INGAME_WON_END:
                {
                    g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_YOU_WIN_PANEL;
                    break;
                }
                case GAME_SUBSTAGE_INGAME_LOST_END:
                {
                    // The run is over, drop the autosave from the start of this blind
                    save_delete_autosave();
                    g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_GAME_OVER_PANEL;
                    break;
                }
            }
            break;
        }
        case GAME_STAGE_BLINDS:
        {
            if (g_game_state.previous_stage != GAME_STAGE_BLINDS)
            {
                game_go_to_next_blind();
            }
            break;
        }
        case GAME_STAGE_SHOP:
        {
            switch (sub_stage)
            {
                case GAME_SUBSTAGE_SHOP_MAIN:
                {
                    game_start_shop(g_game_state.previous_stage != GAME_STAGE_SHOP);
                    break;
                }
                case GAME_SUBSTAGE_SHOP_BOOSTER_HAND:
                case GAME_SUBSTAGE_SHOP_BOOSTER_NO_HAND:
                {
                    game_init_booster_items();
                    break;
                }
            }
            break;
        }
    }

    if ((stage == GAME_STAGE_BLINDS && sub_stage == GAME_SUBSTAGE_BLINDS_DEFAULT) ||
        (stage == GAME_STAGE_SHOP && sub_stage == GAME_SUBSTAGE_SHOP_MAIN))
    {
        save_write_autosave();
    }
}

uint32_t g_game_counter = 0;

void game_update()
{
    bool no_input = automated_event_run();
    event_run();

    game_input_update(no_input);

    if (!no_input) g_freeze_cards = false;

    g_game_counter++;
}
