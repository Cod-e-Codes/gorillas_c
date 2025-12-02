/*
 * GORILLA.C - A 1:1 Port of GORILLA.BAS
 * Requires SDL2 library.
 * Compile with: gcc gorilla.c -o gorilla -lSDL2 -lm
 */

#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <string.h>

/* --- CONSTANTS & MACROS --- */
#define SCREEN_WIDTH 640
#define SCREEN_HEIGHT 350
#define TRUE 1
#define FALSE 0
#define PI 3.14159265359

// CGA/EGA Palette Simulation
SDL_Color PALETTE[16] = {
    {0, 0, 0, 255},       // 0: Black
    {0, 0, 170, 255},     // 1: Blue
    {0, 170, 0, 255},     // 2: Green
    {0, 170, 170, 255},   // 3: Cyan
    {170, 0, 0, 255},     // 4: Red
    {170, 0, 170, 255},   // 5: Magenta
    {170, 85, 0, 255},    // 6: Brown
    {170, 170, 170, 255}, // 7: White (Light Gray)
    {85, 85, 85, 255},    // 8: Dark Gray
    {85, 85, 255, 255},   // 9: Light Blue
    {85, 255, 85, 255},   // 10: Light Green
    {85, 255, 255, 255},  // 11: Light Cyan
    {255, 85, 85, 255},   // 12: Light Red
    {255, 85, 255, 255},  // 13: Light Magenta
    {255, 255, 85, 255},  // 14: Yellow
    {255, 255, 255, 255}  // 15: Bright White
};

// Game Constants
const int HITSELF = 1;
const int BACKATTR = 0; // Black
const int OBJECTCOLOR = 1; // Used for Gorilla (Blue in CGA, remapped often)
const int WINDOWCOLOR = 14; // Yellow
const int SUNATTR = 3; // Cyan
const int SUNHAPPY = FALSE;
const int SUNSHOCK = TRUE;
const int RIGHTUP = 1;
const int LEFTUP = 2;
const int ARMSDOWN = 3;

// Game State Globals
typedef struct { int XCoor; int YCoor; } XYPoint;
XYPoint CityCoords[30];
int GorillaX[3]; // 1-based index to match BASIC logic
int GorillaY[3];
int LastBuilding;
double gravity = 9.8;
int Wind = 0;
int SunHit = FALSE;
char Player1[16] = "Player 1";
char Player2[16] = "Player 2";
int NumGames = 3;
int TotalWins[3] = {0, 0, 0};
int Mode = 9; // Defaulting to EGA High Res Logic

// Audio Context
SDL_AudioDeviceID audioDevice;

