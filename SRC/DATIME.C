/***************************************************************************
 *                                                                         *
 *   DATIME.C                                                              *
 *                                                                         *
 *   Dates and times in DOS packed format: display, parsing, arithmetic.   *
 *                                                                         *
 ***************************************************************************/

#include "gcomm.h"
#include "datime.h"

#define HOUR(tim)    (((tim)>>11)&0x1F)
#define MINUTE(tim)  (((tim)>>5)&0x3F)
#define SECOND(tim)  ((tim)&0x1F)
#define YEAR(dat)    (((dat)>>9)&0x7F)
#define MONTH(dat)   (((dat)>>5)&0x0F)
#define DAY(dat)     ((dat)&0x1F)

#define NTMPBF       10            /* results that stay valid at a time    */
#define TMPSIZ       20            /* longest date or time text            */

static int daybef[14]={            /* days before each month, from 1       */
     0,0,31,59,90,120,151,181,212,243,273,304,334,365
};

char *
curtime(                           /* the time now, as text                */
int format)
{
     return(timestr(format,dostime()));
}

char *
curdate(                           /* the date today, as text              */
int format)
{
     return(datestr(format,dosdate()));
}

char *
curday(                            /* the day of the week today, as text   */
int format)
{
     return(daystr(format,dosdate()));
}

char *
timestr(                           /* a packed time, as text               */
int format,
unsigned tim)
{
     char *buf;
     int hour,minute,second,pm;

     buf=tmpbuf();
     pm=0;
     if ((hour=HOUR(tim)) >= 12) {
          pm=1;
          if (format != 0 && format != 10) {
               if ((hour%=12) == 0) {
                    hour=12;
               }
          }
     }
     minute=MINUTE(tim);
     second=SECOND(tim);
     sprintf(buf,format >= 10 ? "%02d:%02d" : "%02d:%02d:%02d",hour,minute,second);
     switch (format) {
     case 2:
     case 3:
     case 6:
     case 7:
     case 12:
     case 13:
     case 16:
     case 17:
          strcat(buf," ");
     }
     switch (format) {
     case 0:
     case 1:
     case 10:
     case 11:
          break;
     default:
          strcat(buf,pm ? "p" : "a");
          if (format%2) {
               strcat(buf,"m");
          }
     }
     if ((format >= 2 && format <= 5) || (format >= 12 && format <= 15)) {
          upper(buf);
     }
     return(buf);
}

char *
datestr(                           /* a packed date, as text               */
int format,
unsigned dat)
{
     static char monthbuf[10];
     static char yearbuf[5];
     static char *months[12]={
          "January","February","March","April","May","June","July","August",
          "September","October","November","December"
     };
     int month,day,year;
     char *buf,sep;

     buf=tmpbuf();
     if ((month=MONTH(dat)) <= 0) {
          month=1;
     }
     if ((day=DAY(dat)) <= 0) {
          day=1;
     }
     year=YEAR(dat)+1980;
     sprintf(monthbuf,format > 19 ? "%s" : "%-3.3s",months[month-1]);
     sprintf(yearbuf,format > 8 ? "%04d" : "%02d",format > 8 ? year : year%100);
     if ((format > 2 && format < 6) || (format > 11 && format < 15)
      || format == 18 || format == 20) {
          upper(monthbuf);
     }
     switch (format%3) {
     case 0:
          sep=' ';
          break;
     case 1:
          sep='/';
          break;
     default:
          sep='-';
     }
     switch (format) {
     case 0:
     case 1:
     case 2:
     case 9:
     case 10:
     case 11:
          sprintf(buf,"%02d%c%02d%c%s",month,sep,day,sep,yearbuf);
          break;
     case 18:
     case 19:
     case 20:
     case 21:
          sprintf(buf,"%s %02d, %s",monthbuf,day,yearbuf);
          break;
     default:
          sprintf(buf,"%02d%c%s%c%s",day,sep,monthbuf,sep,yearbuf);
     }
     return(buf);
}

