#define _CRT_SECURE_NO_WARNINGS
#include "clock.h"
#include <stdio.h>
#include <stdlib.h>
#define ALLEGRO_NO_MAGIC_MAIN
#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_ttf.h>
#define _USE_MATH_DEFINES
#include <math.h>
#include <windows.h>
#include <string.h>

char PROG[100]= " ";
char TITLE[100] = " ";
TIME DURAT = { 0,0 };
TX_DATE TXDATE = { 0,0,0 };
int PART = 0;
int OFPART = 0;
int VT = 0;
char STUDIO[100] = " ";
char fileName[120] = "Clock";
int seconds;
char FREE_TEXT[1024] = "";

void write_frame(ALLEGRO_DISPLAY* display, FILE* video) {
    ALLEGRO_LOCKED_REGION* frame = al_lock_bitmap(
        al_get_backbuffer(display),
        ALLEGRO_PIXEL_FORMAT_ABGR_8888_LE,
        ALLEGRO_LOCK_READONLY
    );

    if (frame != NULL)
    {
        for (int i = 0; i < 25; i++)
        {
            fwrite(frame->data, 1, 640 * 480 * 4, video);
        }

        al_unlock_bitmap(al_get_backbuffer(display));
    }
}
int make_Clock(void)
{

    

    al_init_primitives_addon();
    
    if (!al_init())
        return 1;
   
    al_init_font_addon();
    al_init_ttf_addon();
    ALLEGRO_FONT* sta_font = al_load_ttf_font("VCR_OSD_MONO_1.001.ttf", 28, 0);
    ALLEGRO_FONT* font2 = al_load_ttf_font("VCR_OSD_MONO_1.001.ttf", 19, 0);
    ALLEGRO_FONT* clockfont = al_load_ttf_font("VCR_OSD_MONO_1.001.ttf", 23, 0);
    ALLEGRO_FONT* clockfontn = al_load_ttf_font("VCR_OSD_MONO_1.001.ttf", 20, 0);
 

    ALLEGRO_DISPLAY* display = al_create_display(640, 480);
    if (display == NULL)
        return 1;


    //40 - IDENT arc
    al_draw_arc(220, 270, 150, ALLEGRO_PI / 6, 2 * ALLEGRO_PI / 3,
        al_map_rgb(255, 255, 255), 10.0);


    // IDENT - FADE arc
    al_draw_arc(220, 270, 150, ALLEGRO_PI, ALLEGRO_PI / 2,
        al_map_rgb(255, 255, 255), 10.0);




     //hub:
     al_draw_circle(220, 270, 50,
         al_map_rgb(255, 255, 255), 2);


    // 40 - IDENT ticks
    for (int degrees = 30; degrees <= 150; degrees += 30)
    {
    float angle = degrees * ALLEGRO_PI / 180.0f;
    float x1 = 220 + 125 * cosf(angle);
    float y1 = 270 + 125 * sinf(angle);
    float x2 = 220 + 150 * cosf(angle);
    float y2 = 270 + 150 * sinf(angle);
    al_draw_line(x1, y1, x2, y2,
        al_map_rgb(255, 255, 255), 2);
    }
    


    
    //Ident ticks
    for (float degrees = 150; degrees <= 174; degrees += 6)
    {
        float angle = degrees * ALLEGRO_PI / 180.0f;
        float x1 = 220 + 140 * cosf(angle);
        float y1 = 270 + 140 * sinf(angle);
        float x2 = 220 + 160 * cosf(angle);
        float y2 = 270 + 160 * sinf(angle);
        al_draw_line(x1, y1, x2, y2,
            al_map_rgb(255, 255, 255), 2);
    }

    
    
    // 10 - fade, 5 second ticks
     for (int degrees = 180; degrees <= 270; degrees += 30)
    {
        float angle = degrees * ALLEGRO_PI / 180.0f;
        float x1 = 220 + 125 * cosf(angle);
        float y1 = 270 + 125 * sinf(angle);
        float x2 = 220 + 150 * cosf(angle);
        float y2 = 270 + 150 * sinf(angle);
        al_draw_line(x1, y1, x2, y2,
            al_map_rgb(255, 255, 255), 2);
    }
    
    // 10 - fade, 1 second ticks
    for (int degrees = 180; degrees <= 270; degrees += 6)
    {
        float angle = degrees * ALLEGRO_PI / 180.0f;
        float x1 = 220 + 135 * cosf(angle);
        float y1 = 270 + 135 * sinf(angle);
        float x2 = 220 + 150 * cosf(angle);
        float y2 = 270 + 150 * sinf(angle);
        al_draw_line(x1, y1, x2, y2,
            al_map_rgb(255, 255, 255), 1);
    }

    ALLEGRO_ALIGN_CENTRE,

        al_draw_text(sta_font, al_map_rgb(255, 255, 255),
            500, 400, ALLEGRO_ALIGN_CENTRE, STUDIO);



    al_draw_text(clockfontn, al_map_rgb(255, 255, 255),
    360, 350, 0, "40");

    al_draw_text(clockfontn, al_map_rgb(255, 255, 255),
        210, 435, 0, "30");

    al_draw_text(clockfontn, al_map_rgb(255, 255, 255),
        52, 180, 0, "10");


    al_draw_text(clockfontn, al_map_rgb(255, 255, 255),
        134, 110, 0, "5");

    al_draw_text(clockfont, al_map_rgb(255, 255, 255),
        160, 90, 0, "FADE");

    al_draw_multiline_text(
        clockfont,
        al_map_rgb(255, 255, 255),
        45, 265,
        1, 20,
        0,
        "I\n"
        "D\n"
        "E\n"
        "N\n"
        "T\n"
    );

 

    
    if (freeTextMode == TRUE)
    {
        al_draw_multiline_text(
            font2,
            al_map_rgb(255, 255, 255),
            440, 20,
            340, 28,
            ALLEGRO_ALIGN_CENTRE,
            FREE_TEXT
        );
    }
    else
    {

        al_draw_multiline_textf(
            font2,
            al_map_rgb(255, 255, 255),
            270, 20,
            340, 28,
            0,
            "-------------------------------\n"
            "PROG: %s \n"
            "TITLE: %s \n"
            "DURATION: %02d'%02d\"\n"
            "PART: %i OF %i\n"
            "TX: %02d-%02d-%04d\n"
            "VT: %04d\n"
            "-------------------------------\n",
            PROG,
            TITLE,
            DURAT.minutes,
            DURAT.seconds,
            PART,
            OFPART,
            TXDATE.day,
            TXDATE.month,
            TXDATE.year,
            VT


        );
    }
    char command[1024];


    //exports clock to video
    sprintf_s(command, sizeof(command),
        "ffmpeg -y -f rawvideo -pixel_format rgba "
        "-video_size 640x480 -framerate 25 -i pipe:0 "
        "-f lavfi -i sine=frequency=1000:duration=0.04:sample_rate=48000 "
        "-af adelay=%d,apad=whole_dur=%d "
        "-c:v libx264 -pix_fmt yuv420p "
        "-c:a aac \"%s.mp4\" 2>ffmpeg-log.txt",
        (seconds - 10) * 1000, seconds, fileName);


        FILE* video = _popen(command, "wb");

    double angle = 270 - (seconds * 6);
    for (; seconds >= 2; seconds--)
    {


        double radians = angle * M_PI / 180.0;


        int x1, y1, x2, y2;

        x1 = ((cos(radians) * 50) + 220);
        x2 = ((cos(radians) * 121) + 220);
        y1 = ((sin(radians) * 50) + 270);
        y2 = ((sin(radians) * 121) + 270);

        //draws second hand
        al_draw_line(x1, y1, x2, y2,
            al_map_rgb(255, 255, 255), 2);

            
        if (seconds == 10)
        {
            Beep(1000, 40);
            write_frame(display, video);
            al_flip_display();
            al_rest(0.96);

        }

        else if (seconds == 2) {
            al_clear_to_color(al_map_rgb(0, 0, 0));
            for (int i = 0; i < 2; i++)
            {
                write_frame(display, video);
            }
            al_flip_display();
            al_rest(2);
            break;
        }
       
        else {
            write_frame(display, video);
            al_flip_display();
            al_rest(1);
        }
        //erases second hand
        al_draw_line(x1, y1, x2, y2,
            al_map_rgb(0, 0, 0), 2);
        //hub:
        al_draw_circle(220, 270, 50,
            al_map_rgb(255, 255, 255), 2);
 
        angle += 6;


    }

    

    if (video != NULL)
        _pclose(video);
    al_destroy_display(display);
    return 0;




}