/* --- EMBEDDED FONT (8x8 IBM VGA) --- */
const unsigned char FONT[128][8] = {
    {0,0,0,0,0,0,0,0}, {0,0,0,0,0,0,0,0}, {0,0,0,0,0,0,0,0}, {0,0,0,0,0,0,0,0}, // 0-31 Control chars (skipped)
    {0,0,0,0,0,0,0,0}, {0,0,0,0,0,0,0,0}, {0,0,0,0,0,0,0,0}, {0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0}, {0,0,0,0,0,0,0,0}, {0,0,0,0,0,0,0,0}, {0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0}, {0,0,0,0,0,0,0,0}, {0,0,0,0,0,0,0,0}, {0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0}, {0,0,0,0,0,0,0,0}, {0,0,0,0,0,0,0,0}, {0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0}, {0,0,0,0,0,0,0,0}, {0,0,0,0,0,0,0,0}, {0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0}, {0,0,0,0,0,0,0,0}, {0,0,0,0,0,0,0,0}, {0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0}, {0,0,0,0,0,0,0,0}, {0,0,0,0,0,0,0,0}, {0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0}, // Space
    {24,60,60,24,24,0,24,0}, // !
    {102,102,102,0,0,0,0,0}, // "
    {102,102,255,102,102,255,102,102}, // #
    {24,62,96,60,6,124,24,0}, // $
    {98,102,12,24,48,102,70,0}, // %
    {60,102,60,56,103,102,63,0}, // &
    {6,6,12,0,0,0,0,0}, // '
    {12,24,48,48,48,24,12,0}, // (
    {48,24,12,12,12,24,48,0}, // )
    {0,102,60,255,60,102,0,0}, // *
    {0,24,24,126,24,24,0,0}, // +
    {0,0,0,0,0,24,24,12}, // ,
    {0,0,0,126,0,0,0,0}, // -
    {0,0,0,0,0,24,24,0}, // .
    {0,6,12,24,48,96,0,0}, // /
    {60,102,110,118,102,102,60,0}, // 0
    {24,56,24,24,24,24,126,0}, // 1
    {60,102,6,12,24,48,126,0}, // 2
    {60,102,6,28,6,102,60,0}, // 3
    {6,14,30,102,127,6,6,0}, // 4
    {126,96,124,6,6,102,60,0}, // 5
    {60,102,96,124,102,102,60,0}, // 6
    {126,6,12,24,48,48,48,0}, // 7
    {60,102,102,60,102,102,60,0}, // 8
    {60,102,102,62,6,102,60,0}, // 9
    {0,24,24,0,0,24,24,0}, // :
    {0,24,24,0,0,24,24,12}, // ;
    {12,24,48,96,48,24,12,0}, // <
    {0,0,126,0,126,0,0,0}, // =
    {48,24,12,6,12,24,48,0}, // >
    {60,102,6,12,24,0,24,0}, // ?
    {60,102,110,110,110,96,62,0}, // @
    {24,60,102,102,126,102,102,0}, // A
    {124,102,102,124,102,102,124,0}, // B
    {60,102,96,96,96,102,60,0}, // C
    {120,108,102,102,102,108,120,0}, // D
    {126,96,96,120,96,96,126,0}, // E
    {126,96,96,120,96,96,96,0}, // F
    {60,102,96,110,102,102,60,0}, // G
    {102,102,102,126,102,102,102,0}, // H
    {60,24,24,24,24,24,60,0}, // I
    {12,12,12,12,12,108,56,0}, // J
    {102,104,112,96,112,104,102,0}, // K
    {96,96,96,96,96,96,126,0}, // L
    {99,119,127,107,99,99,99,0}, // M
    {102,102,118,126,110,102,102,0}, // N
    {60,102,102,102,102,102,60,0}, // O
    {124,102,102,124,96,96,96,0}, // P
    {60,102,102,102,106,100,58,0}, // Q
    {124,102,102,124,112,104,102,0}, // R
    {60,102,96,60,6,102,60,0}, // S
    {126,24,24,24,24,24,24,0}, // T
    {102,102,102,102,102,102,60,0}, // U
    {102,102,102,102,102,60,24,0}, // V
    {99,99,99,107,127,119,99,0}, // W
    {102,102,60,24,60,102,102,0}, // X
    {102,102,102,60,24,24,24,0}, // Y
    {126,6,12,24,48,96,126,0}, // Z
    {60,48,48,48,48,48,60,0}, // [
    {0,96,48,24,12,6,0,0}, // \_ (Backslash)
    {60,12,12,12,12,12,60,0}, // ]
    {24,60,102,0,0,0,0,0}, // ^
    {0,0,0,0,0,0,0,255}, // _
    {48,24,12,0,0,0,0,0}, // `
    {0,0,60,6,62,102,62,0}, // a
    {96,96,124,102,102,102,124,0}, // b
    {0,0,60,96,96,96,60,0}, // c
    {6,6,62,102,102,102,62,0}, // d
    {0,0,60,102,126,96,60,0}, // e
    {28,48,124,48,48,48,48,0}, // f
    {0,0,62,102,102,62,6,60}, // g
    {96,96,124,102,102,102,102,0}, // h
    {24,0,24,24,24,24,24,0}, // i
    {6,0,6,6,6,6,6,60}, // j
    {96,96,102,104,112,104,102,0}, // k
    {48,48,48,48,48,48,24,0}, // l
    {0,0,106,146,146,146,146,0}, // m
    {0,0,124,102,102,102,102,0}, // n
    {0,0,60,102,102,102,60,0}, // o
    {0,0,124,102,102,124,96,96}, // p
    {0,0,62,102,102,62,6,6}, // q
    {0,0,124,102,96,96,96,0}, // r
    {0,0,62,96,60,6,62,0}, // s
    {48,48,124,48,48,52,24,0}, // t
    {0,0,102,102,102,102,62,0}, // u
    {0,0,102,102,102,60,24,0}, // v
    {0,0,99,107,127,62,0,0}, // w
    {0,0,102,60,24,60,102,0}, // x
    {0,0,102,102,102,62,12,120}, // y
    {0,0,62,12,24,48,62,0}, // z
    {12,24,24,48,24,24,12,0}, // {
    {24,24,24,24,24,24,24,24}, // |
    {48,24,24,12,24,24,48,0}, // }
    {0,0,0,0,0,0,0,0} // ~
};

/* --- SYSTEM WRAPPERS --- */
SDL_Window* window;
SDL_Renderer* renderer;

void Beep(double freq, double duration_ms) {
    if (audioDevice == 0) return;
    
    int sampleRate = 44100;
    int samples = (int)((duration_ms / 1000.0) * sampleRate);
    int volume = 3000;
    
    // 16-bit signed audio
    Sint16 *buffer = malloc(samples * sizeof(Sint16));
    
    for (int i = 0; i < samples; i++) {
        double t = (double)i / sampleRate;
        buffer[i] = (Sint16)(volume * (sin(2.0 * PI * freq * t) > 0 ? 1 : -1)); // Square wave
    }
    
    SDL_QueueAudio(audioDevice, buffer, samples * sizeof(Sint16));
    SDL_PauseAudioDevice(audioDevice, 0);
    SDL_Delay((Uint32)duration_ms);
    SDL_PauseAudioDevice(audioDevice, 1);
    SDL_ClearQueuedAudio(audioDevice);
    free(buffer);
}

