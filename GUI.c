#define _CRT_SECURE_NO_WARNINGS
#include <windows.h>
#include <string.h>
#include <stdio.h>
#include "clock.h"
#include "resource.h"
BOOL freeTextMode = FALSE;


LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg,
    WPARAM wParam, LPARAM lParam)


{
    
    BOOL partvalid;
    BOOL secondsvalid;
    BOOL durvalid;
    INT datevalid;
    char DUR[32];
     char TX[256];
  
     if (msg == WM_COMMAND && LOWORD(wParam) == 12)
     {
         //controls "free text mode" toggle
         BOOL checked = IsDlgButtonChecked(hwnd, 12)
             == BST_CHECKED;

         int controls[] = {
             2, 3, 4, 5, 6, 7, 9, 10,
             101, 102, 103, 104,
             105, 106, 107, 108
         };

         for (int i = 0; i < 16; i++)
         {
             ShowWindow(GetDlgItem(hwnd, controls[i]),
                 checked ? SW_HIDE : SW_SHOW);
         }

         ShowWindow(GetDlgItem(hwnd, 13),
             checked ? SW_SHOW : SW_HIDE);

         ShowWindow(GetDlgItem(hwnd, 14),
             checked ? SW_SHOW : SW_HIDE);

         ShowWindow(GetDlgItem(hwnd, 15),
             checked ? SW_SHOW : SW_HIDE);

         freeTextMode = checked;
         
         return 0;
     }

    if (msg == WM_COMMAND && LOWORD(wParam) == 1)
    {


        freeTextMode = IsDlgButtonChecked(hwnd, 12) == BST_CHECKED;

        GetDlgItemTextA(hwnd, 13, FREE_TEXT, sizeof(FREE_TEXT));
        _strupr_s(FREE_TEXT, sizeof(FREE_TEXT));

        //if free text mode is off
        if (!freeTextMode)
        {
        GetDlgItemTextA(hwnd, 2, PROG, sizeof(PROG));
        GetDlgItemTextA(hwnd, 3, TITLE, sizeof(TITLE));
        _strupr_s(PROG, sizeof(PROG));
        _strupr_s(TITLE, sizeof(TITLE));
        GetDlgItemTextA(hwnd, 4, DUR, sizeof(DUR));

        // validation check if duration is valid.

        DURAT.minutes = GetDlgItemInt(hwnd, 4, &durvalid, FALSE);


        if (!durvalid || DURAT.minutes < 0 || DURAT.minutes > 99)
        {
            MessageBoxA(hwnd, "Invalid duration number detected in minutes field. Please use 0-99", "Duration Error", MB_OK | MB_ICONERROR);
            return 1;
        }


        DURAT.seconds = GetDlgItemInt(hwnd, 10, &durvalid, FALSE);


        if (!durvalid || PART < 0 || PART > 99)
        {
            MessageBoxA(hwnd, "Invalid duration number detected in seconds field. Please use 0-99", "Duration Error", MB_OK | MB_ICONERROR);
            return 1;
        }

        GetDlgItemTextA(hwnd, 13, FREE_TEXT, sizeof(FREE_TEXT));


        //validation check on if part number is valid
        PART = GetDlgItemInt(hwnd, 5, &partvalid, FALSE);

        seconds = GetDlgItemInt(hwnd, 11, &secondsvalid, FALSE);

        if (!partvalid || PART <= 0 || PART > 99)
        {
            MessageBoxA(hwnd, "Invalid part number detected. Please use 1-99", "Part Error", MB_OK | MB_ICONERROR);
            return 1;
        }


        OFPART = GetDlgItemInt(hwnd, 9, &partvalid, FALSE);

        if (!partvalid || OFPART <= 0 || OFPART > 99)
        {
            MessageBoxA(hwnd, "Invalid part number detected. Please use 1-99", "Part Error", MB_OK | MB_ICONERROR);
            return 1;
        }


        if (PART > OFPART)
        {
            MessageBoxA(hwnd, "Invalid part number detected. Part number cannot be greater then total", "Part Error", MB_OK | MB_ICONERROR);
            return 1;
        }

        //Gets date and checks valid
        GetDlgItemTextA(hwnd, 6, TX, sizeof(TX));
        datevalid = (sscanf_s(TX, "%d/%d/%d", &TXDATE.day, &TXDATE.month, &TXDATE.year) == 3);
        if (!datevalid)
        {
            MessageBoxA(hwnd, "TX date not valid", "Date Error", MB_OK | MB_ICONERROR);
            return 1;
        }

        if (TXDATE.day > 31 || TXDATE.day <= 0)
        {
            MessageBoxA(hwnd, "TX date not valid, day is outside expected range", "Date Error", MB_OK | MB_ICONERROR);
            return 1;
        }

        if (TXDATE.month > 12 || TXDATE.month <= 0)
        {
            MessageBoxA(hwnd, "TX date not valid, month is outside expected range", "Date Error", MB_OK | MB_ICONERROR);
            return 1;
        }

        if (TXDATE.year > 9999 || TXDATE.year <= 0000)
        {
            MessageBoxA(hwnd, "TX date not valid, year is outside expected range", "Date Error", MB_OK | MB_ICONERROR);
            return 1;
        }

        if (TXDATE.year < 1927)
        {
            MessageBoxA(hwnd, "TX date not valid, year predates television as a medium!", "Logie Baird Error", MB_OK | MB_ICONERROR);
            return 1;
        }


       
        VT = GetDlgItemInt(hwnd, 7, NULL, FALSE);
        }
        GetDlgItemTextA(hwnd, 8, STUDIO, sizeof(STUDIO));
        _strupr_s(STUDIO, sizeof(STUDIO));


        if (freeTextMode)
        {
            GetDlgItemTextA(hwnd, 14, fileName, sizeof(fileName));
        }
        else
        {
            sprintf_s(fileName, sizeof(fileName),
                "%s %s %d-%d-%d %d of %d VT%d",
                PROG, TITLE, TXDATE.day, TXDATE.month,
                TXDATE.year, PART, OFPART, VT);
        }

        for (int i = 0; fileName[i] != '\0'; i++)
        {
            if (strchr("\\/:*?\"<>|&%!^()", fileName[i]) != NULL)
                fileName[i] = '-';
        }
        seconds = GetDlgItemInt(hwnd, 11, &secondsvalid, FALSE);
        make_Clock();
        return 0;

    }
    

    if (msg == WM_CTLCOLORSTATIC)
    {
        SetBkMode((HDC)wParam, TRANSPARENT);
        return (LRESULT)GetClassLongPtrA(hwnd, GCLP_HBRBACKGROUND);
    }



    if (msg == WM_DESTROY)
    {
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcA(hwnd, msg, wParam, lParam);
    

}

int WINAPI WinMain(HINSTANCE hInstance,
    HINSTANCE hPrevInstance,
    LPSTR lpCmdLine,
    int nCmdShow)
{


    WNDCLASSA wc = { 0 };

    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = "MainWindow";
    wc.hbrBackground = GetSysColorBrush(COLOR_BTNFACE);
    wc.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_ICON1));

    RegisterClassA(&wc);

    HWND hwnd = CreateWindowExA(
        0,
        "MainWindow",
        "VT Clock Generator",
        WS_OVERLAPPEDWINDOW,
        100, 100,
        460, 480,
        NULL, NULL, hInstance, NULL
    );

    if (hwnd == NULL)
        return 1;

    HWND Freetextbox = CreateWindowA(
        "BUTTON", "Free Text Mode",
        WS_CHILD | WS_VISIBLE | BS_AUTOCHECKBOX,
        20, 370, 150, 25,
        hwnd, (HMENU)12, hInstance, NULL
    );



    HWND filename = CreateWindowA(
        "EDIT", "",
        WS_CHILD | WS_BORDER | ES_AUTOHSCROLL,
        140, 245, 280, 25,
        hwnd, (HMENU)14, hInstance, NULL
    );

    CreateWindowA(
        "EDIT", "",
        WS_CHILD | WS_BORDER | ES_MULTILINE |
        ES_AUTOVSCROLL | ES_WANTRETURN | WS_VSCROLL,
        20, 70, 400, 155,
        hwnd, (HMENU)13, hInstance, NULL
    );


    HWND textboxProg = CreateWindowA(
        "EDIT", "",
        WS_CHILD | WS_VISIBLE | WS_BORDER | ES_AUTOHSCROLL,
        140, 70, 280, 25,
        hwnd, (HMENU)2, hInstance, NULL
    );

    SendMessage(GetDlgItem(hwnd, 2), EM_SETLIMITTEXT, 40, 0);

    HWND textboxTit = CreateWindowA(
        "EDIT", "",
        WS_CHILD | WS_VISIBLE | WS_BORDER | ES_AUTOHSCROLL,
        140, 100, 280, 25,
        hwnd, (HMENU)3, hInstance, NULL
    );

    SendMessage(GetDlgItem(hwnd, 3), EM_SETLIMITTEXT, 35, 0);

    HWND textboxDur = CreateWindowA(
        "EDIT", "MM",
        WS_CHILD | WS_VISIBLE | WS_BORDER | ES_AUTOHSCROLL,
        140, 130, 33, 25,
        hwnd, (HMENU)4, hInstance, NULL
    );

    SendMessage(GetDlgItem(hwnd, 4), EM_SETLIMITTEXT, 2, 0);

    HWND textboxDurS = CreateWindowA(
        "EDIT", "SS",
        WS_CHILD | WS_VISIBLE | WS_BORDER | ES_AUTOHSCROLL,
        185, 130, 33, 25,
        hwnd, (HMENU)10, hInstance, NULL
    );

    SendMessage(GetDlgItem(hwnd, 10), EM_SETLIMITTEXT, 2, 0);

    HWND textboxPar = CreateWindowA(
        "EDIT", "00",
        WS_CHILD | WS_VISIBLE | WS_BORDER | ES_NUMBER,
        140, 160, 27, 22,
        hwnd, (HMENU)5, hInstance, NULL
    );

    HWND textboxOFPar = CreateWindowA(
        "EDIT", "00",
        WS_CHILD | WS_VISIBLE | WS_BORDER | ES_NUMBER,
        190, 160, 27, 22,
        hwnd, (HMENU)9, hInstance, NULL
    );

    SendMessage(GetDlgItem(hwnd, 5), EM_SETLIMITTEXT, 2, 0);


    HWND textboxTX = CreateWindowA(
        "EDIT", "",
        WS_CHILD | WS_VISIBLE | WS_BORDER | ES_AUTOHSCROLL,
        140, 220, 280, 25,
        hwnd, (HMENU)6, hInstance, NULL
    );

    SendMessage(GetDlgItem(hwnd, 6), EM_SETLIMITTEXT, 10, 0);

    HWND textboxVTR = CreateWindowA(
        "EDIT", "",
        WS_CHILD | WS_VISIBLE | WS_BORDER | ES_NUMBER,
        140, 250, 280, 25,
        hwnd, (HMENU)7, hInstance, NULL
    );

    SendMessage(GetDlgItem(hwnd, 7), EM_SETLIMITTEXT, 12 , 0);

    HWND textboxSTU = CreateWindowA(
        "EDIT", "",
        WS_CHILD | WS_VISIBLE | WS_BORDER | ES_AUTOHSCROLL,
        140, 280, 280, 25,
        hwnd, (HMENU)8, hInstance, NULL
    );

    SendMessage(GetDlgItem(hwnd, 11), EM_SETLIMITTEXT, 12, 0);

    HWND textboxSec = CreateWindowA(
        "EDIT", "30",
        WS_CHILD | WS_VISIBLE | WS_BORDER | ES_AUTOHSCROLL,
        140, 325, 280, 25,
        hwnd, (HMENU)11, hInstance, NULL
    );


    HFONT titleFont = CreateFontA(
        -28,             // Font size (pixels)
        0, 0, 0,
        FW_BOLD,         // Weight
        TRUE,           // Italic
        FALSE,           // Underline
        FALSE,           // Strikeout
        DEFAULT_CHARSET,
        0, 0, 0, 0,
        "Ariel Black"         // Typeface
    );

    HWND title = CreateWindowA(
        "STATIC", "VT Clock Generator",
        WS_CHILD | WS_VISIBLE,
        20, 20, 400, 40,
        hwnd, NULL, hInstance, NULL
    );

    SendMessageA(title, WM_SETFONT, (WPARAM)titleFont, TRUE);

    CreateWindowA(
        "BUTTON", "Generate Clock",
        WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
        150, 390, 150, 35,
        hwnd, (HMENU)1, hInstance, NULL
    );

    ShowWindow(hwnd, nCmdShow);
    MSG msg = { 0 };

    CreateWindowA(

        "STATIC", "Programme Title:",
        WS_CHILD | WS_VISIBLE,
        20, 75, 115, 25,
        hwnd, 101, hInstance, NULL

    );

    CreateWindowA(

        "STATIC", "Episode Title:",
        WS_CHILD | WS_VISIBLE,
        20, 100, 115, 25,
        hwnd, 102, hInstance, NULL

    );

    CreateWindowA(

        "STATIC", "Duration (MM:SS):",
        WS_CHILD | WS_VISIBLE,
        20, 125, 115, 45,
        hwnd, 103, hInstance, NULL

    );

    CreateWindowA(

        "STATIC", "Part (x of y):",
        WS_CHILD | WS_VISIBLE,
        20, 165, 115, 25,
        hwnd, 104, hInstance, NULL

    );

    CreateWindowA(

        "STATIC", "of",
        WS_CHILD | WS_VISIBLE,
        170, 162, 20, 20,
        hwnd, 105, hInstance, NULL

    );


    CreateWindowA(

        "STATIC", ":",
        WS_CHILD | WS_VISIBLE,
        175, 132, 5, 20,
        hwnd, 106, hInstance, NULL

    );

    CreateWindowA(

        "STATIC", "Transmission date (DD/MM/YYYY):",
        WS_CHILD | WS_VISIBLE,
        20, 190, 115, 60,
        hwnd, 107, hInstance, NULL

    );

    CreateWindowA(

        "STATIC", "Tape No:",
        WS_CHILD | WS_VISIBLE,
        20, 250, 115, 60,
        hwnd, 108, hInstance, NULL

    );

    CreateWindowA(

        "STATIC", "Filename:",
        WS_CHILD,
        20, 250, 115, 60,
        hwnd, 15, hInstance, NULL

    );

    CreateWindowA(

        "STATIC", "Studio:",
        WS_CHILD | WS_VISIBLE,
        20, 285, 115, 60,
        hwnd, NULL, hInstance, NULL

    );

    CreateWindowA(

        "STATIC", "Countdown from:",
        WS_CHILD | WS_VISIBLE,
        20, 315, 115, 35,
        hwnd, NULL, hInstance, NULL

    );


    while (GetMessageA(&msg, NULL, 0, 0) > 0)
    {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }

    return 0;
}