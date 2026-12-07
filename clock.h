#include <windows.h>

extern char PROG[100];
extern char TITLE[100];
typedef struct {
    int minutes;
    int seconds;
} TIME;
extern TIME DURAT;
typedef struct {
    int day;
    int month;
    int year;
} TX_DATE;
extern TX_DATE TXDATE;
extern int PART;
extern int OFPART;
extern int VT;
extern char STUDIO[100];
extern char fileName[120];
extern BOOL freeTextMode;
extern int seconds;
extern char FREE_TEXT[1024];