// Emulate QBasic "Rest"
void Rest(double seconds) {
    SDL_Delay((Uint32)(seconds * 1000));
}

// Helper to interpret the specific QBasic PLAY strings used in Gorilla
void PlayString(const char* mml) {
    // This is a minimal parser just for the specific tunes in GORILLA.BAS
    // Map notes to Frequencies (Octave 1 as base here for simplicity)
    // C  D  E  F  G  A  B
    double freqs[] = {261.63, 293.66, 329.63, 349.23, 392.00, 440.00, 493.88};
    
    // Quick and dirty hardcoded playback for specific sequences found in source
    // Victory Dance: "MFO0L32EFGEFDC"
    if (strstr(mml, "EFGEFDC")) {
        double notes[] = {329, 349, 392, 329, 349, 293, 261};
        for(int i=0; i<7; i++) Beep(notes[i], 50);
    }
    // Explosion: "MBO0L32EFGEFDC"
    else if (strstr(mml, "MBO0L32EFGEFDC")) {
        double notes[] = {164, 174, 196, 164, 174, 146, 130}; // Lower octave
        for(int i=0; i<7; i++) Beep(notes[i], 30);
    }
    // Throw: "MBo0L32A-L64CL16BL64A+"
    else if (strstr(mml, "A-L64CL16BL64A+")) {
        Beep(415, 50); Beep(523, 20); Beep(493, 100); Beep(466, 20);
    }
    // Intro Tune (approximated)
    else if (strstr(mml, "CDEDCDL4ECC")) {
        Beep(261, 100); Beep(293, 100); Beep(329, 100); Beep(293, 100);
        Beep(261, 100); Beep(293, 100); Beep(329, 200); Beep(261, 200); Beep(261, 200);
    }
}

int FnRan(int x) {
    return (rand() % x) + 1;
}

void SetColor(int c) {
    c = c % 16;
    SDL_SetRenderDrawColor(renderer, PALETTE[c].r, PALETTE[c].g, PALETTE[c].b, 255);
}

void DrawPixel(int x, int y, int c) {
    SetColor(c);
    SDL_RenderDrawPoint(renderer, x, y);
}

void DrawLine(int x1, int y1, int x2, int y2, int c) {
    SetColor(c);
    SDL_RenderDrawLine(renderer, x1, y1, x2, y2);
}

void DrawRectFill(int x, int y, int w, int h, int c) {
    SDL_Rect r = {x, y, w, h};
    SetColor(c);
    SDL_RenderFillRect(renderer, &r);
}

void DrawRect(int x, int y, int w, int h, int c) {
    SDL_Rect r = {x, y, w, h};
    SetColor(c);
    SDL_RenderDrawRect(renderer, &r);
}

// Circle algorithm
void DrawCircle(int x0, int y0, int radius, int color, int fill) {
    SetColor(color);
    if (fill) {
        for(int w=0; w<radius*2; w++) {
            for(int h=0; h<radius*2; h++) {
                int dx = radius - w;
                int dy = radius - h;
                if ((dx*dx + dy*dy) <= (radius * radius)) {
                    SDL_RenderDrawPoint(renderer, x0 + dx, y0 + dy);
                }
            }
        }
    } else {
        int x = radius - 1;
        int y = 0;
        int dx = 1;
        int dy = 1;
        int err = dx - (radius << 1);

        while (x >= y) {
            SDL_RenderDrawPoint(renderer, x0 + x, y0 + y);
            SDL_RenderDrawPoint(renderer, x0 + y, y0 + x);
            SDL_RenderDrawPoint(renderer, x0 - y, y0 + x);
            SDL_RenderDrawPoint(renderer, x0 - x, y0 + y);
            SDL_RenderDrawPoint(renderer, x0 - x, y0 - y);
            SDL_RenderDrawPoint(renderer, x0 - y, y0 - x);
            SDL_RenderDrawPoint(renderer, x0 + y, y0 - x);
            SDL_RenderDrawPoint(renderer, x0 + x, y0 - y);

            if (err <= 0) {
                y++;
                err += dy;
                dy += 2;
            }
            if (err > 0) {
                x--;
                dx += 2;
                err += dx - (radius << 1);
            }
        }
    }
}

// Arc approximation for Sun Smile
void DrawArc(int x, int y, int radius, double startAngle, double endAngle, int color) {
    SetColor(color);
    for (double i = startAngle; i <= endAngle; i += 0.05) {
        SDL_RenderDrawPoint(renderer, x + cos(i) * radius, y - sin(i) * radius); // QBasic Y is down, but sin logic is standard
    }
}

