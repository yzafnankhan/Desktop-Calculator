#include "raylib.h"
#include <cmath>
#include <cstdio>
#include <string>
using namespace std;

string fmt(double v) {
    if (isnan(v) || isinf(v)) return "Error";
    char b[32]; snprintf(b, 32, "%.6g", v);
    return b;
}

double calc(double a, double b, char op) {
    if (op == '+') return a + b;
    if (op == '-') return a - b;
    if (op == '*') return a * b;
    return (b == 0) ? NAN : a / b;
}

int main() {
    const int WIN_W = 480;
    const int WIN_H = 680;
    InitWindow(WIN_W, WIN_H, "Calculator");
    SetTargetFPS(60);

    const int NUM_KEYS = 24;
    const char* keys[NUM_KEYS] = {
        "C",    "sqrt", "sin",  "tan",
        "log",  "SHF",  "/",    "*",
        "-",    "7",    "8",    "9",
        "+",    "4",    "5",    "6",
        "=",    "1",    "2",    "3",
        "0",    ".",    "cube", ""
    };

    const float MARGIN = 18.0f;
    const float DISP_H = 102.0f;
    const float GRID_TOP = MARGIN + DISP_H + 18.0f;
    const float GAP_X = 12.0f;
    const float GAP_Y = 10.0f;
    const float BTN_W = (WIN_W - MARGIN * 2 - GAP_X * 3) / 4.0f;
    const float BTN_H = (WIN_H - GRID_TOP - MARGIN - GAP_Y * 5) / 6.0f;

    string scr = "0";
    double a = 0; char op = 0;
    bool hasB = false, done = false, shift = false;

    while (!WindowShouldClose()) {
        Vector2 m = GetMousePosition();
        bool click = IsMouseButtonPressed(MOUSE_LEFT_BUTTON);

        for (int i = 0; i < NUM_KEYS; i++) {
            Rectangle r = {
                MARGIN + (i % 4) * (BTN_W + GAP_X),
                GRID_TOP + (i / 4) * (BTN_H + GAP_Y),
                BTN_W,
                BTN_H
            };
            if (!(click && CheckCollisionPointRec(m, r))) continue;
            string k = keys[i];
            if (k.empty()) continue;

            if (k == "SHF") { shift = !shift; continue; }
            if (k.size() == 1 && isdigit(k[0])) {
                scr = (done || scr == "0" || scr == "Error") ? k : scr + k;
                if (op) hasB = true;
                done = false;
            } else if (k == ".") {
                if (done || scr == "Error") {
                    scr = "0.";
                    done = false;
                } else {
                    size_t pos = op ? scr.rfind(op) : string::npos;
                    string cur = (pos == string::npos) ? scr : scr.substr(pos + 1);
                    if (cur.empty()) {
                        scr += "0.";
                        if (op) hasB = true;
                    } else if (cur.find('.') == string::npos) {
                        scr += ".";
                        if (op) hasB = true;
                    }
                }
            } else if (k == "C") {
                scr = "0"; a = op = 0; hasB = done = shift = false;
            } else if (k == "+" || k == "-" || k == "*" || k == "/") {
                if (scr == "Error") scr = "0";
                if (!op) { a = stod(scr); op = k[0]; scr += op; hasB = false; }
                else if (hasB) {
                    a = calc(a, stod(scr.substr(scr.rfind(op) + 1)), op);
                    op = k[0]; scr = fmt(a) + op; hasB = false;
                } else { op = k[0]; scr.back() = op; }
                done = false;
            } else if (k == "sqrt" || k == "cube" || k == "sin" || k == "tan" || k == "log") {
                double x = stod(scr), res = NAN;
                if (k == "sqrt") res = shift ? x * x : (x < 0 ? NAN : sqrt(x));
                if (k == "cube") res = shift ? cbrt(x) : x * x * x;
                if (k == "sin")  res = shift ? cos(x) : sin(x);
                if (k == "tan")  res = shift ? atan(x) : tan(x);
                if (k == "log")  res = shift ? pow(10.0, x) : (x <= 0 ? NAN : log10(x));
                scr = fmt(res); a = op = 0; hasB = false; done = true; shift = false;
            } else if (k == "=") {
                if (op && hasB) scr = fmt(calc(a, stod(scr.substr(scr.rfind(op) + 1)), op));
                a = op = 0; hasB = false; done = true;
            }
        }

        BeginDrawing();
        ClearBackground(WHITE);
        DrawRectangle((int)MARGIN, (int)MARGIN, WIN_W - (int)(MARGIN * 2), (int)DISP_H, LIGHTGRAY);
        DrawRectangleLines((int)MARGIN, (int)MARGIN, WIN_W - (int)(MARGIN * 2), (int)DISP_H, BLACK);
        int dispFont = scr.size() > 14 ? 28 : 40;
        DrawText(scr.c_str(), (int)MARGIN + 14, (int)MARGIN + ((int)DISP_H - dispFont) / 2, dispFont, BLACK);

        for (int i = 0; i < NUM_KEYS; i++) {
            Rectangle r = {
                MARGIN + (i % 4) * (BTN_W + GAP_X),
                GRID_TOP + (i / 4) * (BTN_H + GAP_Y),
                BTN_W,
                BTN_H
            };
            string lbl = keys[i];
            if (lbl.empty()) continue;
            if (shift) {
                if (lbl == "sqrt") lbl = "x^2";
                else if (lbl == "cube") lbl = "cbrt";
                else if (lbl == "sin") lbl = "cos";
                else if (lbl == "tan") lbl = "atan";
                else if (lbl == "log") lbl = "10^x";
            }
            bool active = (keys[i] == string("SHF") && shift);
            DrawRectangleRec(r, active ? DARKGRAY : (CheckCollisionPointRec(m, r) ? GRAY : LIGHTGRAY));
            DrawRectangleLinesEx(r, 1, BLACK);
            int lblFont = lbl.size() > 3 ? 20 : 24;
            DrawText(lbl.c_str(), (int)r.x + 14, (int)r.y + ((int)BTN_H - lblFont) / 2, lblFont, active ? WHITE : BLACK);
        }
        EndDrawing();
    }
    CloseWindow();
}
