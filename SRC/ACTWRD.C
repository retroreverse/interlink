/***************************************************************************
 *                                                                         *
 *   ACTWRD.C                                                              *
 *                                                                         *
 *   Action words, shared with the teleconference (GALACT.DAT).            *
 *                                                                         *
 ***************************************************************************/

#include "gcomm.h"
#include "majorbbs.h"
#include "logil.h"
#include "logutl.h"
#include "ilink.h"

#define TXTSIZ 300                 /* longest text of an action            */
#define BRIGHT 7                   /* colors above this one are bright     */
#define NCOLOR 8                   /* number of colors                     */
#define FORGND 30                  /* ANSI code of the first foreground    */
#define BAKGND 40                  /* ANSI code of the first background    */

#define color(c) (isdigit(c) ? (c)-'0' : toupper(c)-'A'+10)
#define bright(c) ((c) > BRIGHT ? "0;1" : "0")

char actfil[]="GALACT.DAT";        /* action file                          */
BTVFILE *actbtv=NULL;              /* action file, open                    */
struct action *actrec=NULL;        /* record of the action file            */
int actopn=0;                      /* is the action file open?             */
char *actlst=NULL;                 /* name of the list we use              */
char *actbuf=NULL;                 /* work buffer for an action's text     */

void
iniact(void)                       /* open the action file                 */
{
     FILE *fp;

     actopn=0;
     register_textvar("LOGIL_ACTWRD",actwrd);
     actlst=stgopt(ACTLNM);
     actbuf=alczer(TXTSIZ);
     actrec=(struct action *)alczer(sizeof(struct action));
     if ((fp=fopen(actfil,FOPRB)) != NULL) {
          fclose(fp);
          actbtv=opnbtv(actfil,sizeof(struct action));
          stzcpy(actrec->list,actlst,16);
          if (obtbtv(actrec,actrec,0,9) && sameas(actlst,actrec->list)) {
               actopn=1;
          }
          if (!actopn) {
               clsbtv(actbtv);
          }
     }
}

int
hdlact(void)                       /* handle an action word, if it is one  */
{
     char *start;

     start=nxtcmd;
     if (nxtchr() && fndact(cncwrd())) {
          usrinf.userid=usaptr->userid;
          usrinf.node=mynode;
          usrinf.sex=usaptr->sex;
          if (nomore() || isempt(actrec->complx)) {
               simact();
          }
          else {
               cpxact();
          }
          return(1);
     }
     nxtcmd=start;
     return(0);
}

int
fndact(char *word)                 /* look up an action word               */
{
     int found;

     if (actopn) {
          setbtv(actbtv);
          stzcpy(actrec->list,actlst,16);
          stzcpy(actrec->word,word,16);
          if ((found=obtbtv(actrec,actrec,0,5)) != 0) {
               found=haskey(actrec->key);
          }
          rstbtv();
          return(found);
     }
     return(0);
}

int
isempt(char *text)                 /* is this text of an action empty?     */
{
     return(sameas(text,"\1\1\1"));
}

int
hlpact(char *word)                 /* help for an action word              */
{
     if (fndact(word)) {
          usrinf.userid=usaptr->userid;
          usrinf.node=mynode;
          usrinf.sex=usaptr->sex;
          othinf.userid="Sysop";
          othinf.node=mynode;
          othinf.sex=usaptr->sex;
          if (isempt(actrec->complx)) {
               prfmsg(SMPHLP,expact(AFSIMP,actrec->simple,NULL));
          }
          else if (isempt(actrec->simple)) {
               if (actrec->txtflg) {
                    prfmsg(TXPHLP,expact(0,actrec->complx,"<message>"));
               }
               else {
                    prfmsg(UIPHLP,expact(0,actrec->complx,NULL));
               }
          }
          else if (actrec->txtflg) {
               prfmsg(TXPHLP2,expact(AFSIMP,actrec->simple,NULL));
               prfmsg(TXPHLP3,expact(0,actrec->complx,"<message>"));
          }
          else {
               prfmsg(UIPHLP2,expact(AFSIMP,actrec->simple,NULL));
               prfmsg(UIPHLP3,expact(0,actrec->complx,NULL));
          }
          return(1);
     }
     return(0);
}