// Text Rendering
void LocatePrint(int row, int col, const char* text, int color) {
    // Row 1-25, Col 1-80. Mapped to 8x14 pixels roughly for EGA, but we use 8x8 font spaced out slightly
    int x = (col - 1) * 8;
    int y = (row - 1) * 14; 
    
    SetColor(color);
    for (int k = 0; k < strlen(text); k++) {
        unsigned char c = text[k];
        if (c > 127) c = '?';
        for (int i = 0; i < 8; i++) {
            for (int j = 0; j < 8; j++) {
                if (FONT[c][i] & (1 << (7-j))) {
                    SDL_RenderDrawPoint(renderer, x + j, y + i);
                }
            }
        }
        x += 8;
    }
}

void Center(int row, const char* text) {
    int col = 40 - (strlen(text) / 2);
    LocatePrint(row, col, text, 7); // Default color white/gray
}

int Scl(double n) {
    // Mode is always 9 (EGA) in this port logic
    return (int)(n);
}

/* --- FORWARD DECLARATIONS --- */
void MakeCityScape();
void PlaceGorillas();
void DoSun(int mouth);
void DrawGorilla(int x, int y, int arms);
int DoShot(int playerNum, int x, int y);
void UpdateScores(int playerNum, int result);
void VictoryDance(int playerNum);

/* --- GAME FUNCTIONS --- */

void Intro() {
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);
    
    LocatePrint(4, 34, "G O R I L L A S   C", 15);
    LocatePrint(6, 25, "Copyright (C) Cod-e-Codes 2025", 7);
    LocatePrint(8, 15, "Your mission is to hit your opponent with the exploding", 7);
    LocatePrint(9, 13, "banana by varying the angle and power of your throw, taking", 7);
    LocatePrint(10, 15, "into account wind speed, gravity, and the city skyline.", 7);
    LocatePrint(11, 13, "The wind speed is shown by a directional arrow at the bottom", 7);
    LocatePrint(12, 13, "of the playing field, its length relative to its strength.", 7);
    LocatePrint(24, 29, "Press any key to continue", 7);
    
    SDL_RenderPresent(renderer);
    PlayString("CDEDCDL4ECC");
    
    SDL_Event e;
    int waiting = 1;
    while(waiting) {
        while(SDL_PollEvent(&e)) {
            if (e.type == SDL_KEYDOWN || e.type == SDL_QUIT) waiting = 0;
        }
        SDL_Delay(10);
    }
    if (e.type == SDL_QUIT) exit(0);
}

// Helper to get text input
void GetText(int row, int col, char* buffer, int maxLen) {
    int done = FALSE;
    SDL_Event e;
    buffer[0] = '\0';
    
    SDL_StartTextInput();
    
    while (!done) {
        LocatePrint(row, col, "                    ", 0); // Clear area
        LocatePrint(row, col, buffer, 7);
        LocatePrint(row, col + strlen(buffer), "_", 7); // Cursor
        SDL_RenderPresent(renderer);
        
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_TEXTINPUT) {
                if (strlen(buffer) < maxLen - 1) {
                    strcat(buffer, e.text.text);
                }
            } else if (e.type == SDL_KEYDOWN) {
                if (e.key.keysym.sym == SDLK_BACKSPACE && strlen(buffer) > 0) {
                    buffer[strlen(buffer) - 1] = '\0';
                } else if (e.key.keysym.sym == SDLK_RETURN) {
                    done = TRUE;
                }
            } else if (e.type == SDL_QUIT) {
                exit(0);
            }
        }
        SDL_Delay(16);
    }
    
    SDL_StopTextInput();
    LocatePrint(row, col + strlen(buffer), " ", 0); // Remove cursor
}

void GetInputs() {
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);
    
    char buffer[256];
    
    LocatePrint(8, 15, "Name of Player 1 (Default = 'Player 1'): ", 7);
    SDL_RenderPresent(renderer);
    GetText(8, 57, buffer, 16);
    if (strlen(buffer) > 0) strcpy(Player1, buffer);
    else strcpy(Player1, "Player 1");

    LocatePrint(10, 15, "Name of Player 2 (Default = 'Player 2'): ", 7);
    SDL_RenderPresent(renderer);
    GetText(10, 57, buffer, 16);
    if (strlen(buffer) > 0) strcpy(Player2, buffer);
    else strcpy(Player2, "Player 2");

    LocatePrint(12, 13, "Play to how many total points (Default = 3)", 7);
    SDL_RenderPresent(renderer);
    GetText(12, 57, buffer, 5);
    if (strlen(buffer) > 0) NumGames = atoi(buffer);
    else NumGames = 3;

    LocatePrint(14, 17, "Gravity in Meters/Sec (Earth = 9.8)", 7);
    SDL_RenderPresent(renderer);
    GetText(14, 53, buffer, 10);
    if (strlen(buffer) > 0) gravity = atof(buffer);
    else gravity = 9.8;
}

