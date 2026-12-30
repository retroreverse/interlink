/***************************************************************************
 *                                                                         *
 *   LOGUTL.C                                                              *
 *                                                                         *
 *   Logicom module utilities: activation, random numbers, formatted       *
 *   text, file display, command-line parsing, other users.                *
 *                                                                         *
 ***************************************************************************/

#include "gcomm.h"
#include "majorbbs.h"
#include "logutl.h"
#include "license.h"

#define ACTIVE1   1                /* activation in progress               */
#define ACTIVE2   2                /* activated                            */
#define CODLEN    8                /* length of an activation code         */
#define NVERS     3                /* versions an activation code can name */

#define NRND      55               /* size of the random number table      */
#define RNDLAG    29               /* distance of the second number        */

#define SPRSIZ    2048             /* strf() starts over after this much    */
#define FILBLK    1024             /* most to display of a file at a time  */
#define LINSIZ    256

#define SHSBLK    64               /* secure hash: bytes in a block        */
#define SHSDIG    20               /* secure hash: bytes in a digest       */

struct shsinf {                    /* secure hash in progress              */
     unsigned long digest[5];      /*   digest so far                      */
     unsigned long countlo;        /*   number of bits, low half           */
     unsigned long counthi;        /*   number of bits, high half          */
     unsigned long data[16];       /*   current block                      */
};

char *oldcod(char *text,int mult,unsigned long serial);
char *codtxt(unsigned long value);
unsigned long oldhsh(char *text);
void shsini(struct shsinf *info);
void shsupd(struct shsinf *info,int count,char *buffer);
void shstra(struct shsinf *info);
void shsfin(struct shsinf *info);
void byterv(unsigned long *buffer,int count);
unsigned long dftcod(void);
void setver(int *ver);

static int hshkey=ACTKEY;          /* key of the old hash                  */
static unsigned long prodid=ACTPROD; /* number of this product             */
static char codbuf[CODLEN+1]="";   /* activation code made by codtxt()     */
int demo=1;                        /* demo version?                        */
int actver=0;                     /* version that was activated           */
static int *active=NULL;           /* activation flags                     */
static int vers[NVERS]={           /* versions a code can activate         */
     ACTVER0,ACTVER1,ACTVER2
};
static unsigned long shsdig[5]={   /* secure hash: initial digest          */
     0x67452301L,0xEFCDAB89L,0x98BADCFEL,0x10325476L,0xC3D2E1F0L
};

char *
oldcod(                            /* old activation code of a name        */
char *text,
int mult,
unsigned long serial)
{
     int i,carry;
     unsigned long value,hash;

     value=serial;
     if (mult > 0) {
          value*=mult;
     }
     hash=oldhsh(text);
     for (i=0 ; i < CODLEN ; i++) {
          value*=(hash&15)+1;
          hash>>=4;
          carry=value>>28;
          value<<=4;
          value+=carry;
     }
     return(codtxt(value));
}

char *
codtxt(                            /* a number as an activation code       */
unsigned long value)
{
     int i;
     char c;

     setmem(codbuf,CODLEN+1,0);
     for (i=0 ; i < CODLEN ; i++) {
          switch (i) {
          case 0:
          case 5:
          case 6:
          case 7:
               c=value%CODDIV+CODBAS;
               switch (c) {
               case CODBAD2:
                    c=CODGOOD2;
                    break;
               case CODBAD1:
                    c=CODGOOD1;
               }
               codbuf[i]=c;
               break;
          default:
               codbuf[i]=value%10+'0';
          }
          value>>=4;
     }
     return(codbuf);
}

unsigned long
oldhsh(                            /* old hash of a name                   */
char *text)
{
     char *at;
     int carry;
     unsigned long hash;

     hash=(((long)hshkey<<8)<<8)+((long)hshkey<<8);
     for (at=text ; *at != '\0' && *at != HSHEND ; at++) {
          hash*=toupper(*at)+1;
          carry=hash>>28;
          hash<<=4;
          hash+=carry;
     }
     return(hash);
}

