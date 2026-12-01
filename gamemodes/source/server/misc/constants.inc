/*
    !        neufox's Base Script: Constants
    *        Created by itsneufox

    ?        Description:
             Server-wide settings in one place. Change a value here and every
             module that uses it picks up the change on the next compile.
*/
// ==============================================================================================================================================================
// Server
// ==============================================================================================================================================================
#define SERVER_NAME                 "neufox's OMP Test Bench"
#define SERVER_MODE_TEXT            "Freeroam"

// ==============================================================================================================================================================
// Colours
//
// Chat colours are RRGGBBAA (the last two digits are transparency, FF = solid).
// The "EMBED_" versions go *inside* text, e.g. "Hello {FFC300}world".
// ==============================================================================================================================================================
#define COLOUR_WHITE                (0xFFFFFFFF)
#define COLOUR_GREY                 (0xAFAFAFFF)
#define COLOUR_RED                  (0xFF4D4DFF)
#define COLOUR_GREEN                (0x5CD65CFF)
#define COLOUR_YELLOW               (0xFFC300FF)
#define COLOUR_BLUE                 (0x4DA6FFFF)

#define EMBED_WHITE                 "{FFFFFF}"
#define EMBED_GREY                  "{AFAFAF}"
#define EMBED_RED                   "{FF4D4D}"
#define EMBED_GREEN                 "{5CD65C}"
#define EMBED_YELLOW                "{FFC300}"
#define EMBED_BLUE                  "{4DA6FF}"

// ==============================================================================================================================================================
// Accounts
// ==============================================================================================================================================================
#define PASSWORD_MIN_LENGTH         (6)
#define PASSWORD_MAX_LENGTH         (64)
#define MAX_LOGIN_ATTEMPTS          (3)
#define STARTING_MONEY              (5000)
#define STARTING_SKIN               (60)

// ==============================================================================================================================================================
// Admin levels
//
// The first account ever registered is made ADMIN_LEVEL_ADMIN automatically.
// Older accounts saved with 2 or 3 still count as admins (checks are ">= level").
// ==============================================================================================================================================================
#define ADMIN_LEVEL_NONE            (0)
#define ADMIN_LEVEL_ADMIN           (1)