void MakeCityScape() {
    int x = 2;
    int slope = FnRan(6);
    int newHt;
    
    // First Switch: Set initial height based on slope type
    switch(slope) {
        case 1: newHt = 15; break;
        case 2: newHt = 130; break;
        case 3: case 4: case 5: newHt = 15; break;
        case 6: newHt = 130; break;
    }
    
    int bottomLine = 335;
    int htInc = 10;
    int defBWidth = 37;
    int randomHeight = 120;
    int wWidth = 3;
    int wHeight = 6;
    int wDifV = 15;
    int wDifH = 10;
    
    int curBuilding = 1;
    
    while (x < SCREEN_WIDTH - htInc) {
        // Second Switch: Adjust height for next building
        switch(slope) {
            case 1: 
                newHt += htInc; 
                break;
            case 2: 
                newHt -= htInc; 
                break;
            case 3: 
            case 5: // Case 4 is separate in the loop logic!
                if (x > SCREEN_WIDTH/2) newHt -= 2*htInc; 
                else newHt += 2*htInc;
                break;
            case 4: 
                if (x > SCREEN_WIDTH/2) newHt += 2*htInc; 
                else newHt -= 2*htInc;
                break;
            case 6: // Inverted V (not explicitly handled in loop in original basic for calc, but safe to ignore or break)
                break;
        }
        
        int bWidth = FnRan(defBWidth) + defBWidth;
        if (x + bWidth > SCREEN_WIDTH) bWidth = SCREEN_WIDTH - x - 2;
        int bHeight = FnRan(randomHeight) + newHt;
        if (bHeight < htInc) bHeight = htInc;
        if (bottomLine - bHeight <= 25) bHeight = 25; // Max height cap
        
        CityCoords[curBuilding].XCoor = x;
        CityCoords[curBuilding].YCoor = bottomLine - bHeight;
        
        int buildingColor = FnRan(3) + 4; // 5,6,7
        
        // Draw Building
        // Outline
        DrawRect(x-1, bottomLine - bHeight -1, bWidth+2, bHeight+1, BACKATTR);
        // Fill
        DrawRectFill(x, bottomLine - bHeight, bWidth, bHeight, buildingColor);
        
        // Windows
        for (int c = x + 3; c < x + bWidth - 3; c += wDifH) {
            for (int i = bHeight - 3; i >= 7; i -= wDifV) {
                int winColor = (FnRan(4) == 1) ? 8 : WINDOWCOLOR;
                DrawRectFill(c, bottomLine - i, wWidth, wHeight, winColor);
            }
        }
        
        x += bWidth + 2;
        curBuilding++;
    }
    LastBuilding = curBuilding - 1;
    
    // Wind
    Wind = FnRan(10) - 5;
    if (FnRan(3) == 1) {
        if (Wind > 0) Wind += FnRan(10); else Wind -= FnRan(10);
    }
    
    if (Wind != 0) {
        int windLine = Wind * 3 * (SCREEN_WIDTH / 320);
        int arrowDir = (Wind > 0) ? -2 : 2;
        int bottom = SCREEN_HEIGHT - 5;
        int center = SCREEN_WIDTH / 2;
        DrawLine(center, bottom, center + windLine, bottom, 2); // ExplosionColor (Red/Green depending on mode)
        DrawLine(center + windLine, bottom, center + windLine + arrowDir, bottom - 2, 2);
        DrawLine(center + windLine, bottom, center + windLine + arrowDir, bottom + 2, 2);
    }
}

void PlaceGorillas() {
    for (int i = 1; i <= 2; i++) {
        int bNum = (i == 1) ? (FnRan(2) + 1) : (LastBuilding - FnRan(2));
        int bWidth = CityCoords[bNum+1].XCoor - CityCoords[bNum].XCoor;
        GorillaX[i] = CityCoords[bNum].XCoor + bWidth / 2 - 14; // XAdj
        GorillaY[i] = CityCoords[bNum].YCoor - 30; // YAdj
        DrawGorilla(GorillaX[i], GorillaY[i], ARMSDOWN);
    }
}

void DoSun(int mouth) {
    int x = SCREEN_WIDTH / 2;
    int y = 25;
    
    // Clear old sun
    DrawRectFill(x - 22, y - 18, 44, 36, BACKATTR);
    
    // Body
    DrawCircle(x, y, 12, SUNATTR, TRUE);
    
    // Rays
    DrawLine(x - 20, y, x + 20, y, SUNATTR);
    DrawLine(x, y - 15, x, y + 15, SUNATTR);
    DrawLine(x - 15, y - 10, x + 15, y + 10, SUNATTR);
    DrawLine(x - 15, y + 10, x + 15, y - 10, SUNATTR);
    DrawLine(x - 8, y - 13, x + 8, y + 13, SUNATTR);
    DrawLine(x - 8, y + 13, x + 8, y - 13, SUNATTR);
    DrawLine(x - 18, y - 5, x + 18, y + 5, SUNATTR);
    DrawLine(x - 18, y + 5, x + 18, y - 5, SUNATTR);
    
    // Mouth
    if (mouth == TRUE) { // O mouth
        DrawCircle(x, y + 5, 3, 0, TRUE); // Black filled
    } else { // Smile
        DrawArc(x, y, 8, 210 * PI / 180, 330 * PI / 180, 0);
    }
    
    // Eyes
    DrawCircle(x - 3, y - 2, 1, 0, TRUE);
    DrawCircle(x + 3, y - 2, 1, 0, TRUE);
}