unsigned long
shstxt(                            /* secure hash of a text, first long    */
int length,
char *text)
{
     struct shsinf info;

     shsini(&info);
     shsupd(&info,length,text);
     shsfin(&info);
     return(info.digest[0]);
}

void
shsini(                            /* secure hash: begin                   */
struct shsinf *info)
{
     int i;

     for (i=0 ; i < 5 ; i++) {
          info->digest[i]=shsdig[i];
     }
     info->countlo=0L;
     info->counthi=0L;
}

void
shsupd(                            /* secure hash: more data               */
struct shsinf *info,
int count,
char *buffer)
{
     if (info->countlo+((long)count<<3) < info->countlo) {
          info->counthi++;
     }
     info->countlo+=(long)count<<3;
     info->counthi+=(long)count>>29;
     while (count >= SHSBLK) {
          memcpy(info->data,buffer,SHSBLK);
          byterv(info->data,SHSBLK);
          shstra(info);
          buffer+=SHSBLK;
          count-=SHSBLK;
     }
     memcpy(info->data,buffer,count);
}

#define SHSF1(x,y,z)  (((x)&(y))|(~(x)&(z)))
#define SHSF2(x,y,z)  ((x)^(y)^(z))
#define SHSF3(x,y,z)  (((x)&(y))|((x)&(z))|((y)&(z)))
#define ROL(n,x)   (((x)<<(n))|((x)>>(32-(n))))

void
shstra(                            /* secure hash: work on one block       */
struct shsinf *info)
{
     int i;
     unsigned long temp,a,b,c,d,e;
     unsigned long w[80];

     for (i=0 ; i < 16 ; i++) {
          w[i]=info->data[i];
     }
     for (i=16 ; i < 80 ; i++) {
          w[i]=w[i-3]^w[i-8]^w[i-14]^w[i-16];
     }
     a=info->digest[0];
     b=info->digest[1];
     c=info->digest[2];
     d=info->digest[3];
     e=info->digest[4];
     for (i=0 ; i < 80 ; i++) {
          if (i < 20) {
               temp=ROL(5,a)+SHSF1(b,c,d)+e+w[i]+0x5A827999L;
          }
          else if (i < 40) {
               temp=ROL(5,a)+SHSF2(b,c,d)+e+w[i]+0x6ED9EBA1L;
          }
          else if (i < 60) {
               temp=ROL(5,a)+SHSF3(b,c,d)+e+w[i]+0x8F1BBCDCL;
          }
          else {
               temp=ROL(5,a)+SHSF2(b,c,d)+e+w[i]+0xCA62C1D6L;
          }
          e=d;
          d=c;
          c=ROL(30,b);
          b=a;
          a=temp;
     }
     info->digest[0]+=a;
     info->digest[1]+=b;
     info->digest[2]+=c;
     info->digest[3]+=d;
     info->digest[4]+=e;
}

void
shsfin(                            /* secure hash: finish                  */
struct shsinf *info)
{
     int count;
     unsigned long lowbits,hibits;

     lowbits=info->countlo;
     hibits=info->counthi;
     count=(int)((info->countlo>>3)&0x3F);
     ((char *)info->data)[count++]=0x80;
     if (count > 56) {
          setmem((char *)info->data+count,64-count,0);
          byterv(info->data,SHSBLK);
          shstra(info);
          setmem(info->data,56,0);
     }
     else {
          setmem((char *)info->data+count,56-count,0);
     }
     byterv(info->data,SHSBLK);
     info->data[14]=hibits;
     info->data[15]=lowbits;
     shstra(info);
     byterv(info->data,SHSDIG);
}

