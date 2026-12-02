#include <stdio.h>
#include "log.h"

FILE *logFile = NULL;

void openLog(void)
{
    logFile = fopen("game_log.txt", "a");
    writeLog("---- New game started ----");
}

void writeLog(char *text)
{
    if (logFile != NULL) {
        fprintf(logFile, "%s\n", text);
        fflush(logFile);
    }
}

void closeLog(void)
{
    if (logFile != NULL) {
        fclose(logFile);
        logFile = NULL;
    }
}