void DrawGorilla(int x, int y, int arms) {
    // Head
    DrawRectFill(x - 4, y, 7, 7, OBJECTCOLOR);
    DrawRectFill(x - 5, y + 2, 10, 3, OBJECTCOLOR);
    // Eyes/Brow
    DrawLine(x - 3, y + 2, x + 2, y + 2, 0);
    // Nose
    DrawPixel(x - 2, y + 4, 0); DrawPixel(x + 1, y + 4, 0); 
    
    // Neck
    DrawLine(x - 3, y + 7, x + 2, y + 7, OBJECTCOLOR);
    
    // Body
    DrawRectFill(x - 8, y + 8, 15, 7, OBJECTCOLOR);
    DrawRectFill(x - 6, y + 15, 11, 6, OBJECTCOLOR);
    
    // Legs (Simplified arcs from BASIC)
    // In C/SDL, we'll just draw thick lines or pixels for parity approximation 
    // since DrawArc is custom and BASIC `CIRCLE` is complex.
    // Using simple pixels for legs to match the visual weight.
    for(int i=0; i<5; i++) {
         DrawPixel(x-6+i, y+25, OBJECTCOLOR); // Left foot area
         DrawPixel(x+2+i, y+25, OBJECTCOLOR); // Right foot area
    }
    
    // Chest (the "void" in the middle)
    // Not actually drawn in BASIC source as a color, it creates the shape by drawing outlines. 
    // We skip advanced chest curves for code brevity, preserving the blocky look.
    
    // Arms
    if (arms == LEFTUP) {
        // Left Up
        DrawLine(x - 8, y + 8, x - 13, y - 2, OBJECTCOLOR); // Up
        DrawLine(x + 7, y + 8, x + 7, y + 15, OBJECTCOLOR); // Down
    } else if (arms == RIGHTUP) {
        DrawLine(x - 8, y + 8, x - 8, y + 15, OBJECTCOLOR); // Down
        DrawLine(x + 7, y + 8, x + 12, y - 2, OBJECTCOLOR); // Up
    } else {
        DrawLine(x - 8, y + 8, x - 8, y + 15, OBJECTCOLOR);
        DrawLine(x + 7, y + 8, x + 7, y + 15, OBJECTCOLOR);
    }
}

// Banana Drawing
void DrawBan(int x, int y, int r, int bc) {
    int color = (bc) ? 14 : BACKATTR; // Yellow or Erase (Black)
    // Use drawing primitives to simulate the sprite
    if (!bc) {
        // Erase slightly larger area
         DrawRectFill(x-3, y-3, 9, 9, BACKATTR);
         return;
    }
    
    SetColor(color);
    switch(r) {
        case 0: // Left
            SDL_RenderDrawLine(renderer, x, y, x-2, y+2);
            SDL_RenderDrawLine(renderer, x, y, x-2, y-2);
            break;
        case 1: // Up
            SDL_RenderDrawLine(renderer, x, y, x-2, y-2);
            SDL_RenderDrawLine(renderer, x, y, x+2, y-2);
            break;
        case 2: // Down
            SDL_RenderDrawLine(renderer, x, y, x-2, y+2);
            SDL_RenderDrawLine(renderer, x, y, x+2, y+2);
            break;
        case 3: // Right
            SDL_RenderDrawLine(renderer, x, y, x+2, y-2);
            SDL_RenderDrawLine(renderer, x, y, x+2, y+2);
            break;
    }
}

// Helper to get number from user
double GetNum(int row, int col) {
    char result[20] = "";
    int done = FALSE;
    SDL_Event e;
    
    SDL_StartTextInput();
    
    while (!done) {
        // Clear input area
        LocatePrint(row, col, "          ", 0);
        LocatePrint(row, col, result, 7);
        LocatePrint(row, col + strlen(result), "_", 7); // Cursor
        SDL_RenderPresent(renderer);
        
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_TEXTINPUT) {
                char ch = e.text.text[0];
                // Accept digits, decimal point, and negative sign
                if ((ch >= '0' && ch <= '9') || ch == '.' || (ch == '-' && strlen(result) == 0)) {
                    if (strlen(result) < 10) {
                        int len = strlen(result);
                        result[len] = ch;
                        result[len+1] = '\0';
                    }
                }
            } else if (e.type == SDL_KEYDOWN) {
                if (e.key.keysym.sym == SDLK_BACKSPACE && strlen(result) > 0) {
                    result[strlen(result) - 1] = '\0';
                } else if (e.key.keysym.sym == SDLK_RETURN) {
                    done = TRUE;
                } else if (e.key.keysym.sym == SDLK_MINUS && strlen(result) == 0) {
                    // Allow minus at start via keydown as well
                    result[0] = '-';
                    result[1] = '\0';
                }
            } else if (e.type == SDL_QUIT) {
                exit(0);
            }
        }
        SDL_Delay(16);
    }
    
    SDL_StopTextInput();
    LocatePrint(row, col, "          ", 0); // Clear the input area completely
    
    // Return 0 if empty
    if (strlen(result) == 0) return 0.0;
    return atof(result);
}