void
sndact(                            /* send an action to the channel        */
int flags,
char *text,
char *param)
{
     int from;

     putint(flags);
     putstr(othinf.userid);
     putstr(othinf.node);
     putchr(othinf.sex);
     putstr(usaptr->userid);
     putchr(usaptr->sex);
     putstr(iluser->chan);
     putstr(text);
     putstr(param);
     bldpkt(flags&AFPRIV ? othinf.node : NULL,PKACTN,0L,0);
     from=usrnum;
     if (!(flags&(AFSIMP|AFALL)) && param == NULL && isme(&othinf)) {
          from=-1;
     }
     sndpkt(1,from,outpkp);
}

void
simact(void)                       /* do a simple action                   */
{
     if (isempt(actrec->simple)) {
          prfmsg(actrec->txtflg ? TXTEXP : UIDEXP);
     }
     else {
          sndact(AFSIMP,actrec->simple,nxtcmd);
          prfmsg(RSPTMP,expact(AFSIMP,actrec->respns,nxtcmd));
     }
}

void
cpxact(void)                       /* do an action with a text or a user   */
{
     if (actrec->txtflg) {
          sndact(0,actrec->complx,nxtcmd);
          prfmsg(RSPTMP,expact(0,actrec->respns,nxtcmd));
     }
     else if (cncpfx("all")) {
          if (nxtchr()) {
               prfmsg(BADACM);
          }
          else {
               sndact(AFALL,actrec->complx,NULL);
               prfmsg(RSPTMP,expact(AFALL,actrec->respns,NULL));
          }
     }
     else if (!fndrmt(PKACTN)) {
          cmdmsg(INVCMF);
     }
}

void
prvact(void)                       /* action to a user who has been found  */
{
     int flags,msgnum;
     char *start;

     start=nxtcmd;
     nxtcmd=margv[0];
     if (fndact(cncwrd())) {
          nxtcmd=start;
          usrinf.userid=usaptr->userid;
          usrinf.node=mynode;
          usrinf.sex=usaptr->sex;
          flags=0;
          if (cncpfx("only")) {
               flags|=AFPRIV;
               msgnum=PRSPTMP;
          }
          else {
               msgnum=DRSPTMP;
          }
          if (nxtchr()) {
               prfmsg(BADACM);
          }
          else {
               sndact(flags,actrec->complx,NULL);
               prfmsg(msgnum,expact(flags,actrec->respns,NULL));
          }
     }
}

char *
expact(                            /* expand the @-codes of an action      */
int flags,
char *text,
char *param)
{
     char *at,*out,*word;
     int value;
     int forgnd,bakgnd,blink;
     int i;

     if (param != NULL && *param == '\0') {
          param=NULL;
     }
     movmem(text,actbuf,TXTSIZ);
     for (i=strlen(actbuf)-1 ; i >= 0 && actbuf[i] == '\1' ; i--) {
          actbuf[i]='\0';
     }
     for (at=actbuf ; *at != '\0' ; at++) {
          if (*at == '\1') {
               *at='\n';
          }
     }
     at=actbuf;
     setmem(out=vdatmp,vdasiz,0);
     blink=0;
     forgnd=15;
     bakgnd=0;
     strcpy(out,strf("\33[%s;%d;%dm",bright(forgnd),bakgnd+BAKGND,
                     forgnd%NCOLOR+FORGND));
     out+=strlen(out);
     while (*at != '\0') {
          if (*at != '@') {
               *out++=*at++;
               continue;
          }
          at++;
          switch (*at) {
          case '@':
               *out++=*at++;
               break;
          case '0':
          case '1':
          case '2':
          case '3':
          case '4':
          case '5':
          case '6':
          case '7':
          case '8':
          case '9':
               value=0;
               for (i=0 ; i < 3 && isdigit(*at) ; i++) {
                    value=*at+value*10-'0';
                    at++;
               }
               *out++=value;
               break;
          case 'E':
               *out++=27;
               at++;
               break;
          case 'N':
               *out++='\n';
               at++;
               break;
          case 'C':
               at++;
               if (*at == '\n') {
                    at++;
               }
               break;
          case 'A':
               at++;
               switch (*at) {
               case '0':
                    strcat(out,strf("\33[%s;%d;%dm",bright(forgnd),
                                    bakgnd+BAKGND,forgnd%NCOLOR+FORGND));
                    blink=0;
                    break;
               default:
                    strcat(out,"\33[5m");
                    blink=1;
                    break;
               }
               out+=strlen(out);
               at++;
               break;
          case 'B':
               if (isxdigit(*++at)) {
                    bakgnd=color(*at);
                    bakgnd%=NCOLOR;
                    strcat(out,strf("\33[%dm",bakgnd+BAKGND));
               }
               out+=strlen(out);
               at++;
               break;
          case 'F':
               at++;
               atnode=&usrinf;
               if ((word=pronou(*at,flags)) != NULL) {
                    strcat(out,word);
               }
               else if (isxdigit(*at)) {
                    if (isdigit(*at)) {
                         forgnd=*at-'0';
                    }
                    else {
                         forgnd=toupper(*at)-'A'+10;
                    }
                    if (blink) {
                         strcat(out,strf("\33[%s;5;%d;%dm",bright(forgnd),
                                         bakgnd+BAKGND,forgnd%NCOLOR+FORGND));
                    }
                    else {
                         strcat(out,strf("\33[%s;%d;%dm",bright(forgnd),
                                         bakgnd+BAKGND,forgnd%NCOLOR+FORGND));
                    }
               }
               out+=strlen(out);
               at++;
               break;
          case 'T':
               at++;
               atnode=&othinf;
               if ((word=pronou(*at,flags)) != NULL) {
                    strcat(out,word);
                    out+=strlen(out);
               }
               at++;
               break;
          case 'I':
               at++;
               if (*at == 'N' && param != NULL) {
                    strcat(out,param);
                    out+=strlen(out);
               }
               at++;
               break;
          }
     }
     xlttxv(vdatmp,vdasiz);
     return(vdatmp);
}

