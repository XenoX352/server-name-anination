#include <YSI_Coding\y_hooks>
#define ANIM_DURATION 800
#define DISPLAY_DELAY 3000

new const g_szLogoTexts[][] = {
    "Morch Community ~y~v0.1",
    "Website : ~y~morchcommunity.net",
    "Connect : ~y~play.morchcommunity.net"
};

enum e_AnimStage {
    STAGE_FADE_IN,
    STAGE_DISPLAY,
    STAGE_FADE_OUT
};

new PlayerText:g_tdLogo[MAX_PLAYERS];
new g_iAnimMoveID[MAX_PLAYERS];
new g_iAnimColorID[MAX_PLAYERS];
new g_iAnimStep[MAX_PLAYERS];
new g_iAnimStage[MAX_PLAYERS];
new g_iAnimTimer[MAX_PLAYERS];

stock StopPlayerAnimations(playerid) {
    if (g_iAnimMoveID[playerid] != -1) {
        PlayerText_StopMove(g_iAnimMoveID[playerid]);
        g_iAnimMoveID[playerid] = -1;
    }
    if (g_iAnimColorID[playerid] != -1) {
        PlayerText_StopMove(g_iAnimColorID[playerid]);
        g_iAnimColorID[playerid] = -1;
    }
    if (g_iAnimTimer[playerid] != 0) {
        KillTimer(g_iAnimTimer[playerid]);
        g_iAnimTimer[playerid] = 0;
    }
}

forward StartLogoAnim(playerid, step, stage);
public StartLogoAnim(playerid, step, stage) {
    StopPlayerAnimations(playerid);
    g_iAnimStage[playerid] = stage;
    PlayerTextDrawSetString(playerid, g_tdLogo[playerid], g_szLogoTexts[step]);

    new Float:startX, Float:endX, startColor, endColor;
    if (stage == STAGE_FADE_IN) {
        startX = 800.0;
        endX = 633.0;
        startColor = 0x00000000;
        endColor = 0xFFFFFFFF;
    } else {
        startX = 633.0;
        endX = 800.0;
        startColor = 0xFFFFFFFF;
        endColor = 0x00000000;
    }

    PlayerTextDrawSetPos(playerid, g_tdLogo[playerid], startX, 9.0);
    PlayerTextDrawColour(playerid, g_tdLogo[playerid], startColor);
    PlayerTextDrawShow(playerid, g_tdLogo[playerid]);

    g_iAnimMoveID[playerid] = PlayerText_MoveTo(playerid, g_tdLogo[playerid], endX, 9.0, ANIM_DURATION, EASE_OUT_QUAD);
    g_iAnimColorID[playerid] = PlayerText_InterpolateColor(playerid, g_tdLogo[playerid], endColor, ANIM_DURATION, EASE_OUT_QUAD);

    g_iAnimTimer[playerid] = SetTimerEx("OnLogoAnimFinish", ANIM_DURATION, false, "iii", playerid, step, stage);
    return 1;
}

forward OnLogoAnimFinish(playerid, step, stage);
public OnLogoAnimFinish(playerid, step, stage) {
    if (stage == STAGE_FADE_IN) {
        g_iAnimTimer[playerid] = SetTimerEx("StartLogoAnim", DISPLAY_DELAY, false, "iii", playerid, step, STAGE_FADE_OUT);
    } else {
        new nextStep = (step + 1) % sizeof(g_szLogoTexts);
        StartLogoAnim(playerid, nextStep, STAGE_FADE_IN);
    }
    return 1;
}

hook OnPlayerConnect(playerid) {
    g_tdLogo[playerid] = CreatePlayerTextDraw(playerid, 633.000, 9.000, "Morch Community v ~y~0.1");
    PlayerTextDrawLetterSize(playerid, g_tdLogo[playerid], 0.150, 0.999);
    PlayerTextDrawAlignment(playerid, g_tdLogo[playerid], TEXT_DRAW_ALIGN_RIGHT);
    PlayerTextDrawColour(playerid, g_tdLogo[playerid], -1);
    PlayerTextDrawSetShadow(playerid, g_tdLogo[playerid], 1);
    PlayerTextDrawSetOutline(playerid, g_tdLogo[playerid], 1);
    PlayerTextDrawBackgroundColour(playerid, g_tdLogo[playerid], 150);
    PlayerTextDrawFont(playerid, g_tdLogo[playerid], TEXT_DRAW_FONT_1);
    PlayerTextDrawSetProportional(playerid, g_tdLogo[playerid], true);
    PlayerTextDrawHide(playerid, g_tdLogo[playerid]);

    g_iAnimMoveID[playerid] = -1;
    g_iAnimColorID[playerid] = -1;
    g_iAnimStep[playerid] = 0;
    g_iAnimStage[playerid] = STAGE_FADE_IN;
    g_iAnimTimer[playerid] = 0;
    return 1;
}

hook OnPlayerDisconnect(playerid, reason) {
    StopPlayerAnimations(playerid);
    PlayerTextDrawDestroy(playerid, g_tdLogo[playerid]);
    return 1;
}