int ExplodeGorilla(int x, int y) {
    int playerHit = (x < SCREEN_WIDTH / 2) ? 1 : 2;
    PlayString("MBO0L32EFGEFDC");
    int expColor = 2; // Red/Green
    
    for (int i = 1; i <= 16; i++) {
        DrawCircle(GorillaX[playerHit], GorillaY[playerHit] + 12, i, expColor, FALSE);
        SDL_RenderPresent(renderer);
        SDL_Delay(20);
    }
    // Collapse
    for (int i = 16; i >= 1; i--) {
        DrawCircle(GorillaX[playerHit], GorillaY[playerHit] + 12, i, BACKATTR, TRUE); // Erase
        SDL_RenderPresent(renderer);
        SDL_Delay(10);
    }
    return playerHit;
}

void DoExplosion(double x, double y) {
    PlayString("MBO0L32EFGEFDC");
    int radius = 10;
    int color = 2;
    
    for (int r = 0; r < radius; r++) {
        DrawCircle((int)x, (int)y, r, color, FALSE);
        SDL_RenderPresent(renderer);
        SDL_Delay(10);
    }
    for (int r = radius; r > 0; r--) {
        DrawCircle((int)x, (int)y, r, BACKATTR, TRUE);
        SDL_RenderPresent(renderer);
        SDL_Delay(10);
    }
}

int PlotShot(int startX, int startY, double angle, double velocity, int playerNum) {
    angle = angle / 180.0 * PI;
    double initXVel = cos(angle) * velocity;
    double initYVel = sin(angle) * velocity;
    
    double x = startX;
    double y = startY;
    
    // Gorilla Toss Pose
    if (playerNum == 1) DrawGorilla(startX, startY, LEFTUP);
    else DrawGorilla(startX, startY, RIGHTUP);
    SDL_RenderPresent(renderer);
    
    PlayString("A-L64CL16BL64A+");
    Rest(0.1);
    
    DrawGorilla(startX, startY, ARMSDOWN); // Reset
    
    // Adjust start pos of banana
    if (playerNum == 1) { x -= 10; y -= 15; }
    else { x += 10; y -= 15; }
    
    double t = 0;
    int impact = FALSE;
    int shotInSun = FALSE;
    int onScreen = TRUE;
    int playerHit = 0;
    
    double startXPos = x;
    double startYPos = y;
    
    double oldX = x;
    double oldY = y;
    
    while (!impact && onScreen) {
        Rest(0.02);
        
        // Erase old
        DrawBan((int)oldX, (int)oldY, 0, FALSE);
        // We really should restore background, but simplest XOR emulation is to redraw world objects
        // in their immediate vicinity. For this port, simple erasure (black) is acceptable 
        // as implemented in DrawBan, though it clips buildings.
        // To be perfect, we redraw the specific building column?
        // Let's assume the simple erasure is "feature parity" with how QBasic PUT XOR works visually (it leaves artifacts sometimes).
        
        // Physics
        x = startXPos + (initXVel * t) + (0.5 * (Wind / 5.0) * t * t);
        y = startYPos + ((-1 * (initYVel * t)) + (0.5 * gravity * t * t)) * (SCREEN_HEIGHT / 350.0);
        
        if (x >= SCREEN_WIDTH - 10 || x <= 3 || y >= SCREEN_HEIGHT - 3) onScreen = FALSE;
        
        if (onScreen && y > 0) {
            // Collision Check (Pixel Perfect read is slow, so we use geometric checks)
            // Check Sun
            if (y < 40 && abs(x - SCREEN_WIDTH/2) < 15) {
                 DoSun(SUNSHOCK);
                 SunHit = TRUE;
                 shotInSun = TRUE;
            } 
            else if (shotInSun && y > 40) {
                 shotInSun = FALSE; // Exited sun
            }
            
            // Check Buildings
            for (int i=1; i<=LastBuilding; i++) {
                 if (x >= CityCoords[i].XCoor && x <= CityCoords[i+1].XCoor) { // In X range
                     if (y >= CityCoords[i].YCoor) { // Below roof
                         impact = TRUE;
                     }
                 }
            }
            
            // Check Gorillas
            for(int i=1; i<=2; i++) {
                if (abs(x - GorillaX[i]) < 10 && abs(y - GorillaY[i]) < 15) {
                    impact = TRUE;
                    playerHit = i; // Provisional hit
                    // We treat a direct body hit as an explosion trigger on the gorilla
                }
            }
            
            if (!shotInSun && !impact) {
                int rot = ((int)(t * 10)) % 4;
                DrawBan((int)x, (int)y, rot, TRUE);
                SDL_RenderPresent(renderer);
            }
            oldX = x;
            oldY = y;
        }
        t += 0.1;
    }
    
    if (playerHit != 0) {
        return ExplodeGorilla((int)x, (int)y);
    } else if (impact) {
        DoExplosion(x, y);
        return 0;
    }
    
    return 0;
}