void
byterv(                            /* secure hash: reverse the byte order  */
unsigned long *buffer,
int count)
{
     int i;
     unsigned long value;

     count/=sizeof(long);
     for (i=0 ; i < count ; i++) {
          value=(buffer[i]<<16)|(buffer[i]>>16);
          buffer[i]=((value&0xFF00FF00L)>>8)|((value&0x00FF00FFL)<<8);
     }
}

char *
vername(void)                      /* version of the module, as text       */
{
     if (demo) {
          return(strf("%s-DEMO",ilvers));
     }
     else {
          return(strf("%s-%d",ilvers,actver));
     }
}

void
shobnr(void)                       /* show the module on the audit trail   */
{
     char *name,*text;

     name=module[ilstt]->descrp;
     if (demo) {
          text="CALL 1-800-764-4266 TO REGISTER";
     }
     else {
          text=strf("Copyright (c)%d Logicom, Inc.",((today()>>9)&0x7F)+1980);
     }
     usrnum=-1;
     shocst(strf("%s v%s",name,vername()),text);
}

unsigned long
dftcod(void)                       /* the serial number that needs no code */
{
     unsigned long code;

     code=0L;
     if (demo) {
          code=DFTBASE;
          if (*active&ACTIVE1) {
               code*=128;
          }
          code-=DFTLESS;
          if (!(*active&ACTIVE2)) {
               code+=128;
          }
     }
     return(code);
}

void
setver(                            /* activate a version                   */
int *ver)
{
     if (*active&ACTIVE1) {
          demo=0;
          actver=*ver;
          *active|=ACTIVE2;
     }
}

char
prvchr(                            /* take the last character from prfbuf  */
char *start)
{
     char *at,rc,c;

     rc='\0';
     if (prfptr > start) {
          at=prfptr-1;
          if (!isspace(c=*at) && *at != ':' && *at != '\b') {
               rc=c;
               *at='\0';
          }
     }
     return(rc);
}

int
rndint(                            /* random number between two others     */
int low,
int high)
{
     return((int)rndrng((long)low,(long)high));
}

long
rndrng(                            /* random long between two others       */
long low,
long high)
{
     return(rndlng(high-low)+low);
}

long
rndlng(                            /* random number from 0 to range        */
long range)
{
     static int rndset=0;          /*   table set up?                      */
     static int rndidx=0;          /*   current position                   */
     static unsigned long rndtab[NRND];
     int i;
     unsigned long value;

     if (!rndset || range < 0L) {
          rndset=1;
          rndtab[0]=(1704926131L^now())+1;
          for (i=1 ; i < NRND ; i++) {
               rndtab[i]=(rorlng(rndtab[i-1],1)^rndtab[0])+1;
          }
          range=range < 0L ? -range : range;
     }
     value=(rndtab[rndidx]^rorlng(rndtab[(rndidx+RNDLAG)%NRND],1))+1;
     rndtab[rndidx]=value;
     rndidx=(rndidx+1)%NRND;
     return(value%(range+1));
}

unsigned long
rorlng(                            /* rotate a long to the right           */
unsigned long value,
int count)
{
     int i,carry;

     for (i=0 ; i < count ; i++) {
          carry=(int)(value&1);
          value>>=1;
          if (carry) {
               value|=0x80000000L;
          }
     }
     return(value);
}

unsigned long
rollng(                            /* rotate a long to the left            */
unsigned long value,
int count)
{
     int i,carry;

     for (i=0 ; i < count ; i++) {
          carry=(value&0x80000000L) != 0L;
          value<<=1;
          if (carry) {
               value|=1;
          }
     }
     return(value);
}

unsigned
rorint(                            /* rotate an int to the right           */
unsigned value,
int count)
{
     int i,carry;

     for (i=0 ; i < count ; i++) {
          carry=value&1;
          value>>=1;
          if (carry) {
               value|=0x8000;
          }
     }
     return(value);
}

