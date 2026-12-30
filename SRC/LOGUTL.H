/***************************************************************************
 *                                                                         *
 *   LOGUTL.H                                                              *
 *                                                                         *
 *   Logicom module utilities (LOGUTL.C).                                  *
 *                                                                         *
 ***************************************************************************/

#ifndef __LOGUTL_H
#define __LOGUTL_H

#include "stdarg.h"

extern char ilvers[];              /* version of the module                */
extern int ilstt;                  /* state (module number) of the module  */
extern int demo;                   /* demo version?                        */
extern int actver;                 /* version that was activated           */

FILE *oldact(char *name,int msgnum);
FILE *newact(char *name,int *msgnums);
char *vername(void);
void shobnr(void);
char prvchr(char *start);
int rndint(int low,int high);
long rndrng(long low,long high);
long rndlng(long range);
unsigned long rorlng(unsigned long value,int count);
unsigned long rollng(unsigned long value,int count);
unsigned rorint(unsigned value,int count);
unsigned rolint(unsigned value,int count);
char rorchr(char value,int count);
char rolchr(char value,int count);
char *spaces(int count);
char *nuls(unsigned count);
void prfs(char *fmt,...);
void prfm(int msgnum,...);
void vprf(char *fmt,va_list args);
void vprfm(int msgnum,va_list args);
char *strf(char *fmt,...);
char *vstrf(char *fmt,va_list args);
char *center(int width,char *text);
void prompt(int msgnum,...);
void fatal(char *fmt,...);
void rstnbk(void);
FILE *opnfil(char *name);
int shofil(FILE **fp);
void clsfil(FILE **fp);
int rdline(char *line,int size,FILE *fp);
void chkact(void);
long lpow(int base,int power);
int lsqrt(long value);
int isdemo(int unum);
void strupp(char *text);
char nomore(void);
char nxtchr(void);
int cncsam(char *text);
int cncpfx(char *text);
char *cncsep(char *text);
char *cncusr(int (*lookup)(char *name),int *found);
char *peekwd(void);
char *cncwds(void);
int absnth(char *recptr,int count,int keynum);
char *mmss(unsigned long seconds);
int fndusr(int exact,char *userid,int invis);
int usrhere(int unum,int invis);
void setoth(int unum);
char *whrusr(int unum);
void sqzinp(void);
void debug(char *fmt,...);
unsigned long shstxt(int length,char *text);

void shomnu(int msgnum);           /* (LOGIL.C) prompt with a menu         */

#endif
