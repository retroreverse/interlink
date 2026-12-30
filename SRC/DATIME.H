/***************************************************************************
 *                                                                         *
 *   DATIME.H                                                              *
 *                                                                         *
 *   Dates and times in DOS packed format (DATIME.C).                      *
 *                                                                         *
 ***************************************************************************/

#ifndef __DATIME_H
#define __DATIME_H

char *curtime(int format);
char *curdate(int format);
char *curday(int format);
char *timestr(int format,unsigned tim);
char *datestr(int format,unsigned dat);
char *daystr(int format,unsigned dat);
int weekday(unsigned dat);
unsigned dosdate(void);
unsigned dostime(void);
int packdate(char *text);
int packtime(char *text);
int daynum(unsigned dat);
int daydate(int days);
int valdate(char *text);
int monthlen(int month,int year);
int isleap(int year);
void upper(char *text);
char *tmpbuf(void);

#endif