unsigned
rolint(                            /* rotate an int to the left            */
unsigned value,
int count)
{
     int i,carry;

     for (i=0 ; i < count ; i++) {
          carry=(value&0x8000) != 0;
          value<<=1;
          if (carry) {
               value|=1;
          }
     }
     return(value);
}

char
rorchr(                            /* rotate a character to the right      */
char value,
int count)
{
     int i,carry;

     for (i=0 ; i < count ; i++) {
          carry=value&1;
          value>>=1;
          if (carry) {
               value|=0x8000;      /* Original: lost, a char      */
          }
     }
     return(value);
}

char
rolchr(                            /* rotate a character to the left       */
char value,
int count)
{
     int i,carry;

     for (i=0 ; i < count ; i++) {
          carry=(char)(value&0x8000) ? 1 : 0; /* Original: always 0 */
          value<<=1;
          if (carry) {
               value|=1;
          }
     }
     return(value);
}

char *
spaces(                            /* a number of spaces                   */
int count)
{
     if (count > 0) {
          return(strf("%*s",count," "));
     }
     return("");
}

char *
nuls(                              /* a cleared buffer                     */
unsigned count)
{
     char *at,*buf;

     at=buf=strf("%*s",count > SPRSIZ ? SPRSIZ : count,"");
     while (count-- > 0) {
          *at++='\0';
     }
     return(buf);
}

void
prfs(                              /* add to the output, any length        */
char *fmt,
...)
{
     va_list args;

     va_start(args,fmt);
     vprf(fmt,args);
}

void
prfm(                              /* add a message to the output          */
int msgnum,
...)
{
     va_list args;

     va_start(args,msgnum);
     vprfm(msgnum,args);
}

void
vprf(                              /* add to the output, argument list     */
char *fmt,
va_list args)
{
     chkact();
     vsprintf(prfptr,fmt,args);
     prfptr+=strlen(prfptr);
}

void
vprfm(                             /* add a message, argument list         */
int msgnum,
va_list args)
{
     vprf(getmsg(msgnum),args);
}

char *
strf(                              /* formatted text in a passing buffer   */
char *fmt,
...)
{
     char *buf;
     va_list args;

     va_start(args,fmt);
     buf=vstrf(fmt,args);
     return(buf);
}

char *
vstrf(                             /* the same, argument list              */
char *fmt,
va_list args)
{
     static char *sprptr;          /*   next free byte                     */
     static char *sprbuf=NULL;     /*   circular buffer                    */
     static int sprlen;            /*   bytes in use                       */
     char *buf;
     int length;

     chkact();
     if (sprbuf == NULL) {
          sprbuf=alcmem(2*SPRSIZ);
          sprptr=sprbuf;
          sprlen=0;
     }
     buf=sprptr;
     length=vsprintf(sprptr,fmt,args)+1;
     sprlen+=length;
     if (sprlen > SPRSIZ) {
          sprptr=sprbuf;
          sprlen=0;
     }
     else {
          sprptr+=length;
     }
     return(buf);
}

char *
center(                            /* text centred in a width              */
int width,
char *text)
{
     if (*text != '\0') {
          return(strf("%*s%s",(width-strlen(text))/2," ",text));
     }
     return("");
}

void
prompt(                            /* show a message, then the menu prompt */
int msgnum,
...)
{
     va_list args;

     va_start(args,msgnum);
     vprfm(msgnum,args);
     cncall();
     shomnu(usrptr->substt);
}

void
fatal(                             /* stop the system with a message       */
char *fmt,
...)
{
     va_list args;

     clrprf();
     prf("%s: ",module[ilstt]->descrp);
     va_start(args,fmt);
     vprf(fmt,args);
     catastro(prfbuf);
}

void
rstnbk(void)                       /* rstrxf() without page breaks         */
{
     int saved;

     chkact();
     saved=usaptr->scnbrk;
     usaptr->scnbrk=2;
     rstrxf();
     usaptr->scnbrk=saved;
}

