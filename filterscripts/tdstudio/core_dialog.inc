/*
    Textdraw Studio port: dialogs.

    Replaces upstream's easyDialog include (same API: Dialog_Show,
    Dialog:Name(...), Dialog_ReShow, Dialog_Created, Dialog_Close) and its
    DialogMod helper (a list dialog whose rows carry a value), without YSI.

    Upstream built DialogMod lists inside y_inline callbacks; the port calls
    DialogMod_Reset(playerid), adds the rows, then DialogMod_Create(...).

    Every studio dialog uses one dialog ID (TDS_DIALOG_ID), so the gamemode's
    dialogs (tdialogs, IDs from 1234) never see them. State lives in the
    player's editor slot (see studio.inc).
*/

#define TDS_DIALOG_ID           (22700)
#define TDS_DIALOG_BODY_SIZE    (4096)
#define MAX_DIALOGMOD_ITENS     (128)

#define Dialog:%0(%1) \
    forward edialog%0(%1); \
    public edialog%0(%1)

#define Dialog_Show(%0,%1, \
    Dialog_Create(%0, #%1,

#define DialogMod:%0(%1) \
    forward dlmo_%0(%1); \
    public dlmo_%0(%1)

enum E_TDS_DIALOG {
    bool:E_TDS_DIALOG_CREATED,
    E_TDS_DIALOG_BODY[TDS_DIALOG_BODY_SIZE],
    E_TDS_DIALOG_TITLE[64],
    E_TDS_DIALOG_BUTTON1[32],
    E_TDS_DIALOG_BUTTON2[32],
    E_TDS_DIALOG_CALLBACK[32],
    E_TDS_DIALOG_ERROR[192],
    DIALOG_STYLE:E_TDS_DIALOG_STYLE,
    E_TDS_DIALOG_LISTS
};

enum E_TDS_DIALOGMOD {
    E_TDS_DIALOGMOD_BODY[TDS_DIALOG_BODY_SIZE],
    E_TDS_DIALOGMOD_COUNT,
    E_TDS_DIALOGMOD_PARAMS[MAX_DIALOGMOD_ITENS],
    E_TDS_DIALOGMOD_CALLBACK[32],
    DIALOG_STYLE:E_TDS_DIALOGMOD_STYLE
};

static
    e_TdsDialog[TDS_MAX_EDITORS][E_TDS_DIALOG],
    e_TdsDialogMod[TDS_MAX_EDITORS][E_TDS_DIALOGMOD]
;

stock Dialog_Reset(playerid)
{
    new slot = Studio_Slot(playerid);
    if (slot == -1)
        return;

    static const clear[E_TDS_DIALOG];
    e_TdsDialog[slot] = clear;
}

stock bool:Dialog_Created(playerid)
{
    new slot = Studio_Slot(playerid);
    return slot != -1 && e_TdsDialog[slot][E_TDS_DIALOG_CREATED];
}

static stock Dialog_CountRows(const body[])
{
    new len = strlen(body);
    if (len == 0)
        return 0;

    new rows = 1;
    for (new i = 0; i < len; i++)
        if (body[i] == '\n')
            rows++;
    return rows;
}

static stock Dialog_ShowStored(playerid, slot)
{
    new body[TDS_DIALOG_BODY_SIZE];
    strcopy(body, e_TdsDialog[slot][E_TDS_DIALOG_BODY]);
    strcat(body, e_TdsDialog[slot][E_TDS_DIALOG_ERROR]);

    e_TdsDialog[slot][E_TDS_DIALOG_CREATED] = true;
    return ShowPlayerDialog(playerid, TDS_DIALOG_ID, e_TdsDialog[slot][E_TDS_DIALOG_STYLE],
        e_TdsDialog[slot][E_TDS_DIALOG_TITLE], body,
        e_TdsDialog[slot][E_TDS_DIALOG_BUTTON1], e_TdsDialog[slot][E_TDS_DIALOG_BUTTON2]);
}

stock Dialog_Create(playerid, const callback[], DIALOG_STYLE:style, const title[], const body[], const button1[], const button2[], {Float, _}:...)
{
    new slot = Studio_Slot(playerid);
    if (slot == -1)
        return 0;

    new bodyBuff[TDS_DIALOG_BODY_SIZE];
    TdsVa_Format(bodyBuff, sizeof bodyBuff, body, 7);

    e_TdsDialog[slot][E_TDS_DIALOG_LISTS] = 0;
    switch (style)
    {
        case DIALOG_STYLE_LIST, DIALOG_STYLE_TABLIST, DIALOG_STYLE_TABLIST_HEADERS:
        {
            new len = strlen(bodyBuff);
            while (len > 0 && (bodyBuff[len - 1] == '\n' || bodyBuff[len - 1] == '\r'))
                bodyBuff[--len] = EOS;

            new items = Dialog_CountRows(bodyBuff);
            if (style == DIALOG_STYLE_TABLIST_HEADERS && items > 0)
                items--;
            e_TdsDialog[slot][E_TDS_DIALOG_LISTS] = items;
        }
    }

    strcopy(e_TdsDialog[slot][E_TDS_DIALOG_BODY], bodyBuff);
    strcopy(e_TdsDialog[slot][E_TDS_DIALOG_TITLE], title);
    strcopy(e_TdsDialog[slot][E_TDS_DIALOG_BUTTON1], button1);
    strcopy(e_TdsDialog[slot][E_TDS_DIALOG_BUTTON2], button2);
    strcopy(e_TdsDialog[slot][E_TDS_DIALOG_CALLBACK], callback);
    e_TdsDialog[slot][E_TDS_DIALOG_STYLE] = style;

    return Dialog_ShowStored(playerid, slot);
}

// Shows the last dialog again, with an error line under it.
stock Dialog_ReShow(playerid, const error[] = "", {Float, _}:...)
{
    new slot = Studio_Slot(playerid);
    if (slot == -1)
        return 0;

    new errorBuff[192];
    TdsVa_Format(errorBuff, sizeof errorBuff, error, 2);
    strins(errorBuff, "\n\n", 0);
    strcopy(e_TdsDialog[slot][E_TDS_DIALOG_ERROR], errorBuff);

    return Dialog_ShowStored(playerid, slot);
}

// Rows of the open list dialog (0 for other styles).
stock Dialog_GetRows(playerid)
{
    new slot = Studio_Slot(playerid);
    return slot == -1 ? 0 : e_TdsDialog[slot][E_TDS_DIALOG_LISTS];
}

stock Dialog_Close(playerid)
{
    Dialog_Reset(playerid);
    ShowPlayerDialog(playerid, -1, DIALOG_STYLE_MSGBOX, " ", " ", " ", "");
}

// Called from OnDialogResponse. Returns true when the dialog was ours.
stock bool:Dialog_HandleResponse(playerid, dialogid, response, listitem, inputtext[])
{
    if (dialogid != TDS_DIALOG_ID)
        return false;

    new slot = Studio_Slot(playerid);
    if (slot == -1 || !e_TdsDialog[slot][E_TDS_DIALOG_CREATED])
        return true;

    new callback[32 + 8];
    format(callback, sizeof callback, "edialog%s", e_TdsDialog[slot][E_TDS_DIALOG_CALLBACK]);
    e_TdsDialog[slot][E_TDS_DIALOG_CREATED] = false;
    e_TdsDialog[slot][E_TDS_DIALOG_ERROR][0] = EOS;

    // A '%' in input would be read as a format specifier further on.
    for (new i = 0, l = strlen(inputtext); i < l; i++)
        if (inputtext[i] == '%')
            inputtext[i] = '#';

    new max_listitem = e_TdsDialog[slot][E_TDS_DIALOG_LISTS];
    if (max_listitem > 0)
    {
        if (listitem != -1 && listitem >= max_listitem) listitem = max_listitem - 1;
        if (listitem < 0 && response) listitem = 0;
    }

    CallLocalFunction(callback, "iiis", playerid, response, listitem, isnull(inputtext) ? ("\1") : inputtext);
    return true;
}



/*
    DialogMod: list rows that carry a value (params), passed to the callback
    as dlmo_<callback>(playerid, response, inputtext[], params).
*/

stock DialogMod_Reset(playerid)
{
    new slot = Studio_Slot(playerid);
    if (slot == -1)
        return;

    e_TdsDialogMod[slot][E_TDS_DIALOGMOD_BODY][0] = EOS;
    e_TdsDialogMod[slot][E_TDS_DIALOGMOD_COUNT] = 0;
}

stock DialogMod_Add(playerid, const string[], params = -1, {Float, _}:...)
{
    new slot = Studio_Slot(playerid);
    if (slot == -1)
        return;

    new index = e_TdsDialogMod[slot][E_TDS_DIALOGMOD_COUNT];
    if (index >= MAX_DIALOGMOD_ITENS)
        return;

    new row[256 + 1];
    TdsVa_Format(row, sizeof row, string, 3);
    strcat(row, "\n");

    if (strlen(e_TdsDialogMod[slot][E_TDS_DIALOGMOD_BODY]) + strlen(row) >= TDS_DIALOG_BODY_SIZE)
        return;

    strcat(e_TdsDialogMod[slot][E_TDS_DIALOGMOD_BODY], row, TDS_DIALOG_BODY_SIZE);
    e_TdsDialogMod[slot][E_TDS_DIALOGMOD_PARAMS][index] = params;
    e_TdsDialogMod[slot][E_TDS_DIALOGMOD_COUNT]++;
}

stock DialogMod_Create(playerid, DIALOG_STYLE:style, const title[], const button1[], const button2[], const callback[])
{
    new slot = Studio_Slot(playerid);
    if (slot == -1)
        return;

    strcopy(e_TdsDialogMod[slot][E_TDS_DIALOGMOD_CALLBACK], callback);
    e_TdsDialogMod[slot][E_TDS_DIALOGMOD_STYLE] = style;

    // Rows were added before; show them through the normal dialog path.
    // (The body is copied: Dialog_Create keeps its own copy.)
    new body[TDS_DIALOG_BODY_SIZE];
    strcopy(body, e_TdsDialogMod[slot][E_TDS_DIALOGMOD_BODY]);
    Dialog_Create(playerid, "D_DIALOGMOD", style, title, body, button1, button2);
}

Dialog:D_DIALOGMOD(playerid, response, listitem, inputtext[])
{
    new slot = Studio_Slot(playerid);
    if (slot == -1)
        return true;

    new
        row = listitem + (e_TdsDialogMod[slot][E_TDS_DIALOGMOD_STYLE] == DIALOG_STYLE_TABLIST_HEADERS ? 1 : 0),
        params = -1,
        callback[32 + 8]
    ;

    if (0 <= row < e_TdsDialogMod[slot][E_TDS_DIALOGMOD_COUNT])
        params = e_TdsDialogMod[slot][E_TDS_DIALOGMOD_PARAMS][row];

    format(callback, sizeof callback, "dlmo_%s", e_TdsDialogMod[slot][E_TDS_DIALOGMOD_CALLBACK]);
    DialogMod_Reset(playerid);
    CallLocalFunction(callback, "iisi", playerid, response, inputtext, params);
    return true;
}