char *
pronou(                            /* word for the user at atnode          */
char code,                         /*   P=your, U=you, S=his, M=him        */
int flags)
{
     char *word;
     int all,other;

     word=NULL;
     all=flags&AFALL;
     other=(atnode == &othinf);
     switch (code) {
     case 'P':
          if (other) {
               if (all) {
                    word="everyone's";
                    break;
               }
               if (isme(atnode)) {
                    word="your";
                    break;
               }
               if (sameas(usrinf.node,othinf.node)
                && sameas(usrinf.userid,othinf.userid)) {
                    word=(atnode->sex == 'M' ? "his" : "her");
                    break;
               }
          }
          word=strf("%s's",useran());
          break;
     case 'U':
          if (other) {
               if (all) {
                    word="everyone";
                    break;
               }
               if (isme(atnode)) {
                    word="you";
                    break;
               }
               if (sameas(usrinf.node,othinf.node)
                && sameas(usrinf.userid,othinf.userid)) {
                    word=(atnode->sex == 'M' ? "himself" : "herself");
                    break;
               }
          }
          word=useran();
          break;
     case 'S':
          if (all) {
               word="their";
          }
          else {
               word=(atnode->sex == 'M' ? "his" : "her");
          }
          break;
     case 'M':
          if (all) {
               word="their";
          }
          else {
               word=(atnode->sex == 'M' ? "him" : "her");
          }
          break;
     }
     return(word);
}

int
lstact(void)                       /* list the action words, returns count */
{
     int count;

     count=0;
     if (actopn) {
          setbtv(actbtv);
          stzcpy(actrec->list,actlst,16);
          setmem(actrec->word,16,0);
          if (obtbtv(actrec,actrec,0,9) && sameas(actlst,actrec->list)) {
               do {
                    if (haskey(actrec->key)) {
                         if (count++ == 0) {
                              prfmsg(ACLHDR);
                         }
                         if (count%5 == 0) {
                              prf("%.15s\r",actrec->word);
                         }
                         else {
                              prf("%-16.16s",actrec->word);
                         }
                    }
               } while (anpbtv(actrec,6) && sameas(actlst,actrec->list));
               if (prfptr[-1] != '\r') {
                    prf("\r");
               }
          }
          rstbtv();
     }
     return(count);
}

char *
actwrd(void)                       /* text variable: current action word   */
{
     return(actrec->word);
}

void
clsact(void)                       /* close the action file                */
{
     if (actopn) {
          clsbtv(actbtv);
     }
}