FILE *
oldact(                            /* old activation: open the .MCV file   */
char *name,
int msgnum)
{
     static int flags;
     static FILE *msgfil;
     char *code;
     long serial;
     int i;

     msgfil=NULL;
     active=&flags;
     *active|=ACTIVE1;
     demo=1;
     actver=0;
     clrprf();
     if ((serial=atol(bturno)) != 0L) {
          msgfil=opnmsg(strf("%s.MCV",name));
          prfmsg(msgnum);
          if (*(code=prfbuf) == '\0') {
               code=NULL;
          }
          if (code != NULL || dftcod() == serial) {
               for (i=0 ; i < NVERS ; i++) {
                    if ((code == NULL && dftcod() == serial)
                     || sameas(oldcod(name,vers[i],serial),code)) {
                         setver(&vers[i]);
                         *active&=~ACTIVE1;
                         break;
                    }
               }
          }
     }
     clrprf();
     rndlng(RNDWARM);
     return(msgfil);
}

FILE *
newact(                            /* activation: open the .MCV file       */
char *name,
int *msgnums)
{
     static char codcpy[CODLEN+1];
     static int flags;
     static FILE *msgfil;
     char *code;
     long serial;
     unsigned long hash;
     int i,j;

     active=&flags;
     *active|=ACTIVE1;
     demo=1;
     actver=0;
     clrprf();
     if ((serial=atol(bturno)) != 0L) {
          msgfil=opnmsg(strf("%s.MCV",name));
          prfmsg(msgnums[0]);
          setmem(codcpy,CODLEN+1,0);
          strncpy(codcpy,prfbuf,CODLEN);
          if (*(code=codcpy) == '\0') {
               code=NULL;
          }
          if (code != NULL || dftcod() == serial) {
               for (i=0 ; i < NVERS ; i++) {
                    clrprf();
                    prf("%s",strf("%lu",prodid));
                    prf("%s",name);
                    prf("%d",vers[i]);
                    prf("%s",strf("%08lu",serial));
                    j=0;
                    while (msgnums[++j] != 0) {
                         prfmsg(msgnums[j]);
                    }
                    strupp(prfbuf);
                    hash=shstxt(strlen(prfbuf),prfbuf);
                    if ((code == NULL && dftcod() == serial)
                     || sameas(codtxt(hash),code)) {
                         setver(&vers[i]);
                         *active&=~ACTIVE1;
                         break;
                    }
               }
          }
     }
     clrprf();
     rndlng(RNDWARM);
     return(msgfil);
}

FILE *
opnfil(                            /* open a file to display               */
char *name)
{
     FILE *fp;

     chkact();
     if ((fp=fopen(name,FOPRB)) != NULL) {
          btuinj(usrnum,CYCLE);
          cncall();
     }
     return(fp);
}

int
shofil(                            /* display the next part of a file      */
FILE **fp)
{
     int room,length;
     char line[LINSIZ];

     if ((room=btuoba(usrnum)) == outbsz-1) {
          if ((room=min(room,FILBLK)) > LINSIZ) {
               clrprf();
               do {
                    if ((length=rdline(line,LINSIZ,*fp)) == 0) {
                         break;
                    }
                    prf(line);
                    room-=length;
               } while (room > LINSIZ);
               if (*prfbuf == '\0') {
                    clsfil(fp);
                    return(0);
               }
               xlttxv(prfbuf,outbsz);
               outprf(usrnum);
          }
     }
     btuinj(usrnum,CYCLE);
     return(1);
}

void
clsfil(                            /* close a displayed file               */
FILE **fp)
{
     if (*fp != NULL) {
          fclose(*fp);
          *fp=NULL;
     }
}

