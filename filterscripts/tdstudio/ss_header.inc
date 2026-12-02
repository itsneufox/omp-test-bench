// Textdraw Studio port. Upstream file: devbluen/textdraw-studio gamemodes/src/general/session/components/header.inc

            // Macro
#define Group:%0(%1) \
    forward gp_%0(%1); \
    public gp_%0(%1)

            // Definers
/*
    Port: upstream has one session (the open project) for the whole server,
    shown to everyone with global textdraws. Here several projects can be
    open at once, each in its own session; the players who opened the same
    project share it and edit it together.

    Element and group indexes are global across sessions:
        index = session * TDS_MAX_ELEMENTS + local index (indexDraw in the DB)
    so most functions only need the index. Nothing is a global textdraw:
    every member gets their own player textdraws (render.inc).
*/
#define     TDS_MAX_SESSIONS                    (6)
#define     TDS_MAX_ELEMENTS                    (200)       // elements per session
#define     TDS_MAX_PIECES                      (1600)      // player textdraws per member for the design (shapes use up to 120)
#define     TDS_TEXT_SIZE                       (256 + 1)
#define     MAX_TEXTDRAWS_STUDIO                (TDS_MAX_SESSIONS * TDS_MAX_ELEMENTS)
#define     MAX_STUDIO_GROUPS                   (32)        // groups per session
#define     TDS_TOTAL_GROUPS                    (TDS_MAX_SESSIONS * MAX_STUDIO_GROUPS)
#define     ITER_NONE                           (-1)

#define     Session_OfDraw(%0)                  ((%0) / TDS_MAX_ELEMENTS)
#define     Session_LocalDraw(%0)               ((%0) % TDS_MAX_ELEMENTS)
#define     Session_DrawBase(%0)                ((%0) * TDS_MAX_ELEMENTS)
#define     Session_OfGroup(%0)                 ((%0) / MAX_STUDIO_GROUPS)
#define     Session_LocalGroup(%0)              ((%0) % MAX_STUDIO_GROUPS)
#define     Session_GroupBase(%0)               ((%0) * MAX_STUDIO_GROUPS)

// Every element of a session, in layer order:  SessionDraws_Loop(i, session) { ... }
#define     SessionDraws_Loop(%0,%1) \
    for (new %0 = SessionTextDraw_First(%1); %0 != ITER_NONE; %0 = SessionTextDraw_GetNext(%0))

// Every group of a session:  SessionGroups_Loop(g, session) { ... }
#define     SessionGroups_Loop(%0,%1) \
    for (new %0 = SessionGroup_First(%1); %0 != ITER_NONE; %0 = SessionGroup_Next(%0))

// Every element of a group:  SessionGroupDraws_Loop(i, indexGroup) { ... }
#define     SessionGroupDraws_Loop(%0,%1) \
    for (new %0 = SessionGroup_FirstDraw(%1); %0 != ITER_NONE; %0 = SessionGroup_NextDraw(%1, %0))

enum E_SESSION {
    E_SESSION_ID,
    E_SESSION_NAME[30 + 1],
    E_SESSION_PLAYER_VARIABLE[30 + 1],
    E_SESSION_GLOBAL_VARIABLE[30 + 1],
    E_SESSION_PIECES                    // player textdraws one member needs for the whole design
};

enum E_SESSIONDRAW {
    bool:E_SESSIONDRAW_VALID,
    bool:E_SESSIONDRAW_SHOW,
    E_SESSIONDRAW_UNIQUE_ID,
    E_SESSIONDRAW_PIECES,
    E_SESSIONDRAW_VARIABLE[30 + 1],
    Float:E_SESSIONDRAW_POSITION[2],    // X,Y
    Float:E_SESSIONDRAW_SIZE[2],        // X,Y
    Float:E_SESSIONDRAW_LETTER_SIZE[2], // X,Y
    E_SESSIONDRAW_TEXT[TDS_TEXT_SIZE],
    E_TYPEFONT:E_SESSIONDRAW_FONT,
    E_TYPEALIGNMENT:E_SESSIONDRAW_ALIGN,
    bool:E_SESSIONDRAW_PROPORTION,
    bool:E_SESSIONDRAW_BOX,
    E_SESSIONDRAW_OUTLINE,
    E_SESSIONDRAW_SHADOW,
    E_SESSIONDRAW_COLOR,
    E_SESSIONDRAW_COLOR_BACKGROUND,
    E_SESSIONDRAW_COLOR_BOX,
    bool:E_SESSIONDRAW_SELECTABLE,
    bool:E_SESSIONDRAW_INVERT,
    E_TYPEMODE:E_SESSIONDRAW_MODE,
    E_SESSIONDRAW_MODEL,
    Float:E_SESSIONDRAW_MODEL_ROTATION[4],  // X,Y,Z,ZOOM
    E_SESSIONDRAW_MODEL_COLORS[2]
};

enum E_SESSIONGROUP {
    bool:E_SESSIONGROUP_VALID,
    E_SESSIONGROUP_UNIQUE_ID,
    E_SESSIONGROUP_NAME[30 + 1]
};

new
    e_Session[TDS_MAX_SESSIONS][E_SESSION],
    e_SessionDraw[MAX_TEXTDRAWS_STUDIO][E_SESSIONDRAW],
    e_SessionGroup[TDS_TOTAL_GROUPS][E_SESSIONGROUP],
    bool:SessionGroupsDraws[TDS_TOTAL_GROUPS][TDS_MAX_ELEMENTS],       // group -> local draw index
    bool:SessionPlayersGroups[TDS_MAX_EDITORS][TDS_MAX_ELEMENTS]       // editor slot -> local draw index (multiple selection)
;