char *
daystr(                            /* the day of the week of a date        */
int format,
unsigned dat)
{
     static char *days[7]={
          "Sunday","Monday","Tuesday","Wednesday","Thursday","Friday","Saturday"
     };
     char *buf;

     buf=tmpbuf();
     sprintf(buf,"%s",days[weekday(dat)]);
     if (format%2) {
          upper(buf);
     }
     if (format == 0) {
          buf[1]='\0';
     }
     else if (format < 3) {
          buf[2]='\0';
     }
     else if (format < 5) {
          buf[3]='\0';
     }
     return(buf);
}

int
weekday(                           /* day of the week of a date, 0=Sunday  */
unsigned dat)
{
     int day;

     day=daynum(dat)%7+2;
     if (day > 6) {
          day-=7;
     }
     return(day);
}

unsigned
dosdate(void)                      /* today's date, packed                 */
{
     union REGS regs;

     regs.h.ah=0x2A;
     intdos(&regs,&regs);
     return(((regs.x.cx-1980)<<9)+(regs.h.dh<<5)+regs.h.dl);
}

unsigned
dostime(void)                      /* the time now, packed                 */
{
     union REGS regs;

     regs.h.ah=0x2C;
     intdos(&regs,&regs);
     return((regs.h.ch<<11)+(regs.h.cl<<5)+(regs.h.dh>>1));
}

int
packdate(                          /* pack a date given as text            */
char *text)
{
     int month,day,year;

     switch (sscanf(text,"%d/%d/%d",&month,&day,&year)) {
     case 2:
          year=(YEAR(dosdate())+1980)%100;
     case 3:
          return(((year+(year < 80 ? 2000 : 1900)-1980)<<9)+(month<<5)+day);
     }
     return(-1);
}

int
packtime(                          /* pack a time given as text            */
char *text)
{
     int hour,minute,second;

     switch (sscanf(text,"%d:%d:%d",&hour,&minute,&second)) {
     case 3:
          return((hour<<11)+(minute<<5)+(second>>1));
     case 2:
          return((hour<<11)+(minute<<5));
     }
     return(-1);
}

int
daynum(                            /* days from the start of 1980          */
unsigned dat)
{
     int year,month,years,days;

     year=YEAR(dat)+1980;
     years=year-1980;
     month=MONTH(dat);
     days=years*365;
     days+=(years+3)/4;
     days+=daybef[month];
     if (isleap(year) && month > 2) {
          days++;
     }
     days+=DAY(dat);
     return(days-1);
}

int
daydate(                           /* the packed date of a day number      */
int days)
{
     int year,month,length;

     for (year=1980 ; (length=isleap(year)+365) <= days ; year++) {
          days-=length;
     }
     for (month=1 ; month <= 12 ; month++) {
          if (monthlen(month,year) > days) {
               break;
          }
          days-=monthlen(month,year);
     }
     return(((year-1980)<<9)+(month<<5)+days+1);
}

int
valdate(                           /* is this text a date?                 */
char *text)
{
     int dat,month,day,year;

     if ((dat=packdate(text)) != -1) {
          month=MONTH(dat);
          day=DAY(dat);
          year=YEAR(dat)+1980;
          if (month >= 1 && month <= 12 && day >= 1
           && day <= monthlen(month,year)) {
               return(1);
          }
     }
     return(0);
}

int
monthlen(                          /* days in a month                      */
int month,
int year)
{
     int days;

     days=daybef[month+1]-daybef[month];
     if (isleap(year) && month == 2) {
          days++;
     }
     return(days);
}

int
isleap(                            /* is this a leap year?                 */
int year)
{
     return((year&3) == 0);
}

void
upper(                             /* change a string to capitals          */
char *text)
{
     while (*text != '\0') {
          *text=toupper(*text);
          text++;
     }
}

char *
tmpbuf(void)                       /* the next buffer for a result         */
{
     static char bufs[NTMPBF][TMPSIZ];
     static int which=0;

     which=(which+1)%NTMPBF;
     return(bufs[which]);
}