int
rdline(                            /* read a line, ending in one \r        */
char *line,
int size,
FILE *fp)
{
     int c,length;

     length=0;
     while (length < size-1) {
          if ((c=fgetc(fp)) == EOF) {
               break;
          }
          if (c == '\r') {
               if ((c=fgetc(fp)) != '\n') {
                    ungetc(c,fp);
               }
               line[length++]='\r';
               break;
          }
          line[length++]=c;
     }
     line[length]='\0';
     return(length);
}

void
chkact(void)                       /* back to demo if not activated        */
{
     if (active != NULL) {
          if (*active == ACTIVE1) {
               if (demo && actver == 0) {
                    return;
               }
          }
          else if (*active == ACTIVE2) {
               return;
          }
     }
     demo=1;
}

long
lpow(                              /* repeated square of a number          */
int base,
int power)
{
     long value;

     chkact();
     value=base;
     while (--power > 0) {
          value*=value;
     }
     return(value);
}

int
lsqrt(                             /* square root                          */
long value)
{
     long root,square;

     chkact();
     if ((root=value) > 1L) {
          do {
               root/=2;
          } while (root*root > value);
          while (root < value) {
               square=root*root;
               if (square > value) {
                    root--;
                    break;
               }
               if (square == value) {
                    break;
               }
               root++;
          }
     }
     return((int)root);
}

int
isdemo(                            /* is this user limited by the demo?    */
int unum)
{
     chkact();
     return(demo && !(user[unum].flags&NOHDWE));
}

void
strupp(                            /* change a string to capitals          */
char *text)
{
     chkact();
     while (*text != '\0') {
          *text=toupper(*text);
          text++;
     }
}

char
nomore(void)                       /* end of the user's command?           */
{
     return(!nxtchr());
}

char
nxtchr(void)                       /* next character of the command        */
{
     while (isspace(*nxtcmd)) {
          nxtcmd++;
     }
     return(toupper(*nxtcmd));
}

int
cncsam(                            /* is the rest of the command this?     */
char *text)
{
     if (nxtchr() != '\0' && sameas(text,nxtcmd)) {
          cncall();
          return(1);
     }
     return(0);
}

int
cncpfx(                            /* does the command go on like this?    */
char *text)
{
     if (nxtchr() != '\0' && sameto(text,nxtcmd)) {
          nxtcmd+=strlen(text);
          return(1);
     }
     return(0);
}

char *
cncsep(                            /* the command up to a separator        */
char *text)
{
     static char sepbuf[LINSIZ];
     char *start;
     int length;

     start=nxtcmd;
     if (nxtchr() != '\0') {
          length=0;
          setmem(sepbuf,LINSIZ,0);
          do {
               if (sameto(text,nxtcmd)) {
                    while (--length >= 0) {
                         if (!isspace(sepbuf[length])) {
                              break;
                         }
                         sepbuf[length]='\0';
                    }
                    return(sepbuf);
               }
               sepbuf[length++]=*nxtcmd++;
               sepbuf[length]='\0';
          } while (*nxtcmd != '\0');
     }
     nxtcmd=start;
     return(NULL);
}

char *
cncusr(                            /* the longest user-id in the command   */
int (*lookup)(),
int *found)
{
     static char namebuf[UIDSIZ];
     char *name;
     int length,count,rc;

     count=0;
     name=NULL;
     if (nxtchr() != '\0') {
          length=0;
          while (nxtcmd[length] != '\0' && isuidc(nxtcmd[length])) {
               length++;
          }
          if (length > UIDSIZ-1) {
               length=UIDSIZ-1;
          }
          while (length > 0) {
               if (nxtcmd[length] == '\0' || nxtcmd[length] == ' ') {
                    stzcpy(namebuf,nxtcmd,length+1);
                    makhdl(namebuf);
                    if ((rc=(*lookup)(namebuf)) > 0) {
                         nxtcmd+=length;
                         count=rc;
                         name=namebuf;
                         break;
                    }
               }
               length--;
          }
     }
     if (found != NULL) {
          *found=count;
     }
     return(name);
}

