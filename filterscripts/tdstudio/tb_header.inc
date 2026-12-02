// Textdraw Studio port. Upstream file: devbluen/textdraw-studio gamemodes/src/general/taskbar/components/header.inc

            // Definers
#define     MAX_TASKBAR_MAX_BUTTONS     _:E_TYPETASKBUTTON_MAX

enum E_TASKBAR {
    E_TASKBAR_CREATED,
    bool:E_TASKBAR_CURSOR
};

enum E_TASKBARBUTTON {
    bool:E_TASKBARBUTTON_STATUS,
    bool:E_TASKBARBUTTON_VISIBILITY,
    PlayerText:E_TASKBARBUTTON_DRAWID,
    Float:E_TASKBARBUTTON_POSITION[2]
};

new
    e_TaskBar[MAX_PLAYERS][E_TASKBAR],
    e_TaskBarButton[MAX_PLAYERS][MAX_TASKBAR_MAX_BUTTONS][E_TASKBARBUTTON]
;
/*
    Port: the taskbar icons live in upstream's textdrawStudio.txd, which
    players had to copy into GTA by hand. Here the icons (models/tdstudio.txd,
    the upstream file without its three unused large images) are served
    through open.mp's artwork (CustomModels) as the texture library of a
    dummy model, and a textdraw reaches them as "mdl-<model>:<texture>".
    That needs a 0.3.DL client and artwork enabled; otherwise every button
    is drawn as a short text label instead.
*/
#define TDS_ICON_MODEL_BASE     (19379)     // any object model; only the textures are used
#define TDS_ICON_MODEL          (-29001)
#define TDS_ICON_MODEL_NAME     "29001"

static bool:TaskBarIconsLoaded;

stock bool:TaskBar_LoadIcons() {
    TaskBarIconsLoaded = AddSimpleModel(-1, TDS_ICON_MODEL_BASE, TDS_ICON_MODEL, "tdstudio.dff", "tdstudio.txd");
    return TaskBarIconsLoaded;
}

stock bool:TaskBar_UsesIcons(playerid) {
    if(!TaskBarIconsLoaded)
        return false;

    new version[24];
    GetPlayerVersion(playerid, version, sizeof version);
    return strfind(version, "DL", true) != -1;
}

static stock TaskBar_IconLabel(const sprite[], dest[], maxlength = sizeof dest) {
    static const labels[][2][20] = {
        {"project", "PRJ"}, {"config", "CFG"}, {"itens", "LIST"}, {"trash", "BIN"}, {"group", "GRP"},
        {"create", "NEW"}, {"copy", "CPY"}, {"delete", "DEL"}, {"position", "POS"}, {"size", "SIZE"},
        {"letterSize", "LTR"}, {"text", "TXT"}, {"font1", "F0"}, {"font2", "F1"}, {"font3", "F2"}, {"font4", "F3"},
        {"fontSprite", "SPR"}, {"fontModel", "MDL"}, {"alignLeft", "<<"}, {"alignCenter", "><"}, {"alignRight", ">>"},
        {"proportionChecked", "PRP"}, {"proportionUnchecked", "prp"}, {"outline", "OUT"}, {"shadow", "SHD"},
        {"color", "COL"}, {"colorBg", "BG"}, {"colorBox", "BXC"}, {"boxChecked", "BOX"}, {"boxUnchecked", "box"},
        {"selectable", "SEL"}, {"selectableUnabled", "sel"}, {"models", "MOD"}, {"global", "GLB"}, {"player", "PLR"},
        {"rollback", "UNDO"}
    };

    for(new i = 0; i < sizeof labels; i++) {
        if(!strcmp(labels[i][0], sprite)) {
            dest[0] = EOS;
            strcat(dest, labels[i][1], maxlength);
            return;
        }
    }
    dest[0] = EOS;
    strcat(dest, "?", maxlength);
}

// Textdraw string for a taskbar icon: the sprite, or its label without icons.
stock TaskBar_IconString(playerid, const sprite[], dest[], maxlength = sizeof dest) {
    if(TaskBar_UsesIcons(playerid))
        format(dest, maxlength, "mdl-"TDS_ICON_MODEL_NAME":%s", sprite);
    else
        TaskBar_IconLabel(sprite, dest, maxlength);
}