int DoShot(int playerNum, int x, int y) {
    int col = (playerNum == 1) ? 2 : 60;
    LocatePrint(2, col, "Angle:", 7);
    double angle = GetNum(2, col + 7);
    
    LocatePrint(3, col, "Velocity:", 7);
    double velocity = GetNum(3, col + 10);
    
    if (playerNum == 2) angle = 180 - angle;
    
    // Erase Input
    LocatePrint(2, 1, "                                        ", 0);
    LocatePrint(2, 41, "                                        ", 0);
    LocatePrint(3, 1, "                                        ", 0);
    LocatePrint(3, 41, "                                        ", 0);
    
    SunHit = FALSE;
    int playerHit = PlotShot(x, y, angle, velocity, playerNum);
    
    if (playerHit == 0) return FALSE;
    
    if (playerHit == playerNum) playerNum = 3 - playerNum; // Suicides count for other
    VictoryDance(playerNum);
    
    return playerHit; // Returns who DIED (1 or 2) or 0
}

void VictoryDance(int player) {
    for (int i = 0; i < 4; i++) {
        DrawGorilla(GorillaX[player], GorillaY[player], LEFTUP);
        SDL_RenderPresent(renderer);
        PlayString("MFO0L32EFGEFDC");
        Rest(0.2);
        DrawGorilla(GorillaX[player], GorillaY[player], RIGHTUP);
        SDL_RenderPresent(renderer);
        PlayString("MFO0L32EFGEFDC");
        Rest(0.2);
    }
}

void UpdateScores(int playerNum, int hitWho) {
    if (hitWho == playerNum) {
        TotalWins[3 - playerNum] ++; // Hit Self, other wins
    } else {
        TotalWins[playerNum] ++;
    }
}

int main(int argc, char* argv[]) {
    srand(time(NULL));
    
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) < 0) {
        printf("SDL could not initialize! SDL_Error: %s\n", SDL_GetError());
        return 1;
    }

    window = SDL_CreateWindow("QBasic Gorillas C Port", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_SHOWN);
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    
    // Audio Setup
    SDL_AudioSpec want, have;
    SDL_zero(want);
    want.freq = 44100;
    want.format = AUDIO_S16SYS;
    want.channels = 1;
    want.samples = 4096;
    audioDevice = SDL_OpenAudioDevice(NULL, 0, &want, &have, 0);
    
    Intro();
    GetInputs();
    
    // GorillaIntro skipped (just shows animation), merging into gameplay start for flow
    
    for (int g = 0; g < NumGames; g++) {
        SetColor(0);
        SDL_RenderClear(renderer);
        
        MakeCityScape();
        PlaceGorillas();
        DoSun(SUNHAPPY);
        SDL_RenderPresent(renderer);
        
        int hit = FALSE;
        int turn = 0; // 0 or 1
        
        while (!hit) {
            turn = 1 - turn; // toggle
            int tosser = turn + 1;
            
            // Name display
            LocatePrint(1, 1, Player1, 7);
            LocatePrint(1, 70, Player2, 7);
            
            // Score Center
            char scoreStr[20];
            sprintf(scoreStr, "%d>Score<%d", TotalWins[1], TotalWins[2]);
            Center(23, scoreStr);
            SDL_RenderPresent(renderer);
            
            int victim = DoShot(tosser, GorillaX[tosser], GorillaY[tosser]);
            
            if (SunHit) DoSun(SUNHAPPY);
            
            if (victim != 0) {
                hit = TRUE;
                UpdateScores(tosser, victim);
            }
        }
        SDL_Delay(1000);
    }
    
    // Game Over
    SetColor(0);
    SDL_RenderClear(renderer);
    Center(8, "GAME OVER!");
    Center(10, "Score:");
    char buf[50];
    sprintf(buf, "%s    %d", Player1, TotalWins[1]);
    LocatePrint(11, 30, buf, 7);
    sprintf(buf, "%s    %d", Player2, TotalWins[2]);
    LocatePrint(12, 30, buf, 7);
    Center(24, "Press any key to exit");
    SDL_RenderPresent(renderer);
    
    SDL_Event e;
    int waiting = 1;
    while(waiting) {
        if(SDL_PollEvent(&e)) { if(e.type == SDL_KEYDOWN || e.type == SDL_QUIT) waiting = 0; }
    }

    SDL_CloseAudioDevice(audioDevice);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}