char *
peekwd(void)                       /* next word, but leave it there        */
{
     char *start,*word;

     start=nxtcmd;
     word=cncwds();
     nxtcmd=start;
     return(word);
}

char *
cncwds(void)                       /* next word, number or character       */
{
     static char wordbuf[LINSIZ];
     int length;

     length=0;
     if (nxtchr() != '\0') {
          if (isalpha(*nxtcmd)) {
               do {
                    wordbuf[length++]=*nxtcmd++;
               } while (length < LINSIZ-1 && isalpha(*nxtcmd));
          }
          else if (isdigit(*nxtcmd)) {
               do {
                    wordbuf[length++]=*nxtcmd++;
               } while (length < LINSIZ-1 && isdigit(*nxtcmd));
          }
          else {
               wordbuf[length++]=*nxtcmd++;
          }
     }
     wordbuf[length]='\0';
     return(wordbuf);
}

int
absnth(                            /* read the n-th record from the start  */
char *recptr,
int count,
int keynum)
{
     if (qlobtv(keynum)) {
          do {
               gabbtv(recptr,absbtv(),keynum);
               if (--count < 0) {
                    break;
               }
          } while (qnxbtv());
          return(count < 0);
     }
     return(0);
}

char *
mmss(                              /* a time as hours and minutes          */
unsigned long seconds)
{
     unsigned long minutes;

     minutes=seconds/60;
     return(strf("%lu:%02lu",minutes/60,minutes%60));
}

int
fndusr(                            /* find a user online, by part of name  */
int exact,
char *userid,
int invis)
{
     int i,count,found;

     count=0;
     found=-1;
     for (i=0 ; i < nterms ; i++) {
          if (usrhere(i,invis)) {
               if (sameas(userid,othuap->userid)) {
                    return(1);
               }
               if (!exact && sameto(userid,othuap->userid)) {
                    if (found < 0) {
                         found=i;
                    }
                    count++;
               }
          }
     }
     if (found >= 0) {
          setoth(found);
     }
     return(count);
}

int
usrhere(                           /* is there a user on this channel?     */
int unum,
int invis)
{
     if (unum >= 0 && user[unum].class > SUPIPG && isuidc(*uacoff(unum)->userid)
      && (invis || !(user[unum].flags&INVISB))) {
          setoth(unum);
          return(1);
     }
     return(0);
}

void
setoth(                            /* set the pointers to another user     */
int unum)
{
     othusn=unum;
     othusp=&user[unum];
     othuap=uacoff(othusn);
     othexp=extoff(othusn);
}

char *
whrusr(                            /* where a user is                      */
int unum)
{
     char *name;
     struct usrmnu *menu;

     name=module[user[unum].state]->descrp;
     if (user[unum].state == 0) {
          menu=mnuoff(unum);
          if (menu->mnuttl[0] != '\0') {
               name=menu->mnuttl;
          }
          if (menu->curpag[0] != '\0') {
               name=strf("%s (%s)",name,menu->curpag);
          }
     }
     return(name);
}

void
sqzinp(void)                       /* make runs of spaces one space        */
{
     char *at;

     rstrin();
     for (at=input ; *at != '\0' ; at++) {
          while (at[0] == ' ' && at[1] == ' ') {
               movmem(at+1,at,strlen(at));
          }
     }
     parsin();
     nxtcmd=margv[0];
     rstrin();
}

void
debug(                             /* a line on the last channel           */
char *fmt,
...)
{
     char *text,*chan;
     va_list args;

     va_start(args,fmt);
     text=vstrf(fmt,args);
     if (usrnum >= 0 && usrnum < nterms) {
          chan=strf("%02X",channel[usrnum]);
     }
     else {
          chan="--";
     }
     btuxmt(nterms-1,strf("\33[0;1;31m*DEBUG* (%s): %s\r\33[0;1m",chan,text));
}
