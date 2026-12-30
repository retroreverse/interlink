/***************************************************************************
 *                                                                         *
 *   ILINK.C                                                               *
 *                                                                         *
 *   InterLink: conference and paging link between Major BBS systems.      *
 *                                                                         *
 ***************************************************************************/

#include "gcomm.h"
#include "majorbbs.h"
#include "fsdbbs.h"
#include "ipx.h"
#include "logil.h"
#include "logutl.h"
#include "datime.h"
#include "ilink.h"

#define issyso() ((char)((usrptr->flags&MASTER) ? 1 : 0))
#define ERRWID 78                  /* width of a message on the FSD screen */
#define BUFHLF 1024                /* room needed for more output          */
#define WAITIM 5                   /* seconds to wait on the other system  */
#define MAXTRY 10                  /* times to send a packet               */
#define LNKTIM 60                  /* seconds to get a link going          */
#define DEMMIN 30                  /* minutes the demo stays linked        */

#define SCRWRD 0                   /* gettok(): one word                   */
#define SCRTXT 1                   /* gettok(): or a text in quotes        */

                                   /* sndpkt(): where to?                  */
#define SPLINK 0                   /*   this link only                     */
#define SPALL  1                   /*   links and users                    */
#define SPUSER 2                   /*   users only                         */
#define SPLNKS 3                   /*   links only                         */

void EXPORT init__ilink(void);
void ilhdlc(void);
void setusr(int unum);
struct iluser *ilptr(int unum);
int illogon(void);
int ilauto(unsigned snccon,char *incbuf,int nbytes);
int hello1(char c);
void begnod(int substt);
void setsub(int substt);
void shonod(void);
int vfynod(struct packet *pkp);
int vfyver(char *vers);
int blkd(char *node);
void linkup(void);
void tellnd(char *node,int cmd);
void telusr(int cmd);
void telus2(char *node,char *userid,char *chan,int cmd);
int ilglob(void);
int ilinp(void);
void setmnu(int msgnum,char *start);
void mainmn(void);
int sopmn(char option);
void shoses(void);
void getpho(void);
void getchn(void);
void getses(void);
int sesbsy(int sesnum);
void getans(void);
void edtses(void);
void gofsd(void);
void prpfsd(int msgnum,int amode);
char *fsdtmp(void);
int vfyses(int fldno,char *answer);
void sesdun(int save);
void sesdia(int sesnum,int first);
void sesend(int sesnum,char *reason);
void dial(int sesnum,char *phone,FILE *fp);
void linkng(void);
int fndchn(int lowchn,int hichn);
int chnok(int chan);
void incnf(void);
int fndcmd(int anywhr);
int iscmd(int cmdnum,char *word,int anywhr);
void docmd(int cmdnum);
int xcmd(void);
int hlpcmd(void);
int abtcmd(void);
int actcmd(void);
int chncmd(void);
void telchn(int cmd);
int isprv(char *chan);
int isrsv(char *chan);
int dbgcmd(void);
int netcmd(void);
int npgcmd(void);
int pagcmd(void);
int regcmd(void);
int pktcmd(void);
int pngcmd(void);
int scncmd(void);
int usrcmd(void);
int whscmd(void);
int rpycmd(void);
int sqlcmd(void);
int fndrm2(int cmd);
void sndfnd(int cmd,char *userid,char *node);
int cnfout(int always);
int badwrd(void);
int pfnlev(char *text);
char *getnod(void);
char *getcha(void);
int fndchu(char *userid);
int fndany(char *userid);
int fndilu(int exact,char *userid,int invis);
int inilnk(int unum,int invis);
int fndchx(int exact,char *userid,char *chan,int invis);
int inchan(int unum,char *chan,int invis);
void putlng(unsigned long value);
int putdat(char *data,int length);
int getini(struct packet *pkp);
int putpkt(struct packet *pkp);
void putclr(void);
int getmor(void);
char *getstr(void);
char getchr(void);
int getint(void);
unsigned long getlng(void);
char *getdat(int length);
int request(char *node,int cmd);
int reqpnd(int cmd);
int sndreq(int mode,char *node,int cmd);
void sndcmd(int mode,char *node,int cmd);
int sndrsp(char *node,unsigned long task,int flags);
int relay(struct packet *pkp);
void quepkt(int unum,struct packet *pkp);
void rspque(struct pktque *que);
void rspchn(struct packet *pkp,struct task *task);
int wantpk(int unum,int mode,int route,struct packet *pkp);
int sqlchd(int unum,int cmd);
int nodpkt(int route,struct packet *pkp);
int usrpkt(int unum,int cmd);
void cpypkt(struct packet *pkp);
void filpkt(struct packet *pkp);
struct pktque *newque(struct packet *pkp);
struct task *addtsk(int cmd);
struct pktque *tskque(unsigned long task);
unsigned long nxttsk(int update);
unsigned long pkthsh(struct packet *pkp);
int pktsiz(struct packet *pkp);
int islink(int unum,int mode);
int ishere(int unum,int invis);
void setoil(int unum);
void ilkick(void);
void sesmin(void);
int seslnk(int sesnum,int mode);
void dbgmsg(char *fmt,...);
int dbgon(int level);
void dbgout(char *text);
void tskkck(void);
void tskout(int i);
void quekck(void);
int quedun(struct pktque *que);
void usrque(void);
int quenow(struct pktque *que);
void usrpk(struct packet *pkp);
void sqlpkt(struct packet *pkp);
void actpkt(struct packet *pkp);
void dmspkt(struct packet *pkp);
void rsppkt(struct packet *pkp);
void pngrsp(struct packet *pkp);
void fndrsp(struct packet *pkp);
void fnddun(void);
void scnrsp(struct packet *pkp);
void scndun(void);
void chnrsp(struct packet *pkp);
void usrrsp(struct packet *pkp);
void lstrsp(struct packet *pkp,int message,int msgnum);
void chndun(void);
void netrsp(struct packet *pkp);
void regrsp(struct packet *pkp);
int sndok(void);
void sndlnk(struct pktque *que);
char lowbit(int count);
int retry(void);
void dbgpkt(struct packet *pkp,char *text);
struct pktque *hldque(unsigned long task);
struct pktque *nxtque(void);
int quechn(struct pktque *que);
struct task *fndtsk(unsigned long number);
int clrusr(void);
void deltsk(unsigned long number);
void clrtsk(int i);
void clrque(unsigned long task);
void ackque(unsigned long number);
void setio(int iostt);
int script(void);
void ctrls(char *text);
int gotolb(char *label);
void screrr(char *text);
char *scrwrd(int whole);
char *gettok(FILE *fp,int whole);
void linkcy(void);
void lnkerr(void);
int lnkinp(void);
int len7bt(int length);
int match(char c,char *text);
void gotpkt(void);
int errpkt(struct packet *pkp);
void negpkt(struct packet *pkp);
void putinf(void);
void route(struct packet *pkp);
int isreq(struct packet *pkp);
int isrsp(struct packet *pkp);
void dorqst(struct packet *pkp);
int fwdreq(struct packet *pkp);
void regrqs(struct packet *pkp);
void netrqs(struct packet *pkp);
void scnrqs(struct packet *pkp);
void chnrqs(struct packet *pkp);
void usrrqs(struct packet *pkp);
void putusr(struct packet *pkp);
char *trmcty(char *text);
void fndrqs(struct packet *pkp);
int goodpk(struct packet *pkp);
void dbgraw(char *data,int length);
void addnod(char *node);
int fndnod(char *node,int update);
void dorsp(struct packet *pkp);
int gettsk(struct packet *pkp);
void lstque(unsigned long task);
int nochan(char *chans);
void clrchn(char *chans);
int toall(struct packet *pkp);
int tome(struct packet *pkp);
void lnkpkt(struct packet *pkp);
void nuspkt(struct packet *pkp);
void joipkt(struct packet *pkp);
void swipkt(struct packet *pkp);
void msgpkt(struct packet *pkp);
void whspkt(struct packet *pkp);
void pagpkt(struct packet *pkp);
void sndchr(char c,int count);
int abttsk(int cmd);
int pndtsk(int cmd);
struct lookup *getlkp(unsigned long task);
void hangup(char *reason);
void clrilu(void);
int cntlnk(int unum);
int cntusr(int unum);
int cnthre(void);
char *tvnode(void);
char *tvnlnk(void);
char *tvnusr(void);
char *tvchnn(void);
char *tvchnt(void);
char *tvbnid(void);
char *tvbnam(void);
char *tvbcty(void);
char *tvbsvd(void);
char *tvbnlu(void);
char *tvbncu(void);
char *tvbntm(void);
char *tvbmlk(void);
char *tvbctm(void);
char *tvunid(void);
char *tvuuid(void);
char *tvunam(void);
char *tvucty(void);
char *tvuchn(void);
char *tvusex(void);
char *tvuage(void);
char *tvubrt(void);
char *tvumol(void);
char *tvuctm(void);
char *tvucls(void);
char *tvuloc(void);
char *tvunod(void);
char *tvonod(void);
char *tvcmdw(void);
void ilstat(void);
int insub(int unum,int substt);
void ilhang(void);
void savses(void);
void ilfin(void);

char ilvers[]="3.31";              /* version of the module                */

struct module ilmod={              /* module interface block               */
     "",                           /*    name used to refer to this module */
     illogon,                      /*    user logon supplemental routine   */
     ilinp,                        /*    input routine if selected         */
     ilstat,                       /*    status-input routine if selected  */
     NULL,                         /*    "injoth" routine for this module  */
     NULL,                         /*    user logoff supplemental routine  */
     ilhang,                       /*    hangup (lost carrier) routine     */
     NULL,                         /*    midnight cleanup routine          */
     NULL,                         /*    delete-account routine            */
     ilfin                         /*    finish-up (sys shutdown) routine  */
};

struct ilcmd *curcmd=NULL;         /* command being done                   */

struct ilcmd ilcmds[NUMCMD]={      /* slash commands                       */
     /* word      sysop invis glob routine help                            */
     {">",           0,   0,   0,  npgcmd, HLPDMS },
     {"/",           0,   0,   0,  whscmd, HLPWHS },
     {"//",          0,   0,   0,  rpycmd, HLPREW },
     {"/?",          0,   1,   0,  hlpcmd, NOHELP },
     {"/abort",      0,   1,   0,  abtcmd, HLPABT },
     {"/actions",    0,   1,   0,  actcmd, HLPACT },
     {"/channel",    0,   1,   0,  chncmd, HLPCHA },
     {"/debug",      1,   1,   0,  dbgcmd, NOHELP },
     {"/exit",       0,   1,   0,  xcmd,   NOHELP },
     {"/help",       0,   1,   0,  hlpcmd, NOHELP },
     {"/net",        0,   1,   0,  netcmd, HLPNET },
     {"/npage",      0,   0,   1,  pagcmd, HLPNPG2},
     {"/nreg",       0,   1,   0,  regcmd, HLPNRG },
     {"/packet",     1,   1,   0,  pktcmd, NOHELP },
     {"/ping",       1,   1,   0,  pngcmd, HLPPNG },
     {"/scan",       0,   1,   0,  scncmd, HLPSCA2},
     {"/squelch",    1,   1,   0,  sqlcmd, HLPSQL },
     {"/nusers",     0,   1,   0,  usrcmd, HLPUSR3},
     {"/whisper",    0,   0,   0,  whscmd, HLPWHS },
     {"/x",          0,   1,   0,  xcmd,   NOHELP }
};

                                   /* fields of the session editor         */
#define FLDSYS 1                   /*   name or notes                      */
#define FLDPHO 2                   /*   phone number                       */
#define FLDLOW 3                   /*   low channel                        */
#define FLDHI  4                   /*   high channel                       */
#define FLDTRY 5                   /*   tries                              */
#define FLDMIN 6                   /*   duration                           */
#define FLDDAY 7                   /*   days                               */
#define FLDHRS 8                   /*   hours                              */
#define FLDSCR 9                   /*   script file?                       */
#define FLDKEE 10                  /*   keep active?                       */
#define NUMHLP 12                  /* help texts                           */

char fsdspc[]=                     /* field specifications                 */
     "SESNO "
     "SYSNAM "
     "PHOSTG(NOSPACES) "
     "LOCHAN "
     "HICHAN "
     "NTRIES "
     "CALDUR "
     "CDAYS "
     "CTIMES "
     "SCRFIL(ALT=No ALT=Yes MULTICHOICE) "
     "STYLNK(ALT=No ALT=Yes MULTICHOICE) "
     "DUNFSD(ALT=Save ALT=Edit ALT=Quit MULTICHOICE)";

char fsdfmt[]=                     /* answers                              */
     "SESNO=%d%c"
     "SYSNAM=%s%c"
     "PHOSTG=%s%c"
     "LOCHAN=%02X%c"
     "HICHAN=%02X%c"
     "NTRIES=%d%c"
     "CALDUR=%d%c"
     "CDAYS=%s%c"
     "CTIMES=%s%c"
     "SCRFIL=%s%c"
     "STYLNK=%s%c";

char *fsdhlp[NUMHLP]={             /* help, by number of the next field    */
     "",
     "Enter the Name or other notes about this system",
     "Enter the phone number or SPX node address",
     "Enter the low dial-out channel number (hex)",
     "Enter the high dial-out channel number (hex)",
     "If fail to connect, attempt re-dial how many times?",
     "Disconnect after how many minutes? (0=never)",
     "Place an X under the day of the week you want to schedule",
     "Place an X under the time of day you want to begin the session",
     "Use script file?",
     "Always attempt to keep this session active for duration?",
     "S)ave, E)dit, or Q)uit"
};

char hello[]="IL?";                /* sent by the system that is called    */
char reply8[]="IL8";               /* answer of the caller: 8 data bits    */
char reply7[]="IL7";               /* answer of the caller: 7 data bits    */
FILE *logfil=NULL;                 /* debug log                            */
FILE *ilmsg=NULL;                  /* message file                         */
int actmsg[]={ACTCOD,NODEID,0};    /* options with the activation codes    */
char nodwrd[NODSIZ]="";            /* return buffer of getnod()            */
char chnwrd[CHNSIZ]="";            /* return buffer of getcha()            */
unsigned long quenum=0L;           /* number of the last queue entry       */
unsigned long tsknum=0L;           /* number of the last task              */
int inbkg=0;                       /* in the background tasks?             */
int bkglog=0;                      /* anything logged by them?             */
unsigned seconds=0;                /* seconds since the BBS came up        */
char toktxt[INPSIZ]="";            /* return buffer of gettok()            */
char ctytxt[50]="";                /* return buffer of trmcty()            */
BTVFILE *ilbtv=NULL;               /* auto-session file                    */
struct bbsinf bbsinf={NULL};       /* system for the text variables        */
struct packet *fwdpkp=NULL;        /* request on its way to other systems  */
struct pktque *outque=NULL;        /* entry made by sndpkt()               */
struct pktque *pktqs=NULL;         /* packet queue                         */
struct task *rsptsk=NULL;          /* task of the current response         */
struct task *newtsk=NULL;          /* task made last                       */
struct task *tasks=NULL;           /* task queue                           */
struct iluser *othil=NULL;         /* record of the other user             */
struct sesfil *sesfil=NULL;        /* auto-sessions                        */
struct nodinf *nodes=NULL;         /* systems on the network               */
int ilstt=0;                       /* state (module number) of the module  */
long demtim=0L;                    /* seconds the demo has been linked     */
int fsdsiz=0;                      /* room for a full screen session       */
int dbgusr=0;                      /* user who gets the debug messages     */
int dbglvl=0;                      /* debug level                          */
int npktqs=0;                      /* packets in the queue                 */
int ntasks=0;                      /* tasks in the queue                   */
int maxpkq=0;                      /* size of the packet queue             */
int maxtsk=0;                      /* size of the task queue               */
int regmod=0;                      /* is there a Registry of Users?        */
int rvsblk=0;                      /* are only the listed systems welcome? */
int brclnk=0;                      /* tell the users about links?          */
int dsplom=0;                      /* display a logon message?             */
int pfnalw=0;                      /* profanity allowed                    */
int tskexp=0;                      /* seconds until a task expires         */
int pfnadj=0;                      /* profanity allowed when we are called */
int geterr=0;                      /* get...(): past the end of the data?  */
int getpos=0;                      /* get...(): position                   */
int getlen=0;                      /* get...(): length of the data         */
char *getptr=NULL;                 /* get...(): data                       */
int putful=0;                      /* put...(): out of room?               */
int putlen=0;                      /* put...(): length so far              */
char *putbuf=NULL;                 /* put...(): data                       */
char *svcdsc=NULL;                 /* description of this system           */
char *defchn=NULL;                 /* default channel                      */
char *dialpfx=NULL;                /* dial prefix                          */
char *pubchs=NULL;                 /* "public channel"                     */
char *pvtchs=NULL;                 /* "private channel"                    */
char *uidtmp=NULL;                 /* template for a user on a system      */
char *cnfpmt=NULL;                 /* conference prompt                    */
int nblkd=0;                       /* systems in the list                  */
char (*blkids)[NODSIZ]=NULL;       /* list of blocked (or welcome) systems */
char *usrmem=NULL;                 /* records of all users                 */
void (*oldhdl)()=NULL;             /* original connect handler             */
int nnodes=0;                      /* systems known                        */
struct packet *outpkp=NULL;        /* packet being made                    */
struct person *atnode=NULL;        /* user shown by useran()               */
struct person othinf;              /* the user something happens to        */
struct person usrinf;              /* the user who does it                 */
struct iluser *iluser;             /* record of the current user           */
char mynode[NODSIZ];               /* Node-ID of this system               */

void EXPORT
init__ilink(void)                  /* initialize InterLink                 */
{
     char *line,*name;
     struct autoses *ses;
     FILE *fp;
     int i,size;

     ilmsg=newact("LOGIL",actmsg);
     stzcpy(ilmod.descrp,gmdnam("LOGIL.MDF"),MNMSIZ);
     ilstt=register_module(&ilmod);
     regautsns(ilauto);
     register_textvar("LOGIL_NODEID",tvnode);
     register_textvar("LOGIL_NLINKS",tvnlnk);
     register_textvar("LOGIL_NUSINC",tvnusr);
     register_textvar("LOGIL_CHNNAM",tvchnn);
     register_textvar("LOGIL_CHNTPC",tvchnt);
     register_textvar("LOGIL_BBSNID",tvbnid);
     register_textvar("LOGIL_BBSNAM",tvbnam);
     register_textvar("LOGIL_BBSCTY",tvbcty);
     register_textvar("LOGIL_BBSSVD",tvbsvd);
     register_textvar("LOGIL_BBSNLU",tvbnlu);
     register_textvar("LOGIL_BBSNCU",tvbncu);
     register_textvar("LOGIL_BBSNTM",tvbntm);
     register_textvar("LOGIL_BBSMLK",tvbmlk);
     register_textvar("LOGIL_BBSCTM",tvbctm);
     register_textvar("LOGIL_USRNID",tvunid);
     register_textvar("LOGIL_USRUID",tvuuid);
     register_textvar("LOGIL_USRNAM",tvunam);
     register_textvar("LOGIL_USRCTY",tvucty);
     register_textvar("LOGIL_USRCHN",tvuchn);
     register_textvar("LOGIL_USRSEX",tvusex);
     register_textvar("LOGIL_USRAGE",tvuage);
     register_textvar("LOGIL_USRBRT",tvubrt);
     register_textvar("LOGIL_USRMOL",tvumol);
     register_textvar("LOGIL_USRCTM",tvuctm);
     register_textvar("LOGIL_USRCLS",tvucls);
     register_textvar("LOGIL_USRLOC",tvuloc);
     register_textvar("LOGIL_U@NODE",tvunod);
     register_textvar("LOGIL_O@NODE",tvonod);
     register_textvar("LOGIL_CMDWRD",tvcmdw);
     globalcmd(ilglob);
     stzcpy(mynode,strupr(demo ? "DEMO" : stgopt(NODEID)),NODSIZ);
     if ((i=strlen(mynode)) < 3 || i > NODSIZ-1) {
          fatal("Invalid Node ID: %s",mynode);
     }
     dsplom=ynopt(DSPLOM);
     brclnk=ynopt(BRCLNK);
     rvsblk=ynopt(RVSBLK);
     svcdsc=stgopt(SVCDSC);
     defchn=stgopt(DEFCHN);
     cnfpmt=stgopt(CNFPMT);
     pfnadj=numopt(PFNADJ,0,2);
     tskexp=numopt(TSKEXP2,5,300);
     pfnalw=pfnadj;
     maxtsk=numopt(MAXTSK,100,500);
     maxpkq=numopt(MAXPKQ,100,1000);
     if (ynopt(DISSAC)) {
          oldhdl=hdlcon;
          hdlcon=ilhdlc;
     }
     dialpfx=stgopt(DIALPFX);
     uidtmp=stgopt(UIDTMP);
     pvtchs=stgopt(PVTCHS);
     pubchs=stgopt(PUBCHS);
     sesfil=(struct sesfil *)alczer(sizeof(struct sesfil));
     ilbtv=opnbtv("LOGIL.DAT",sizeof(struct sesfil));
     if (obtbtv(sesfil,NULL,0,12)) {
          stzcpy(sesfil->vers,ilvers,10);
          for (i=0 ; i < NUMSES ; i++) {
               ses=&sesfil->ses[i];
               strupp(ses->days);
               strupp(ses->hours);
               ses->countr=0;
          }
     }
     else {
          stzcpy(sesfil->vers,ilvers,10);
          for (i=0 ; i < NUMSES ; i++) {
               ses=&sesfil->ses[i];
               ses->lowchn=1;
               ses->hichn=255;
               setmem(ses->days,7,'.');
               setmem(ses->hours,24,'.');
          }
          insbtv(sesfil);
     }
     nodes=(struct nodinf *)alczer(NODMAX*sizeof(struct nodinf));
     nnodes=0;
     putbuf=alczer(PDTSIZ);
     putclr();
     outpkp=(struct packet *)alczer(sizeof(struct packet));
     fwdpkp=(struct packet *)alczer(sizeof(struct packet));
     pktqs=(struct pktque *)alczer(maxpkq*sizeof(struct pktque));
     for (i=0 ; i < maxpkq ; i++) {
          pktqs[i].pkp=(struct packet *)alczer(sizeof(struct packet));
     }
     npktqs=0;
     tasks=(struct task *)alczer(maxtsk*sizeof(struct task));
     ntasks=0;
     nblkd=0;
     if ((fp=fopen(name="LOGILBLK.LST",FOPRA)) != NULL) {
          i=0;
          while ((line=gettok(fp,SCRWRD)) != NULL) {
               i++;
          }
          if (i > 0) {
               if (fseek(fp,0L,SEEK_SET)) {
                    shocst("IL: fseek() error reading file",
                           "File name: %s",name);
               }
               else {
                    blkids=(char (*)[NODSIZ])alczer(i*NODSIZ);
                    while ((line=gettok(fp,SCRWRD)) != NULL) {
                         stzcpy(blkids[nblkd++],strupr(line),NODSIZ);
                    }
               }
          }
          fclose(fp);
     }
     dbglvl=0;
     dbgusr=-1;
     demtim=0L;
     regmod=findmod("Registry of Users");
     iniact();
     fsdsiz=0;
     if ((size=fsdroom(SEDFSDF2,fsdspc,0)) > fsdsiz) {
          fsdsiz=size;
     }
     if ((size=fsdroom(SEDFSDL2,fsdspc,0)) > fsdsiz) {
          fsdsiz=size;
     }
     if ((size=fsdroom(SEDFSDV2,fsdspc,-1)) > fsdsiz) {
          fsdsiz=size;
     }
     usrmem=alcblok(nterms,fsdsiz+sizeof(struct iluser));
     rtkick(1,ilkick);
     shobnr();
}

void
ilhdlc(void)                       /* connect handler: ignore serial links */
{
     if (usrptr->state != AWAITC || !(usrptr->flags&ISRIAL) || margc > 0) {
          (*oldhdl)();
     }
}

void
setusr(int unum)                   /* make this the current user           */
{
     if ((usrnum=unum) >= 0) {
          curusr(unum);
          iluser=ilptr(usrnum);
     }
}

struct iluser *
ilptr(int unum)                    /* our record of a user                 */
{
     return((struct iluser *)ptrblok(usrmem,unum));
}

int
illogon(void)                      /* user logs on                         */
{
     setusr(usrnum);
     clrilu();
     if (dsplom) {
          setmbk(ilmsg);
          prfmsg(LONMSG);
          outprf(usrnum);
     }
     return(0);
}

int
ilauto(                            /* autosensor: is the caller a system?  */
unsigned snccon,
char *incbuf,
int nbytes)
{
     int i;

     if (demo || (usrptr->flags&NOHDWE)) {
          return(1);
     }
     setusr(usrnum);
     if (snccon == 0) {
          clrilu();
          nbytes=strlen(hello);
          for (i=0 ; i < nbytes ; i++) {
               btuxct(usrnum,1," ");
          }
          btuxct(usrnum,nbytes,hello);
          for (i=0 ; i < nbytes ; i++) {
               btuxct(usrnum,1,"\b");
          }
          btuxct(usrnum,1,"\r");
          return(0);
     }
     while (nbytes-- > 0) {
          if (!hello1(*incbuf++&0x7F)) {
               iluser->ipbcnt=0;
          }
          else if (strlen(reply8) == iluser->ipbcnt) {
               iluser->flags|=ERCALL;
               begnod(BGNNEG);
               sndreq(SPLINK,NULL,PKHELO);
               return(0);
          }
     }
     if (snccon >= 48) {
          return(1);
     }
     return(0);
}

int
hello1(char c)                     /* is this the next byte of the answer? */
{
     int ok;

     ok=0;
     if (reply8[iluser->ipbcnt] == c) {
          ok=1;
     }
     else if (reply7[iluser->ipbcnt] == c) {
          iluser->flags|=ER7BIT;
          ok=1;
     }
     iluser->ipbcnt++;
     return(ok);
}

void
begnod(int substt)                 /* make a link of the current channel   */
{
     usrptr->class=BBSPRV;
     usrptr->flags|=NOZAP;
     usrptr->state=ilstt;
     setsub(substt);
     btubsz(usrnum,outbsz/2,outbsz/2);
     btutrg(usrnum,outbsz-1);
     btuinj(usrnum,CYCLE);
     iluser->flags|=ERLINK;
     iluser->sndnum=1L;
     iluser->flags|=ER7BIT;
}

void
setsub(int substt)                 /* set the substate of a link           */
{
     int sesnum;
     struct autoses *ses;

     if (usrptr->substt != substt) {
          usrptr->substt=substt;
          shonod();
          switch (substt) {
          case HDWCON:
          case SERCON:
          case SPXCON:
          case X25CON:
               shocst("IL: Attempting outgoing link","");
               break;
          case BGNNEG:
               shocst(strf("IL: Negotiating %s link",
                      (iluser->flags&ERCALL) ? "incoming" : "outgoing"),"");
               iluser->contim=0L;
               break;
          case LINKED:
               shocst("IL: Link established","Node-ID: %s",iluser->node);
               iluser->contim=0L;
               if ((sesnum=iluser->sesnum) > 0) {
                    ses=&sesfil->ses[sesnum-1];
                    if (ses->flags&SFDIAL) {
                         ses->flags&=~SFDIAL;
                         if (ses->flags&SFKEEP) {
                              if (ses->minuts > 0) {
                                   ses->countr=ses->minuts;
                              }
                              else {
                                   ses->countr=-1;
                              }
                         }
                         else {
                              ses->countr=0;
                         }
                    }
               }
               break;
          }
     }
     iluser->timer=0;
     iluser->ipbcnt=0;
     iluser->iostt=IOIDLE;
}

void
shonod(void)                       /* show a link on the console           */
{
     char color;
     char *text;

     switch (usrptr->substt) {
     case BGNNEG:
          text="InterLink Negotiation";
          color='i';
          break;
     case LINKED:
          text=strf("InterLink Node: %s",iluser->node);
          color='I';
          break;
     default:
          text="InterLink Connecting...";
          if (iluser->flags&ERCALL) {
               color=24;
          }
          else {
               color=25;
          }
     }
     stzcpy(usaptr->userid,strf("(%.*s)",UIDSIZ-3,text),UIDSIZ);
     if (usrptr->substt == LINKED) {
          text=strf("%s (%s)",text,mmss(iluser->contim));
     }
     shochl(text,color,baudat(usrptr->baud,0));
}

int
vfynod(struct packet *pkp)         /* is this system welcome?              */
{
     char *vers;

     pkp->flags=0;
     shocst("IL: Verifying Node Information","Node-ID: %s",pkp->frnode);
     if (sameas(mynode,pkp->frnode)) {
          pkp->flags|=PFDUPE;
     }
     else if (blkd(pkp->frnode)) {
          pkp->flags|=PFBLKD;
     }
     else {
          getini(pkp);
          vers=getstr();
          if (iluser->flags&ERCALL) {
               getint();
          }
          else {
               pfnalw=getint();
          }
          iluser->nlinks=getint();
          iluser->nusers=getint();
          if (geterr) {
               pkp->flags|=PFDATA;
          }
          else if (!vfyver(vers)) {
               pkp->flags|=PFVERS;
          }
          else {
               stzcpy(iluser->node,pkp->frnode,NODSIZ);
          }
     }
     return(!errpkt(pkp));
}

int
vfyver(char *vers)                 /* does that version go with ours?      */
{
     char *text;
     int length,i;

     text=strf(vers);
     length=strlen(text);
     for (i=0 ; i < length-2 ; i++) {
          if (text[i] == '.') {
               text[i+2]='\0';
               break;
          }
     }
     if (sameto(text,ilvers)) {
          return(1);
     }
     return(0);
}

int
blkd(char *node)                   /* is this caller blocked?              */
{
     int i;

     if (iluser->flags&ERCALL) {
          if (nblkd > 0) {
               for (i=0 ; i < nblkd ; i++) {
                    if (sameas(node,blkids[i])) {
                         return(rvsblk == 0);
                    }
               }
          }
          return(rvsblk != 0);
     }
     return(0);
}

void
linkup(void)                       /* the link is there                    */
{
     int i;

     setsub(LINKED);
     tellnd(iluser->node,PKLINK);
     if (brclnk) {
          prfmlt(LNKMSG,iluser->node);
          for (i=0 ; i < nterms ; i++) {
               if (!inilnk(i,1) && ishere(i,1)) {
                    injoth();
               }
          }
          clrmlt();
     }
}

void
tellnd(                            /* tell everyone about a system         */
char *node,
int cmd)
{
     int i;

     bldpkt(mynode,cmd,0L,0);
     stzcpy(outpkp->frnode,node,NODSIZ);
     sndpkt(SPUSER,usrnum,outpkp);
     for (i=0 ; i < nterms ; i++) {
          if (usrnum != i && islink(i,2)) {
               putint(pfnalw);
               putint(cntlnk(i)+1);
               putint(cntusr(i));
               bldpkt(ilptr(i)->node,cmd,0L,0);
               stzcpy(outpkp->frnode,node,NODSIZ);
               sndpkt(SPLINK,i,outpkp);
          }
     }
}

void
telusr(int cmd)                    /* tell everyone about the current user */
{
     telus2(mynode,usaptr->userid,iluser->chan,cmd);
}

void
telus2(                            /* tell everyone about a user           */
char *node,
char *userid,
char *chan,
int cmd)
{
     int i;

     putstr(userid);
     putstr(chan);
     bldpkt(mynode,cmd,0L,0);
     stzcpy(outpkp->frnode,node,NODSIZ);
     sndpkt(SPUSER,usrnum,outpkp);
     for (i=0 ; i < nterms ; i++) {
          if (usrnum != i && islink(i,2)) {
               putstr(userid);
               putstr(chan);
               putint(cntlnk(i)+1);
               putint(cntusr(i));
               bldpkt(ilptr(i)->node,cmd,0L,0);
               stzcpy(outpkp->frnode,node,NODSIZ);
               sndpkt(SPLINK,i,outpkp);
          }
     }
}

int
ilglob(void)                       /* global command ("." and the command) */
{
     int cmdnum;

     if (margv[0][0] == '.') {
          bgncnc();
          nxtcmd++;
          if ((cmdnum=fndcmd(1)) >= 0) {
               setmbk(ilmsg);
               setusr(usrnum);
               if (!badwrd()) {
                    docmd(cmdnum);
               }
               outprf(usrnum);
               rstmbk();
               return(1);
          }
          parsin();
     }
     return(0);
}

int
ilinp(void)                        /* input from a user                    */
{
     setmbk(ilmsg);
     setusr(usrnum);
     if (usrptr->flags&OPCHAT) {
          ilhang();
          return(0);
     }
     if (usrptr->substt != HLPFSDL2 && !(iluser->flags&ERLINK)) {
          if (usrptr->flags&INJOIP) {
               if (usrptr->flags&ABOIP) {
                    switch (usrptr->substt) {
                    case RDFILE:
                         clsfil(&iluser->fp);
                         shomnu(issyso() ? SOPPMT : USRPMT);
                         break;
                    default:
                         shomnu(usrptr->substt);
                    }
               }
               else {
                    shomnu(usrptr->substt);
               }
          }
          else {
               switch (usrptr->substt) {
               case RDFILE:
                    btuclo(usrnum);
                    clsfil(&iluser->fp);
                    shomnu(issyso() ? SOPPMT : USRPMT);
                    break;
               default:
                    do {
                         bgncnc();
                         if (margc == 0) {
                              if (iluser->dftopt) {
                                   input[0]=iluser->dftopt;
                                   input[1]='\0';
                                   margv[0]=input;
                                   margn[0]=&input[1];
                                   margc=1;
                                   inplen=1;
                                   bgncnc();
                              }
                              else {
                                   shomnu(usrptr->substt);
                              }
                         }
                         else if (sameto("?",nxtcmd)) {
                              nxtcmd++;
                              switch (usrptr->substt) {
                              case USRPMT:
                              case SOPPMT:
                                   shomnu(ILMENU);
                                   break;
                              case INCONF2:
                                   hlpcmd();
                                   break;
                              case CHGSES:
                                   shoses();
                              default:
                                   shomnu(usrptr->substt);
                                   break;
                              }
                              cncall();
                         }
                         else if (sameas("x",nxtcmd)) {
                              nxtcmd++;
                              switch (usrptr->substt) {
                              case USRPMT:
                              case SOPPMT:
                                   prfmsg(EXITIL);
                                   iluser->flags|=EREXIT;
                                   break;
                              case INCONF2:
                                   xcmd();
                                   break;
                              case MDLPHO:
                              case MDLCHN2:
                              case CHGSES:
                              case MAKCHG:
                                   shomnu(SOPPMT);
                                   break;
                              default:
                                   shomnu(issyso() ? SOPPMT : USRPMT);
                              }
                              cncall();
                         }
                         else {
                              switch (usrptr->substt) {
                              case 0:
                                   cncchr();
                                   iluser->cncstt=0;
                                   if (usrptr->flags&CONCEX) {
                                        iluser->flags|=ERCONC;
                                   }
                                   iluser->flags&=~ERSYSO;
                                   if (hasmkey(CNFSOP)) {
                                        iluser->flags|=ERSYSO;
                                   }
                                   shomnu(ILMENU);
                                   break;
                              case USRPMT:
                              case SOPPMT:
                                   mainmn();
                                   break;
                              case MDLPHO:
                                   getpho();
                                   break;
                              case MDLCHN2:
                                   getchn();
                                   break;
                              case CHGSES:
                                   getses();
                                   break;
                              case MAKCHG:
                                   getans();
                                   break;
                              case INCONF2:
                                   incnf();
                                   break;
                              default:
                                   fatal("Sub-state Error");
                              }
                         }
                    } while (!endcnc());
                    iluser->flags&=~ERCONC;
               }
          }
          if (!cnfout(1)) {
               outprf(usrnum);
          }
          if (iluser->flags&EREXIT) {
               iluser->flags&=~EREXIT;
               return(0);
          }
     }
     return(1);
}

void
shomnu(int msgnum)                 /* prompt with a menu                   */
{
     char *start;

     btumil(usrnum,INPSIZ-1);
     start=prfptr;
     switch (msgnum) {
     case ILMENU:
          prfmsg(COPYRT,vername(),((dosdate()>>9)&0x7F)+1980);
          prfmsg(USRMNU);
          if (issyso()) {
               prfmsg(SOPMNU);
          }
          prfmsg(MNUPMT);
          msgnum=(issyso() ? SOPPMT : USRPMT);
          break;
     case MDLPHO:
     case CHGSES:
          prfmsg(msgnum,NUMSES);
          break;
     case INCONF2:
          if (!(usrptr->flags&INJOIP)) {
               prfmsg(msgnum);
               if (usrnum == dbgusr && dbglvl > 0) {
                    prf("\33[0;1;31m(No. of tasks pending: \33[33m%d\33[31m, "
                        "No. of packets pending: \33[33m%d\33[31m)\r",
                        ntasks,npktqs);
               }
               prfmsg(TYPQFH);
          }
          break;
     case HLPFSDL2:
          prfmsg(msgnum,iluser->sesnum);
          break;
     default:
          prfmsg(msgnum);
     }
     iluser->dftopt=prvchr(start);
     setmnu(msgnum,start);
}

void
setmnu(                            /* set the substate of a menu           */
int msgnum,
char *start)                       /*   where its text starts in prfbuf    */
{
     if (morcnc()) {
          if (iluser->flags&ERCONC) {
               switch (msgnum) {
               case USRPMT:
               case SOPPMT:
                    iluser->cncstt=msgnum;
               }
          }
     }
     else if ((usrptr->flags&CONCEX) && iluser->cncstt == msgnum) {
          prfptr=start;
          prf("");
          outprf(usrnum);
          condex();
     }
     usrptr->substt=msgnum;
}

void
mainmn(void)                       /* main menu                            */
{
     char option;
     char *name,*start;

     start=nxtcmd;
     switch (option=cncchr()) {
     case 'I':
          if ((iluser->fp=opnfil(name="LOGIL.HLP")) != NULL) {
               shomnu(RDFILE);
          }
          else {
               shocst("IL: Unable to open file","File: %s",name);
               prompt(COPFIL,name);
          }
          break;
     case 'C':
          if (!hasmkey(ACSKEY)) {
               prompt(NOACCS);
          }
          else if ((usrptr->flags&NOHDWE) || actver == 0
                || cnthre() < actver) {
               rstnbk();
               if (iluser->chan[0] == '\0') {
                    stzcpy(iluser->chan,defchn,CHNSIZ);
               }
               shomnu(usrptr->substt=INCONF2);
               if (usrptr->flags&INVISB) {
                    iluser->flags|=ERINVI;
               }
               else {
                    iluser->flags&=~ERINVI;
                    telusr(PKUSIN);
               }
               btuinj(usrnum,CYCLE);
               cncall();
          }
          else {
               prompt(USERCX);
          }
          break;
     default:
          if (!sopmn(option)) {
               if (morcnc()) {
                    prompt(BADCMD,start);
               }
               else {
                    prompt(BADOPT,*start);
               }
          }
     }
}

int
sopmn(char option)                 /* main menu, options for sysops        */
{
     if (issyso()) {
          switch (option) {
          case 'M':
               if (demo && demtim/60L >= DEMMIN) {
                    prompt(DEMTUP);
               }
               else {
                    shomnu(MDLPHO);
               }
               break;
          case 'S':
               shoses();
               shomnu(CHGSES);
               break;
          default:
               return(0);
          }
          return(1);
     }
     return(0);
}

void
shoses(void)                       /* list the auto-sessions               */
{
     char *time;
     struct autoses *ses;
     int i;

     prfmsg(SESHDR2);
     for (i=1 ; i <= NUMSES ; i++) {
          ses=&sesfil->ses[i-1];
          if (seslnk(i,2)) {
               time=mmss(othil->contim);
          }
          else {
               time="";
          }
          prfmsg(SESLIN2,i,ses->name,ses->days,ses->hours,time);
     }
}

void
getpho(void)                       /* dial out: number or auto-session     */
{
     int length;
     char *phone;
     int sesnum;

     if (*nxtcmd == '.') {
          nxtcmd++;
          shomnu(MDLCHN2);
     }
     else {
          phone=strupr(cncwrd());
          if ((length=strlen(phone)) == 1 && (sesnum=atoi(phone)) > 0
           && sesnum < NUMSES) {
               if (seslnk(sesnum,0)) {
                    prompt(SESACT);
               }
               else {
                    sesdia(sesnum,1);
                    shomnu(SOPPMT);
                    cncall();
               }
          }
          else if (length >= 7) {
               stzcpy(iluser->phone,phone,TELSIZ);
               shomnu(MDLCHN2);
          }
          else {
               prompt(BADPHO);
          }
     }
}

void
getchn(void)                       /* dial out: channel                    */
{
     int chan;

     chan=cnchex();
     if (fndchn(chan,chan)) {
          dial(0,iluser->phone,NULL);
     }
     else {
          prfmsg(CHUNAV,chan);
     }
     shomnu(SOPPMT);
     cncall();
}

void
getses(void)                       /* auto-session to edit                 */
{
     int sesnum;

     if (isdigit(*nxtcmd) && (sesnum=cncint()) > 0 && sesnum <= NUMSES) {
          if (sesbsy(sesnum)) {
               prompt(UEDSES,sesnum);
          }
          else {
               iluser->sesnum=sesnum;
               edtses();
          }
     }
     else {
          prompt(BADNUM,1,NUMSES);
     }
}

int
sesbsy(int sesnum)                 /* is someone editing this session?     */
{
     int i;

     for (i=0 ; i < nterms ; i++) {
          if (ishere(i,1) && othil->sesnum == sesnum) {
               return(1);
          }
     }
     return(0);
}

void
getans(void)                       /* edit this session? (without ANSI)    */
{
     switch (cncyesno()) {
     case 'Y':
          btuoes(usrnum,1);
          shomnu(HLPFSDL2);
          break;
     case 'N':
          iluser->sesnum=0;
          shomnu(SOPPMT);
          break;
     default:
          prompt(YONANS);
     }
}

void
edtses(void)                       /* edit an auto-session                 */
{
     if ((usaptr->ansifl&ANSON) && usaptr->scnfse >= 23
      && usaptr->scnwid >= 80) {
          prpfsd(SEDFSDF2,1);
          fsdrhd("Automatic Session Scheduler");
          fsdbkg(fsdtmp());
          gofsd();
     }
     else {
          prpfsd(SEDFSDV2,-1);
          fsddsp(fsdtmp());
          shomnu(MAKCHG);
     }
}

void
gofsd(void)                        /* start the full screen session        */
{
     fsdscb->flddat[0].flags|=FFFAVD;
     fsdego(vfyses,sesdun);
}

void
prpfsd(                            /* prepare the full screen session      */
int msgnum,
int amode)
{
     struct autoses *ses;

     ses=&sesfil->ses[iluser->sesnum-1];
     fsdroom(msgnum,fsdspc,amode);
     sprintf(vdatmp,fsdfmt,iluser->sesnum,'\0',
                           ses->name,'\0',
                           ses->phone,'\0',
                           ses->lowchn,'\0',
                           ses->hichn,'\0',
                           ses->ntries,'\0',
                           ses->minuts,'\0',
                           ses->days,'\0',
                           ses->hours,'\0',
                           (ses->flags&SFSCRP) ? "Yes" : "No",'\0',
                           (ses->flags&SFKEEP) ? "Yes" : "No",'\0');
     fsdapr(iluser->fsdans,fsdsiz,vdatmp);
}

char *
fsdtmp(void)                       /* template of the session              */
{
     switch (fsdusr->amode) {
     case 1:
          return(getasc(fsdusr->tmpmsg));
     case -1:
          return(rawmsg(fsdusr->tmpmsg));
     }
     return(NULL);
}

int
vfyses(                            /* verify an answer                     */
int fldno,
char *answer)
{
     char *at;
     int value,other,result;

     switch (fldno) {
     case FLDPHO:
     case FLDLOW:
     case FLDHI:
     case FLDDAY:
     case FLDHRS:
          strupp(answer);
     }
     switch (fldno) {
     case FLDLOW:
     case FLDHI:
          at=answer;
          do {
               if (!isxdigit(*at++)) {
                    stzcpy(fsdemg,center(ERRWID,
                                         "*** Invalid channel number ***"),
                           ANSIWD);
                    return(VFYREJ);
               }
          } while (*at != '\0');
          sscanf(answer,"%x",&value);
          if (value <= 0) {
               stzcpy(fsdemg,center(ERRWID,
                      "*** Channel number must be greater than zero ***"),
                      ANSIWD);
               return(VFYREJ);
          }
          if (fldno == FLDLOW) {
               sscanf(fsdnan(FLDHI),"%x",&other);
               if (value > other) {
                    stzcpy(fsdemg,center(ERRWID,
                           "*** Low channel cannot be greater than "
                           "high channel ***"),ANSIWD);
                    return(VFYREJ);
               }
          }
          else if (fldno == FLDHI) {
               sscanf(fsdnan(FLDLOW),"%x",&other);
               if (value < other) {
                    stzcpy(fsdemg,center(ERRWID,
                           "*** High channel cannot be less than "
                           "low channel ***"),ANSIWD);
                    return(VFYREJ);
               }
          }
          sprintf(answer,"%02X",value);
          fsdscb->anslen=2;
          break;
     case FLDDAY:
     case FLDHRS:
          other=0;
          value=(fldno == FLDDAY ? 7 : 24);
          for ( ; other < value ; other++) {
               if (answer[other] != 'X') {
                    answer[other]='.';
               }
          }
          answer[other]='\0';
          fsdscb->anslen=value;
          break;
     }
     result=vfyadn(fldno,answer);
     if (fsdemg[0] == '\0' && (fsdusr->flags&FBFULL)
      && fsdscb->state != FSDSAV && fsdscb->state != FSDQIT) {
          stzcpy(fsdemg,center(ERRWID,
                 fsdhlp[fldno >= NUMHLP-1 ? 0 : fldno+1]),ANSIWD);
     }
     return(result);
}

void
sesdun(int save)                   /* the full screen session is over      */
{
     struct autoses *ses;

     setmbk(ilmsg);
     setusr(usrnum);
     usrptr->state=ilstt;
     prf("\33[2J");
     if (fsdscb->chgcnt == 0) {
          prfmsg(NOCFSD);
     }
     else if (save) {
          ses=&sesfil->ses[iluser->sesnum-1];
          stzcpy(ses->name,fsdnan(FLDSYS),UIDSIZ);
          stzcpy(ses->phone,fsdnan(FLDPHO),TELSIZ);
          sscanf(fsdnan(FLDLOW),"%x",&ses->lowchn);
          sscanf(fsdnan(FLDHI),"%x",&ses->hichn);
          ses->ntries=atoi(fsdnan(FLDTRY));
          ses->minuts=atoi(fsdnan(FLDMIN));
          stzcpy(ses->days,fsdnan(FLDDAY),8);
          stzcpy(ses->hours,fsdnan(FLDHRS),25);
          ses->countr=0;
          if (fsdord(FLDSCR)) {
               ses->flags|=SFSCRP;
          }
          else {
               ses->flags&=~SFSCRP;
          }
          if (fsdord(FLDKEE)) {
               ses->flags|=SFKEEP;
          }
          else {
               ses->flags&=~SFKEEP;
          }
          savses();
          prfmsg(SAVFSD,iluser->sesnum);
     }
     else {
          prfmsg(QUIFSD);
     }
     iluser->sesnum=0;
     shomnu(SOPPMT);
}

void
sesdia(                            /* dial an auto-session                 */
int sesnum,
int first)                         /*   first try?                         */
{
     struct autoses *ses;

     ses=&sesfil->ses[sesnum-1];
     if (first) {
          shocst(strf("IL: Initiating Auto-session %d",sesnum),"");
          ses->countr=ses->ntries;
          ses->flags|=SFDIAL;
     }
     else {
          shocst(strf("IL: Retrying Auto-session %d",sesnum),"");
     }
     if (fndchn(ses->lowchn,ses->hichn)) {
          if (ses->phone[0] == '\0' && !(othusp->flags&ISRIAL)) {
               ses->countr=0;
               if (grtype[grpnum[othusn]] == GTLAN) {
                    sesend(sesnum,"No SPX address specified");
               }
               else if (grtype[grpnum[othusn]] == GTX25) {
                    sesend(sesnum,"No X.25 address specified");
               }
               else {
                    sesend(sesnum,"No phone number specified");
               }
          }
          else {
               dial(sesnum,ses->phone,
                    fopen(strf("LOGIL%d.SCR",sesnum),FOPRA));
          }
     }
     else {
          sesend(sesnum,"Channel not available");
     }
     if (usrnum < 0) {
          clrprf();
     }
}

void
sesend(                            /* report the end of an auto-session    */
int sesnum,
char *reason)
{
     shocst(strf("IL: Auto-session %d terminated",sesnum),"%.62s",reason);
}

void
dial(                              /* dial out on channel othusn           */
int sesnum,
char *phone,
FILE *fp)                          /*   script file, or NULL               */
{
     char *text;
     int saved;

     saved=usrnum;
     setusr(othusn);
     clrilu();
     iluser->sesnum=sesnum;
     iluser->fp=fp;
     if (grtype[grpnum[usrnum]] == GTLAN) {
          bturst(usrnum);
          begnod(SPXCON);
          usrptr->lcstat=LSSOUTW;
          btucmd(usrnum,strf("W%sM",phone));
          prfmsg(SPXLNK,channel[usrnum]);
     }
     else if (grtype[grpnum[usrnum]] == GTX25) {
          begnod(X25CON);
          btucmd(usrnum,strf("W%sM",phone));
          prfmsg(X25LNK,channel[usrnum]);
     }
     else if (usrptr->flags&ISRIAL) {
          begnod(SERCON);
          btuxmt(usrnum,strf("CONNECT %u\r",usrptr->baud));
          prfmsg(SERLNK,channel[usrnum]);
          linkng();
     }
     else {
          begnod(HDWCON);
          text=strf("%s%s\r",dialpfx,phone);
          btuxct(usrnum,strlen(text),text);
          prfmsg(HDWLNK,phone,channel[usrnum]);
     }
     setusr(saved);
}

void
linkng(void)                       /* connected: do the script, if any     */
{
     if (iluser->fp == NULL) {
          setsub(AWTQRY);
     }
     else {
          setsub(PRCSCR);
     }
}

int
fndchn(                            /* find a channel to dial out on        */
int lowchn,
int hichn)
{
     int chan;

     if (!demo || cntlnk(-1) <= 0) {
          if ((chan=hichn) <= 255) {
               while (chan > 0 && chan >= lowchn) {
                    if (chnok(chan)) {
                         return(1);
                    }
                    chan--;
               }
          }
     }
     return(0);
}

int
chnok(int chan)                    /* can we dial out on this channel?     */
{
     int unum;

     if ((unum=usridx(chan)) >= 0) {
          if (!(user[unum].flags&NOHDWE) && user[unum].class == VACANT
           && user[unum].state == AWAITC) {
               switch (grtype[grpnum[unum]]) {
               case GTLAN:
                    if (user[unum].lcstat != LSSINWT
                     && user[unum].lcstat != LSSIDLE) {
                         return(0);
                    }
               default:
                    setoil(unum);
                    return(1);
               }
          }
     }
     return(0);
}

void
incnf(void)                        /* input while in the conference        */
{
     int cmdnum;

     if (!badwrd()) {
          if ((cmdnum=fndcmd(0)) >= 0) {
               docmd(cmdnum);
          }
          else if (usrptr->flags&INVISB) {
               prfmsg(NOCINV);
          }
          else if (!hdlact()) {
               putstr(usaptr->userid);
               putstr(iluser->chan);
               putstr(input);
               sndcmd(SPALL,NULL,PKTEXT);
               prfmsg(MSGSNT);
          }
     }
     cncall();
}

int
fndcmd(int anywhr)                 /* number of the command typed, or -1   */
{
     char *word,*start;
     int i;

     start=nxtcmd;
     if (nxtchr()) {
          if (*(word=cncwds()) == '/') {
               if (nxtchr()) {
                    word=strf("/%s",peekwd());
                    for (i=0 ; i < NUMCMD ; i++) {
                         if (iscmd(i,word,anywhr)) {
                              cncwds();
                              return(i);
                         }
                    }
               }
               if (!anywhr) {
                    return(1);
               }
          }
          else if (iscmd(0,word,anywhr)) {
               return(0);
          }
     }
     nxtcmd=start;
     return(-1);
}

int
iscmd(                             /* is this the word for a command?      */
int cmdnum,
char *word,
int anywhr)
{
     if (sameto(word,ilcmds[cmdnum].word)) {
          if ((issyso() || (iluser->flags&ERSYSO) || !ilcmds[cmdnum].sopcmd)
           && (!anywhr || ilcmds[cmdnum].anywhr == 1)) {
               return(1);
          }
     }
     return(0);
}

void
docmd(int cmdnum)                  /* do a command                         */
{
     curcmd=&ilcmds[cmdnum];
     if ((usrptr->flags&INVISB) && !curcmd->invsok) {
          prfmsg(NOCINV);
     }
     else {
          switch ((*curcmd->rou)()) {
          case -1:
               cmdmsg(INVCMD);
               break;
          case 0:
               cmdmsg(INVCMF);
               break;
          }
     }
     curcmd=NULL;
}

void
cmdmsg(int msgnum)                 /* message, and help for the command    */
{
     prfmsg(msgnum);
     if (curcmd != NULL && curcmd->hlpmsg != NOHELP) {
          prfmsg(curcmd->hlpmsg);
     }
     else {
          prfmsg(TYPQFH);
     }
}

int
xcmd(void)                         /* "/x": leave the conference           */
{
     if (nomore()) {
          shomnu(issyso() ? SOPPMT : USRPMT);
          rstrxf();
          if (!(usrptr->flags&INVISB)) {
               telusr(PKUSUT);
          }
          setmem(iluser->chan,CHNSIZ,0);
          clrusr();
          return(1);
     }
     return(0);
}

int
hlpcmd(void)                       /* "/help"                              */
{
     char *word;
     struct ilcmd *saved;
     int i;

     if (nxtchr()) {
          if (hlpact(word=cncwrd())) {
               return(1);
          }
          if (isalpha(*word)) {
               word=strf("/%s",word);
          }
          for (i=0 ; i < NUMCMD ; i++) {
               if (iscmd(i,word,0)) {
                    saved=curcmd;
                    curcmd=&ilcmds[i];
                    prfmsg(curcmd->hlpmsg);
                    curcmd=saved;
                    return(1);
               }
          }
     }
     prfmsg(HLPGEN2);
     if (issyso() || (iluser->flags&ERSYSO)) {
          prfmsg(HLPSOP);
     }
     prfmsg(HLPFTR);
     return(1);
}

int
abtcmd(void)                       /* "/abort": forget all requests        */
{
     if (nomore()) {
          if (abttsk(0)) {
               prfmsg(ALLTAB);
          }
          else {
               prfmsg(NOTPND);
          }
          return(1);
     }
     return(0);
}

int
actcmd(void)                       /* "/actions": list the action words    */
{
     if (nomore()) {
          if (lstact()) {
               prfmsg(HLPFTR);
          }
          else {
               prfmsg(ACTNOV);
          }
          return(1);
     }
     return(0);
}

int
chncmd(void)                       /* "/channel": switch channels          */
{
     char *chan;

     if (nomore()) {
          return(0);
     }
     if (*(chan=getcha()) == '\0' || *chan == '.' || nxtchr()) {
          return(0);
     }
     if (isrsv(chan)) {
          prfmsg(RSVCHN);
     }
     else {
          telchn(PKCHLV);
          stzcpy(iluser->chan,chan,CHNSIZ);
          telchn(PKCHJN);
          abttsk(PKSCAN);
          prfmsg(SWCHAN);
          shomnu(usrptr->substt);
     }
     return(1);
}

void
telchn(int cmd)                    /* tell everyone about a channel switch */
{
     putstr(usaptr->userid);
     putstr(iluser->chan);
     sndcmd(SPALL,NULL,cmd);
}

int
isprv(char *chan)                  /* is this a private channel?           */
{
     char *at;

     if ((at=chan) != NULL) {
          while (*at != '\0') {
               if (*at == '.') {
                    return(1);
               }
               at++;
          }
     }
     return(0);
}

int
isrsv(char *chan)                  /* is this a reserved channel name?     */
{
     if (sameas(chan,"ALL") || sameas(chan,"PRIVATE")) {
          return(1);
     }
     return(0);
}

int
dbgcmd(void)                       /* "/debug": set the debug level        */
{
     char *name;
     int level;

     if (nomore()) {
          if (dbglvl > 0) {
               level=0;
          }
          else {
               level=1;
          }
     }
     else {
          if (!isdigit(*nxtcmd)) {
               return(0);
          }
          level=cncint();
     }
     if (dbgusr >= 0 && usrnum != dbgusr) {
          prf("...%s is already using debug.\r",uacoff(dbgusr)->userid);
     }
     else {
          if ((dbglvl=level) > 0) {
               dbgusr=usrnum;
               prf("...Debug level-%d activated.\r",level);
               if (dbglvl >= 3) {
                    name="LOGIL.LOG";
                    if (logfil == NULL) {
                         if ((logfil=fopen(name,FOPAA)) == NULL) {
                              prf("Unable to open log file \"%s\".\r",name);
                         }
                         else {
                              dbgout(strf("\rLog activated %s %s.\r\r",
                                          curdate(1),curtime(0)));
                              prf("Logging to file \"%s\".\r",name);
                         }
                    }
                    else {
                         prf("Already logging to file \"%s\".\r",name);
                    }
               }
          }
          else {
               prf("...Debug mode de-activated.\r");
               dbglvl=0;
               dbgusr=-1;
               if (logfil != NULL) {
                    fclose(logfil);
                    logfil=NULL;
               }
          }
     }
     return(1);
}

int
netcmd(void)                       /* "/net": list systems, or details     */
{
     char *node;

     if (nomore()) {
          request(NULL,PKNETS);
     }
     else {
          node=getnod();
          if (!nomore()) {
               return(0);
          }
          request(node,PKNETD);
     }
     return(1);
}

int
npgcmd(void)                       /* ">": page a user in the conference   */
{
     if (nomore()) {
          return(0);
     }
     return(fndrmt(PKPGMS));
}

int
pagcmd(void)                       /* "/npage": page any user              */
{
     if (nomore()) {
          return(0);
     }
     return(fndrmt(PKPAGE));
}

int
regcmd(void)                       /* "/nreg": Registry of Users           */
{
     if (nomore() || reqpnd(PKREGI)) {
          return(0);
     }
     return(fndrm2(PKREGI));
}

int
pktcmd(void)                       /* "/packet": show a queue entry        */
{
     char value;
     int saved,bit;
     struct pktque *que;
     int i,number;

     if (usrnum == dbgusr) {
          saved=dbglvl;
          dbglvl=2;
          if (nomore()) {
               number=0;
          }
          else {
               number=cncint();
          }
          if (number >= 0 && number < npktqs) {
               que=&pktqs[number];
               dbgpkt(que->pkp,"");
               prf("Packet queue : %s\r",strf("%lu",que->number));
               prf("Task number  : %s\r",strf("%lu",que->task));
               prf("Flags        : %d\r",que->flags);
               prf("  -0-1-2-3-4-5-6-7-8-9-A-B-C-D-E-F\r");
               for (i=0 ; i < CHBYTS ; i++) {
                    if (i%2 == 0) {
                         prf("%x|",i/2);
                    }
                    value=que->chans[i];
                    for (bit=7 ; bit >= 0 ; bit--) {
                         prf(" %c",((1<<bit)&value) ? 254 : 249);
                    }
                    if ((i+1)%2 == 0) {
                         prf("\r");
                    }
               }
          }
          else {
               prf("...\7Invalid packet number.\r");
          }
          dbglvl=saved;
          return(1);
     }
     return(-1);
}

int
pngcmd(void)                       /* "/ping": time the way to a system    */
{
     char *node;

     if (nomore()) {
          node=NULL;
     }
     else {
          node=getnod();
          if (!nomore()) {
               return(0);
          }
     }
     putint(0);
     if (request(node,PKPING)) {
          newtsk->info.start=clock();
     }
     return(1);
}

int
scncmd(void)                       /* "/scan": users of a channel          */
{
     char *chan;
     int cmd;

     if (nomore()) {
          chan=iluser->chan;
          cmd=PKSCAN;
     }
     else {
          cmd=PKCHAN;
          if (sameas(chan=getcha(),"ALL")) {
               chan=NULL;
          }
          if (nxtchr() || isprv(chan)) {
               return(0);
          }
     }
     putstr(chan);
     if (request(NULL,cmd) && chan != NULL) {
          stzcpy(newtsk->info.text,chan,40);
     }
     return(1);
}

int
usrcmd(void)                       /* "/nusers": all users of a system     */
{
     char *node;

     if (nomore()) {
          node=mynode;
     }
     else {
          node=getnod();
          if (!nomore()) {
               return(0);
          }
     }
     request(node,PKUSRS);
     return(1);
}

int
whscmd(void)                       /* "/whisper"                           */
{
     if (nxtchr() && fndrmt(PKWHIS)) {
          return(1);
     }
     if (curcmd->word[0] == '\0') {
          return(-1);
     }
     return(0);
}

int
rpycmd(void)                       /* "//": whisper to the same user again */
{
     if (nxtchr() && iluser->whsuid[0] != '\0' && iluser->whsnod[0] != '\0') {
          sndfnd(PKWHIS,iluser->whsuid,iluser->whsnod);
          return(1);
     }
     return(0);
}

int
sqlcmd(void)                       /* "/squelch"                           */
{
     if (demo) {
          prfmsg(NSQDEM);
          return(1);
     }
     if (nxtchr()) {
          return(fndrmt(PKSQUE));
     }
     return(0);
}

int
fndrmt(int cmd)                    /* look for the user typed, and say so  */
{
     if (fndrm2(cmd)) {
          prfmsg(NFYOKY);
          return(1);
     }
     return(0);
}

int
fndrm2(int cmd)                    /* look for the user typed              */
{
     char *userid,*node,*start;

     node=NULL;
     start=nxtcmd;
     if (*(userid=cncuid()) == '\0') {
          return(0);
     }
     if (nxtchr() == '@') {
          nxtcmd++;
          if (nomore()) {
               return(0);
          }
          node=getnod();
          if (*nxtcmd == ' ') {
               nxtcmd++;
          }
          start=nxtcmd;
     }
     else {
          nxtcmd=start;
          cncwrd();
     }
     switch (cmd) {
     case PKPAGE:
     case PKREGI:
     case PKACTN:
     case PKSQUE:
          break;
     default:
          if (nomore()) {
               return(0);
          }
     }
     nxtcmd=start;
     sndfnd(cmd,userid,node);
     return(1);
}

void
sndfnd(                            /* send the search for a user           */
int cmd,                           /*   what to do with the user           */
char *userid,
char *node)                        /*   system, or NULL for all            */
{
     struct lookup *lookup;

     putint(cmd);
     switch (cmd) {
     case PKPAGE:
     case PKREGI:
     case PKSQUE:
          break;
     default:
          putstr(iluser->chan);
     }
     putstr(userid);
     if (sndreq(SPLNKS,node,PKFIND)) {
          lookup=(struct lookup *)tskque(newtsk->number)->pkp;
          if (node == NULL) {
               node=mynode;
          }
          stzcpy(lookup->node,node,NODSIZ);
          stzcpy(lookup->typed,userid,UIDSIZ);
          lookup->cmd=cmd;
          movmem(iluser->chan,lookup->chan,CHNSIZ);
          lookup->cmdofs=(int)(nxtcmd-input);
          stzcpy(lookup->input,input,445);
     }
}

int
cnfout(int always)                 /* output, and the conference prompt    */
{
     prf("");
     if (insub(usrnum,INCONF2)) {
          if (always || iluser->curtsk == 0L) {
               prf(cnfpmt);
          }
          outprf(usrnum);
          return(1);
     }
     return(0);
}

int
badwrd(void)                       /* profanity in the input?              */
{
     int level;

     if (!((usrptr->flags&MASTER) ? 1 : 0) && (level=pfnlev(nxtcmd)) > 0) {
          iluser->pfncnt+=level;
          if (iluser->pfncnt > MAXPFN) {
               byenow(TOOPFN);
          }
          else if (iluser->pfncnt > WRNPFN) {
               prfmsg(DISWRN);
          }
          else {
               prfmsg(PFNWRN);
          }
          return(1);
     }
     return(0);
}

int
pfnlev(char *text)                 /* profanity above what is allowed      */
{
     if (pfnalw > 0) {
          return(profan(text)-pfnalw);
     }
     return(0);
}

char *
getnod(void)                       /* Node-ID typed                        */
{
     stzcpy(nodwrd,cncwrd(),NODSIZ);
     return(strupr(nodwrd));
}

char *
getcha(void)                       /* channel typed                        */
{
     stzcpy(chnwrd,cncwrd(),CHNSIZ);
     return(strupr(chnwrd));
}

int
fndchu(char *userid)               /* for cncusr(): user of a channel      */
{
     return(fndchx(0,userid,usrinf.chan,0));
}

int
fndany(char *userid)               /* for cncusr(): any user               */
{
     return(fndusr(0,userid,0));
}

int
fndilu(                            /* find users in the conference         */
int exact,
char *userid,
int invis)                         /*   invisible users too?               */
{
     int count,i,found;

     count=0;
     found=-1;
     for (i=0 ; i < nterms ; i++) {
          if (inilnk(i,invis)) {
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
          setoil(found);
     }
     return(count);
}

int
inilnk(                            /* is this user in the conference?      */
int unum,
int invis)
{
     if (insub(unum,INCONF2)
      && (invis || !(user[unum].flags&INVISB))) {
          setoil(unum);
          return(1);
     }
     return(0);
}

int
fndchx(                            /* find users on a channel              */
int exact,
char *userid,
char *chan,
int invis)
{
     int count,i,found;

     count=0;
     found=-1;
     for (i=0 ; i < nterms ; i++) {
          if (inchan(i,chan,invis)) {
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
          setoil(found);
     }
     return(count);
}

int
inchan(                            /* is this user on a channel?           */
int unum,
char *chan,                        /*   channel, NULL or "" for any        */
int invis)
{
     if (inilnk(unum,invis) && (chan == NULL || *chan == '\0'
      || sameas(othil->chan,chan))) {
          return(1);
     }
     return(0);
}

void
putstr(char *text)                 /* put a text in the next packet        */
{
     int length;

     length=0;
     if (text != NULL) {
          length=strlen(text)+1;
     }
     putdat(text,length);
}

void
putchr(char value)                 /* put a byte in the next packet        */
{
     putdat(&value,sizeof(char));
}

void
putint(int value)                  /* put a number in the next packet      */
{
     putdat((char *)&value,sizeof(int));
}

void
putlng(unsigned long value)        /* put a long in the next packet        */
{
     putdat((char *)&value,sizeof(long));
}

int
putdat(                            /* put data in the next packet          */
char *data,                        /*   NULL for an empty text             */
int length)
{
     if (!putful) {
          if (data == NULL) {
               length=1;
          }
          if (length > 0 && putlen < PDTSIZ) {
               if (putlen+length > PDTSIZ) {
                    length-=putlen+length-PDTSIZ;
                    putful=1;
               }
               if (data == NULL) {
                    putbuf[putlen]='\0';
               }
               else {
                    movmem(data,&putbuf[putlen],length-putful);
               }
               putlen+=length;
               return(1);
          }
          putful=1;
     }
     return(putful == 0);
}

int
getini(struct packet *pkp)         /* start reading the data of a packet   */
{
     getptr=pkp->data;
     getpos=0;
     geterr=0;
     return(getlen=pkp->datlen);
}

int
putpkt(struct packet *pkp)         /* the next packet has the same data    */
{
     putclr();
     movmem(pkp->data,putbuf,putlen=pkp->datlen);
     return(putlen);
}

void
putclr(void)                       /* no data yet                          */
{
     setmem(putbuf,PDTSIZ,0);
     putlen=0;
     putful=0;
}

int
getmor(void)                       /* is there more data?                  */
{
     if (!geterr && getpos < getlen) {
          return(1);
     }
     return(0);
}

char *
getstr(void)                       /* next text of the packet              */
{
     return(getdat(0));
}

char
getchr(void)                       /* next byte of the packet              */
{
     return(*getdat(sizeof(char)));
}

int
getint(void)                       /* next number of the packet            */
{
     return(*(int *)getdat(sizeof(int)));
}

unsigned long
getlng(void)                       /* next long of the packet              */
{
     return(*(long *)getdat(sizeof(long)));
}

char *
getdat(int length)                 /* next data of the packet              */
{
     char *data;

     data=&getptr[getpos];
     if (!geterr) {
          if (length <= 0) {
               length=strlen(data)+1;
          }
          getpos+=length;
          if (getpos > getlen) {
               geterr=1;
               getpos-=length;
          }
     }
     return(data);
}

int
request(                           /* make a request, once at a time       */
char *node,
int cmd)
{
     if (reqpnd(cmd)) {
          return(0);
     }
     return(sndreq(SPLNKS,node,cmd));
}

int
reqpnd(int cmd)                    /* is there such a request already?     */
{
     if (pndtsk(cmd)) {
          prfmsg(NRQPND);
          return(1);
     }
     prfmsg(NRQSNT);
     return(0);
}

int
sndreq(                            /* send a request, make a task of it    */
int mode,
char *node,
int cmd)
{
     int count;

     bldpkt(node,cmd,nxttsk(0),0);
     if ((count=sndpkt(mode,usrnum,outpkp)) > 0) {
          newtsk=addtsk(cmd);
          movmem(outque->chans,newtsk->chans,CHBYTS);
          if (node != NULL) {
               newtsk->flags|=TFNODE;
          }
     }
     return(count);
}

void
sndcmd(                            /* send a packet                        */
int mode,
char *node,
int cmd)
{
     bldpkt(node,cmd,0L,0);
     sndpkt(mode,usrnum,outpkp);
}

int
sndrsp(                            /* send a response                      */
char *node,
unsigned long task,
int flags)
{
     if (task > 0L) {
          bldpkt(node,PKRESP,task,flags);
          return(sndpkt(SPLINK,usrnum,outpkp));
     }
     return(0);
}

int
relay(struct packet *pkp)          /* pass a packet on to the other links  */
{
     if (islink(usrnum,2)) {
          return(sndpkt(SPLNKS,usrnum,pkp));
     }
     return(0);
}

int
sndpkt(                            /* queue a packet, returns # of channels*/
int mode,                          /*   see SPxxxx above                   */
int unum,                          /*   user number it came from           */
struct packet *pkp)
{
     int link;
     int i,count;

     count=0;
     outque=NULL;
     switch (mode) {
     case SPLINK:
          quepkt(unum,pkp);
          if (isrsp(pkp) && tome(pkp)) {
               rspque(outque);
          }
          count++;
          dbgmsg("Packet queue %ld flagged only for channel %X",
                 outque->number,channel[unum]);
          dbgpkt(outque->pkp,"");
          break;
     default:
          if (fndnod(pkp->tonode,0)) {
               link=othusn;
          }
          else {
               link=-1;
          }
          for (i=0 ; i < nterms ; i++) {
               if ((i != unum && wantpk(i,mode,link,pkp))
                || (i == unum && ishere(i,1) && isreq(pkp))) {
                    quepkt(i,pkp);
                    count++;
                    dbgmsg("Packet queue %ld flagged for channel %X",
                           outque->number,channel[i]);
                    dbgpkt(outque->pkp,"");
               }
          }
     }
     putclr();
     return(count);
}

void
quepkt(                            /* queue a packet for a channel         */
int unum,
struct packet *pkp)
{
     if (outque == NULL) {
          outque=newque(pkp);
     }
     outque->chans[channel[unum]/8]|=1<<(7-channel[unum]%8);
}

void
rspque(struct pktque *que)         /* queue a response for one of our users*/
{
     struct packet *pkp;
     struct task *task;

     pkp=que->pkp;
     if ((task=fndtsk(pkp->task)) != NULL) {
          rspchn(pkp,task);
          que->task=task->number;
          if (pkp->flags&PFLAST) {
               lstque(task->number);
          }
     }
}

void
rspchn(                            /* this link has responded              */
struct packet *pkp,
struct task *task)
{
     if (pkp->flags&PFLAST) {
          task->chans[channel[usrnum]/8]&=~(1<<(7-channel[usrnum]%8));
          if (!nochan(task->chans)) {
               pkp->flags&=~PFLAST;
          }
     }
}

int
wantpk(                            /* should this channel get the packet?  */
int unum,
int mode,
int route,
struct packet *pkp)
{
     if (!sqlchd(unum,pkp->cmd)) {
          switch (mode) {
          case SPLINK:
               return(1);
          case SPLNKS:
               if (islink(unum,2)) {
                    return(nodpkt(route,pkp));
               }
               break;
          case SPUSER:
               if (ishere(unum,1)) {
                    return(usrpkt(unum,pkp->cmd));
               }
               break;
          default:
               if (islink(unum,2)) {
                    return(nodpkt(route,pkp));
               }
               if (ishere(unum,1)) {
                    return(usrpkt(unum,pkp->cmd));
               }
          }
     }
     return(0);
}

int
sqlchd(                            /* is this from a squelched user?       */
int unum,
int cmd)
{
     switch (cmd) {
     case PKTEXT:
     case PKWHIS:
     case PKPAGE:
     case PKPGMS:
     case PKACTN:
          if (usrnum != unum && (iluser->flags&ERSQUE)) {
               return(1);
          }
     }
     return(0);
}

int
nodpkt(                            /* does the way go over this link?      */
int route,
struct packet *pkp)
{
     if ((route < 0 || othusn == route) && !tome(pkp) && !othil->errcod) {
          return(1);
     }
     return(0);
}

int
usrpkt(                            /* does this user want such a packet?   */
int unum,
int cmd)
{
     switch (cmd) {
     case PKPAGE:
     case PKSQUE:
          return(1);
     default:
          if (inilnk(unum,1)) {
               return(1);
          }
     }
     return(0);
}

void
bldpkt(                            /* build a packet from the data put     */
char *node,
int cmd,
unsigned long task,
int flags)
{
     setmem(outpkp,sizeof(struct packet),0);
     if (node != NULL) {
          stzcpy(outpkp->tonode,node,NODSIZ);
     }
     stzcpy(outpkp->frnode,mynode,NODSIZ);
     outpkp->cmd=cmd;
     outpkp->task=task;
     outpkp->flags=flags;
     filpkt(outpkp);
}

void
cpypkt(struct packet *pkp)         /* copy a packet, to pass it on         */
{
     movmem(pkp,fwdpkp,sizeof(struct packet));
}

void
filpkt(struct packet *pkp)         /* put the data in a packet             */
{
     movmem(putbuf,pkp->data,pkp->datlen=putlen);
     putclr();
}

struct pktque *
newque(struct packet *pkp)         /* new entry in the packet queue        */
{
     struct pktque *que;
     struct packet *buffer;

     if (npktqs < maxpkq) {
          que=&pktqs[npktqs];
          npktqs++;
          buffer=que->pkp;
     }
     else {
          fatal("Out of packet queue buffers");
     }
     setmem(que,sizeof(struct pktque),0);
     que->pkp=buffer;
     if (pkp != NULL) {
          movmem(pkp,buffer,sizeof(struct packet));
     }
     else {
          setmem(buffer,sizeof(struct packet),0);
     }
     if (++quenum <= 0L) {
          quenum=1L;
     }
     que->number=quenum;
     return(que);
}

struct task *
addtsk(int cmd)                    /* new task for the current user        */
{
     struct task *task;

     if (ntasks < maxtsk) {
          task=&tasks[ntasks];
          ntasks++;
     }
     else {
          fatal("Out of task queue buffers");
     }
     setmem(task,sizeof(struct task),0);
     task->number=nxttsk(1);
     task->orgnum=task->number;
     task->unum=usrnum;
     task->cmd=cmd;
     dbgmsg("Task %ld queued",task->number);
     return(task);
}

struct pktque *
tskque(unsigned long task)         /* queue entry as storage for a task    */
{
     struct pktque *que;

     que=newque(NULL);
     que->task=task;
     que->flags|=QFHOLD;
     dbgmsg("Allocated packet queue %ld for task %ld",que->number,task);
     return(que);
}

unsigned long
nxttsk(int update)                 /* number of the next task              */
{
     unsigned long number;

     number=tsknum;
     if (++number <= 0L) {
          number=1L;
     }
     if (update) {
          tsknum=number;
     }
     return(number);
}

unsigned long
pkthsh(struct packet *pkp)         /* hash of a packet                     */
{
     return(shstxt(pktsiz(pkp)-sizeof(long),(char *)&pkp->pktnum));
}

int
pktsiz(struct packet *pkp)         /* number of bytes of a packet          */
{
     return(pkp->datlen+FLPSIZ);
}

int
islink(                            /* is this channel a link?              */
int unum,
int mode)                          /*   0=any, 1=but not yet up, 2=up      */
{
     if (unum >= 0) {
          if (user[unum].state == ilstt) {
               if (user[unum].substt == LINKED) {
                    if (mode != 1) {
                         setoil(unum);
                         return(1);
                    }
               }
               else if ((ilptr(unum)->flags&ERLINK) && mode != 2) {
                    setoil(unum);
                    return(1);
               }
          }
     }
     return(0);
}

int
ishere(                            /* is this user on-line?                */
int unum,
int invis)
{
     if (usrhere(unum,invis)) {
          othil=ilptr(unum);
          return(1);
     }
     return(0);
}

void
setoil(int unum)                   /* make this the other user             */
{
     setoth(unum);
     othil=ilptr(unum);
}

void
ilkick(void)                       /* every second                         */
{
     int i;

     seconds++;
     inbkg=1;
     setmbk(ilmsg);
     for (i=0 ; i < nterms ; i++) {
          setusr(i);
          if (usrptr->state == ilstt) {
               iluser->contim++;
               if (iluser->timer > 0) {
                    iluser->timer--;
               }
               switch (usrptr->substt) {
               case HDWCON:
               case SERCON:
               case SPXCON:
               case X25CON:
               case AWTQRY:
                    if (iluser->contim > LNKTIM) {
                         hangup("Failed to connect");
                    }
                    break;
               case BGNNEG:
                    if (iluser->contim > LNKTIM && !iluser->errcod) {
                         hangup("Negotiation time-out");
                    }
                    break;
               case LINKED:
                    if (demo) {
                         demtim++;
                         if (iluser->contim/60L > DEMMIN) {
                              hangup("Demo time up");
                         }
                    }
                    if (seconds%15 == 0) {
                         shonod();
                    }
                    break;
               case INCONF2:
                    if (usrptr->flags&INVISB) {
                         if (!(iluser->flags&ERINVI)) {
                              iluser->flags|=ERINVI;
                              telusr(PKUSUT);
                         }
                    }
                    else if (iluser->flags&ERINVI) {
                         iluser->flags&=~ERINVI;
                         telusr(PKUSIN);
                    }
               }
          }
          if (ishere(usrnum,1) && !insub(usrnum,INCONF2)) {
               usrque();
          }
     }
     if (seconds%60 == 0) {
          sesmin();
     }
     tskkck();
     quekck();
     if (bkglog) {
          dbgout(strf(">>> T:%d, P:%d\r",ntasks,npktqs));
          dbgout("\r.........................[ End of background tasks ]"
                 "...........................\r\r");
     }
     inbkg=0;
     bkglog=0;
     rtkick(1,ilkick);
}

void
sesmin(void)                       /* every minute: the auto-sessions      */
{
     int hour;
     struct autoses *ses;
     int sesnum,i;

     if (!demo) {
          usrnum=-1;
          hour=(dostime()>>11)&0x1F;
          for (sesnum=1 ; sesnum <= NUMSES ; sesnum++) {
               ses=&sesfil->ses[sesnum-1];
               if (seslnk(sesnum,0)) {
                    setusr(othusn);
                    if (usrptr->substt == LINKED && ses->minuts > 0
                     && ses->countr <= 0) {
                         hangup("Time allotted for Auto-session is up");
                    }
               }
               else if (ses->countr) {
                    sesdia(sesnum,0);
               }
               else {
                    for (i=0 ; i < 24 ; i++) {
                         if (i == hour && ses->hours[i] == 'X') {
                              ses->hours[i]='x';
                              sesdia(sesnum,1);
                              break;
                         }
                    }
               }
               if (ses->countr > 0) {
                    ses->countr--;
               }
          }
     }
}

int
seslnk(                            /* is there a link for an auto-session? */
int sesnum,
int mode)
{
     int i;

     for (i=0 ; i < nterms ; i++) {
          if (islink(i,mode) && othil->sesnum == sesnum) {
               return(1);
          }
     }
     return(0);
}

void
dbgmsg(char *fmt,...)              /* debug message                        */
{
     char *text,*chan;
     va_list args;

     if (dbgon(2)) {
          va_start(args,fmt);
          text=vstrf(fmt,args);
          if (usrnum >= 0 && usrnum < nterms) {
               chan=strf("%02X",channel[usrnum]);
          }
          else {
               chan="--";
          }
          if (inbkg && !bkglog) {
               dbgout("\r........................[ Beginning background tasks ]"
                      ".........................\r\r");
               bkglog=1;
          }
          dbgout(strf("*DEBUG* (%s): %s\r",chan,text));
     }
}

int
dbgon(int level)                   /* are there messages of this level?    */
{
     if (dbglvl >= level || logfil != NULL) {
          return(1);
     }
     return(0);
}

void
dbgout(char *text)                 /* text to the debug user and the log   */
{
     if (dbgusr >= 0 && dbglvl == 2) {
          btuxmt(dbgusr,text);
     }
     if (logfil != NULL) {
          stpans(text);
          fprintf(logfil,text);
     }
}

void
tskkck(void)                       /* every second: the tasks              */
{
     struct task *task;
     int i;

     for (i=0 ; i < ntasks ; i++) {
          task=&tasks[i];
          if (task->number > 0L && !nochan(task->chans)) {
               if (++task->age >= tskexp) {
                    tskout(i);
               }
          }
          if (task->number == 0L) {
               dbgmsg("Deleting task %ld (%d of %d)",task->orgnum,i,ntasks);
               if (--ntasks > 0) {
                    movmem(&tasks[ntasks],&tasks[i],sizeof(struct task));
                    i--;
               }
          }
     }
}

void
tskout(int i)                      /* no more responses for a task         */
{
     struct task *task;

     task=&tasks[i];
     clrchn(task->chans);
     if (islink(task->unum,0)) {
          bldpkt(othil->node,PKRESP,task->client,PFLAST|PFABRT);
          sndpkt(SPLINK,othusn,outpkp);
          clrtsk(i);
     }
     else {
          bldpkt(mynode,PKRESP,task->number,PFLAST|PFABRT);
          sndpkt(SPLINK,task->unum,outpkp);
     }
}

void
quekck(void)                       /* every second: the packet queue       */
{
     struct pktque *que;
     struct packet *pkp;
     int i;

     for (i=0 ; i < npktqs ; i++) {
          que=&pktqs[i];
          if ((que->flags&QFHOLD) && fndtsk(que->task) == NULL) {
               que->flags&=~QFHOLD;
          }
          if (quedun(&pktqs[i])) {
               dbgmsg("Deleting packet queue %ld (%d of %d)",
                      pktqs[i].number,i,npktqs);
               if (--npktqs > i) {
                    pkp=pktqs[i].pkp;
                    movmem(&pktqs[i+1],&pktqs[i],
                           (npktqs-i)*sizeof(struct pktque));
                    pktqs[npktqs].pkp=pkp;
                    i--;
               }
          }
     }
}

int
quedun(struct pktque *que)         /* is this entry no longer needed?      */
{
     if (que->flags&QFHOLD) {
          return(0);
     }
     return(nochan(que->chans));
}

void
usrque(void)                       /* show a user the packets that wait    */
{
     struct pktque *que;
     int i;

     clrprf();
     if (btuoba(usrnum) >= BUFHLF) {
          for (i=0 ; i < npktqs ; i++) {
               que=&pktqs[i];
               if (quechn(que) && quenow(que)) {
                    dbgmsg("Processing user packet queue %ld for channel %X",
                           que->number,channel[usrnum]);
                    dbgpkt(que->pkp,"");
                    route(que->pkp);
                    que->chans[channel[usrnum]/8]
                         &=~(1<<(7-channel[usrnum]%8));
                    if (btuoba(usrnum) < BUFHLF) {
                         break;
                    }
               }
          }
          if (i == npktqs) {
               iluser->curtsk=0L;
          }
     }
     if (prfptr != prfbuf && *prfbuf != '\0' && !cnfout(0)) {
          othusn=usrnum;
          injoth();
     }
     clrprf();
}

int
quenow(struct pktque *que)         /* is it this one's turn on the screen? */
{
     if (iluser->curtsk > 0L) {
          if (que->task == iluser->curtsk) {
               if (que->pkp->flags&PFLAST) {
                    iluser->curtsk=0L;
               }
               return(1);
          }
          return(0);
     }
     if (que->task > 0L) {
          if (que->flags&QFTASK) {
               if (!(que->pkp->flags&PFLAST)) {
                    iluser->curtsk=que->task;
               }
               return(1);
          }
          return(0);
     }
     return(1);
}

void
usrpk(struct packet *pkp)          /* show a packet to the current user    */
{
     switch (pkp->cmd) {
     case PKLINK:
          prfmsg(NETCON,pkp->frnode);
          break;
     case PKUNLK:
          prfmsg(NETDIS,pkp->frnode);
          break;
     case PKUSIN:
     case PKUSUT:
          joipkt(pkp);
          break;
     case PKCHLV:
     case PKCHJN:
          swipkt(pkp);
          break;
     case PKTEXT:
          msgpkt(pkp);
          break;
     case PKWHIS:
          whspkt(pkp);
          break;
     case PKPAGE:
          pagpkt(pkp);
          break;
     case PKPGMS:
          dmspkt(pkp);
          break;
     case PKACTN:
          actpkt(pkp);
          break;
     case PKSQUE:
          sqlpkt(pkp);
          break;
     }
}

void
sqlpkt(struct packet *pkp)         /* a user is squelched                  */
{
     getini(pkp);
     othinf.userid=getstr();
     othinf.node=getstr();
     usrinf.userid=getstr();
     usrinf.chan=getstr();
     if (!geterr) {
          usrinf.node=pkp->frnode;
          if (isme(&othinf)) {
               iluser->flags|=ERSQUE;
          }
     }
}

void
actpkt(struct packet *pkp)         /* a user does an action                */
{
     char *text,*param;
     int flags;

     getini(pkp);
     flags=getint();
     othinf.userid=getstr();
     othinf.node=getstr();
     othinf.sex=getchr();
     usrinf.userid=getstr();
     usrinf.sex=getchr();
     usrinf.chan=getstr();
     text=getstr();
     param=getstr();
     if (!geterr && inchan(usrnum,usrinf.chan,0)) {
          usrinf.node=pkp->frnode;
          if (flags&AFPRIV) {
               if (isme(&othinf)) {
                    prfmsg(PACTTMP,expact(flags,text,param));
               }
          }
          else {
               prfmsg(ACTTMP,expact(flags,text,param));
          }
     }
}

void
dmspkt(struct packet *pkp)         /* a user pages someone, with a message */
{
     char *text;

     getini(pkp);
     othinf.userid=getstr();
     othinf.node=getstr();
     usrinf.userid=getstr();
     usrinf.chan=getstr();
     text=getstr();
     if (!geterr && inchan(usrnum,usrinf.chan,0)) {
          if (isme(&othinf)) {
               othinf.userid="you";
          }
          usrinf.node=pkp->frnode;
          prfmsg(DMSFMU,text);
     }
}

void
rsppkt(struct packet *pkp)         /* response to a request of this user   */
{
     if (pkp->flags&PFNONE) {
          if ((pkp->flags&PFLAST) && !(rsptsk->flags&TFRESP)) {
               prfmsg(NXNODE,pkp->frnode);
          }
     }
     else if (pkp->flags&PFABRT) {
          prfmsg(TABORT);
     }
     else {
          rsptsk->flags|=TFRESP;
          switch (rsptsk->cmd) {
          case PKFIND:
               fndrsp(pkp);
               break;
          case PKSCAN:
               scnrsp(pkp);
               break;
          case PKCHAN:
               chnrsp(pkp);
               break;
          case PKUSRS:
               usrrsp(pkp);
               break;
          case PKNETS:
          case PKNETD:
               netrsp(pkp);
               break;
          case PKREGI:
               regrsp(pkp);
               break;
          case PKPING:
               pngrsp(pkp);
               break;
          }
          if (pkp->flags&PFLAST) {
               switch (rsptsk->cmd) {
               case PKFIND:
                    fnddun();
                    break;
               case PKSCAN:
                    scndun();
                    break;
               case PKCHAN:
                    chndun();
                    break;
               case PKNETS:
                    prfmsg(NIFFTR);
                    break;
               case PKUSRS:
                    bbsinf.node=pkp->frnode;
                    prfmsg((rsptsk->flags&TFNODE) ? USLFTN : USLFTR,
                           rsptsk->count);
                    break;
               }
          }
     }
}

void
pngrsp(struct packet *pkp)         /* response to a ping                   */
{
     char *node;
     int nlinks;
     long ticks,hundth,minute,second,rest;

     bbsinf.node=pkp->frnode;
     getini(pkp);
     nlinks=getint();
     node=getstr();
     ticks=getlng();
     hundth=1000L*ticks/182L;
     rest=hundth%100L;
     second=hundth/100L;
     minute=second/60L;
     second-=60L*minute;
     if (++rsptsk->count == 1) {
          prfmsg(PNGHDR2);
     }
     prfmsg(PNGRSP2,node,nlinks,
            strf("%ld:%02ld.%02ld",minute,second,rest));
}

void
fndrsp(struct packet *pkp)         /* response to a search                 */
{
     char sex;
     char *userid;
     long flags;
     struct lookup *lookup;
     struct pktque *que;
     int nfound,length;

     if ((que=hldque(rsptsk->number)) != NULL) {
          if (!getini(pkp)) {
               return;
          }
          lookup=(struct lookup *)que->pkp;
          if ((nfound=getint()) <= 0) {
               return;
          }
          length=getint();
          userid=getstr();
          sex=getchr();
          flags=getlng();
          if (lookup->length < length) {
               lookup->nfound=nfound;
               lookup->length=length;
               stzcpy(lookup->userid,userid,UIDSIZ);
               stzcpy(lookup->node,pkp->frnode,NODSIZ);
               lookup->sex=sex;
               lookup->flags=flags;
          }
          else if (lookup->length == length) {
               lookup->nfound+=nfound;
          }
          if (lookup->nfound <= 1) {
               return;
          }
     }
     pkp->flags|=PFLAST;
}

void
fnddun(void)                       /* search is done: do it to the user    */
{
     char *node,*start;
     struct lookup *lookup;
     int from;

     if ((lookup=getlkp(rsptsk->number)) != NULL) {
          stzcpy(input,lookup->input,INPSIZ);
          parsin();
          rstrin();
          nxtcmd=&input[lookup->cmdofs];
          usrinf.node=lookup->node;
          usrinf.userid=lookup->userid;
          usrinf.chan=lookup->chan;
          switch (lookup->nfound) {
          case 0:
               switch (lookup->cmd) {
               case PKREGI:
                    if (rsptsk->flags&TFNODE) {
                         putstr(lookup->typed);
                         sndreq(SPLNKS,lookup->node,lookup->cmd);
                         break;
                    }
               case PKPAGE:
               case PKSQUE:
                    prfmsg((rsptsk->flags&TFNODE) ? NONUOL : NOSUOL,
                           lookup->typed);
                    break;
               default:
                    prfmsg((rsptsk->flags&TFNODE) ? NONUOC : NOSUOC,
                           lookup->typed);
               }
               break;
          case 1:
               if (!(rsptsk->flags&TFNODE)) {
                    nxtcmd+=lookup->length;
                    if (*nxtcmd == ' ') {
                         nxtcmd++;
                    }
                    start=nxtcmd;
                    if (nomore()) {
                         switch (lookup->cmd) {
                         case PKWHIS:
                         case PKPGMS:
                              cmdmsg(INVCMF);
                              return;
                         }
                    }
                    nxtcmd=start;
               }
               node=NULL;
               switch (lookup->cmd) {
               case PKSQUE:
                    if (lookup->flags&MASTER) {
                         prfmsg(NSQSOP);
                         return;
                    }
               case PKWHIS:
               case PKPAGE:
               case PKREGI:
                    node=lookup->node;
                    break;
               case PKACTN:
                    othinf.node=lookup->node;
                    othinf.userid=lookup->userid;
                    othinf.sex=lookup->sex;
                    prvact();
                    return;
               }
               switch (lookup->cmd) {
               case PKREGI:
                    putstr(lookup->userid);
                    sndreq(SPLNKS,node,lookup->cmd);
                    break;
               default:
                    putstr(lookup->userid);
                    putstr(lookup->node);
                    putstr(usaptr->userid);
                    putstr(lookup->chan);
                    putstr(nxtcmd);
                    bldpkt(node,lookup->cmd,0L,0);
                    if (sameas(lookup->node,mynode)
                     && sameas(lookup->userid,usaptr->userid)) {
                         from=-1;
                    }
                    else {
                         from=usrnum;
                    }
                    sndpkt(SPALL,from,outpkp);
               }
               switch (lookup->cmd) {
               case PKWHIS:
                    stzcpy(iluser->whsuid,lookup->userid,UIDSIZ);
                    stzcpy(iluser->whsnod,lookup->node,NODSIZ);
                    prfmsg(WHSSNT);
                    break;
               case PKPGMS:
                    prfmsg(DMSSNT);
                    break;
               case PKPAGE:
                    prfmsg(PAGSNT);
                    break;
               case PKSQUE:
                    prfmsg(USRSQL);
                    break;
               }
               break;
          default:
               lookup->typed[lookup->length]='\0';
               switch (lookup->cmd) {
               case PKPAGE:
               case PKREGI:
               case PKSQUE:
                    prfmsg(AMBIGU,lookup->typed);
                    break;
               default:
                    prfmsg(CAMBIG,lookup->typed);
               }
          }
     }
}

void
scnrsp(struct packet *pkp)         /* users on this channel                */
{
     char *userid;

     getini(pkp);
     while (getmor()) {
          userid=getstr();
          if (!sameas(mynode,pkp->frnode) || !sameas(userid,usaptr->userid)) {
               if (rsptsk->count > 0) {
                    usrinf.userid=rsptsk->info.text;
                    usrinf.node=&rsptsk->info.text[strlen(usrinf.userid)+1];
                    if (rsptsk->count == 1) {
                         prfmsg(FSTCHU);
                    }
                    else {
                         prfmsg(NXTCHU);
                    }
               }
               stzcpy(rsptsk->info.text,userid,UIDSIZ);
               stzcpy(&rsptsk->info.text[strlen(userid)+1],pkp->frnode,NODSIZ);
               rsptsk->count++;
          }
     }
}

void
scndun(void)                       /* no more users on this channel        */
{
     if (rsptsk->count > 0) {
          usrinf.userid=rsptsk->info.text;
          usrinf.node=&rsptsk->info.text[strlen(usrinf.userid)+1];
          switch (rsptsk->count) {
          case 1:
               prfmsg(ONECHU);
               break;
          case 2:
               prfmsg(TWOCHU);
               break;
          default:
               prfmsg(SEVCHU);
          }
     }
     else {
          prfmsg(UONCHU);
     }
}

int
isme(struct person *person)        /* is that the current user?            */
{
     if (sameas(person->node,mynode)
      && sameas(person->userid,usaptr->userid)) {
          return(1);
     }
     return(0);
}

void
chnrsp(struct packet *pkp)         /* list of the users of a channel       */
{
     lstrsp(pkp,SCNHDR,SCNLIN);
}

void
usrrsp(struct packet *pkp)         /* list of the users of a system        */
{
     lstrsp(pkp,USLHDR,USLLIN);
}

void
lstrsp(                            /* list of users                        */
struct packet *pkp,
int header,
int msgnum)
{
     getini(pkp);
     usrinf.node=pkp->frnode;
     do {
          usrinf.userid=getstr();
          usrinf.name=getstr();
          usrinf.city=getstr();
          usrinf.sex=toupper(getchr());
          usrinf.age=getchr();
          usrinf.baud=getint();
          usrinf.minuts=getint();
          usrinf.class=getstr();
          usrinf.loc=getstr();
          usrinf.chan=getstr();
          if (geterr) {
               return;
          }
          if (++rsptsk->count == 1) {
               prfmsg(header);
          }
          prfmsg(msgnum);
     } while (getmor());
}

void
chndun(void)                       /* no more users of the channel         */
{
     char *chan;

     if (*(chan=rsptsk->info.text) == '\0') {
          chan=NULL;
     }
     if (rsptsk->count > 0) {
          prfmsg(chan != NULL ? CHNTOT : SCNTOT,rsptsk->count,
                 rsptsk->info.text);
     }
     else {
          prfmsg(chan != NULL ? NOUCHN : NOUSCN,chan);
     }
}

void
netrsp(struct packet *pkp)         /* list of systems, or details          */
{
     getini(pkp);
     bbsinf.name=getstr();
     bbsinf.city=getstr();
     bbsinf.nusers=getint();
     bbsinf.ncnfus=getint();
     bbsinf.nlines=getint();
     bbsinf.contim=getlng();
     if (rsptsk->cmd == PKNETD) {
          bbsinf.svcdsc=getstr();
     }
     if (!geterr) {
          bbsinf.node=pkp->frnode;
          if (rsptsk->cmd == PKNETD) {
               prfmsg(NIFDET);
               pkp->flags|=PFLAST;
          }
          else {
               if (++rsptsk->count == 1) {
                    prfmsg(NIFHDR);
               }
               prfmsg(NIFLIN);
          }
     }
}

void
regrsp(struct packet *pkp)         /* Registry of Users entry              */
{
     rsptsk->count++;
     if (getini(pkp)) {
          if (rsptsk->count == 1) {
               prfmsg(REGUSR,pkp->data);
          }
          else {
               prf(pkp->data);
          }
     }
     else {
          pkp->flags|=PFLAST;
          if (rsptsk->count == 1) {
               prfmsg(REGNAV,pkp->frnode);
          }
     }
}

int
sndok(void)                        /* has all output been sent?            */
{
     if (btuoba(usrnum) >= (islink(usrnum,0) ? outbsz/2-1 : outbsz-1)) {
          return(1);
     }
     return(0);
}

void
sndlnk(struct pktque *que)         /* send a packet over the link          */
{
     char value,data;
     char *text;
     char carry;
     int shift;
     struct packet *pkp;
     int i,length;

     if (!retry()) {
          pkp=que->pkp;
          pkp->pktnum=iluser->sndnum;
          pkp->hashv=pkthsh(pkp);
          text=(char *)pkp;
          length=pktsiz(pkp);
          setio(IOSENT);
          sndchr(ILSTX,1);
          if (iluser->flags&ER7BIT) {
               shift=0;
               carry=0;
               i=0;
               iluser->rawcnt=0;
               while (i < length) {
                    data=text[i];
                    value=carry<<(6-shift);
                    shift+=2;
                    if (shift > 6) {
                         shift=0;
                         carry=0;
                    }
                    else {
                         carry=data&lowbit(shift);
                         value|=data>>shift;
                         i++;
                    }
                    value|=0x40;
                    btuxct(usrnum,1,&value);
                    iluser->rawbuf[iluser->rawcnt++]=value;
               }
               value=carry<<(6-shift);
               value|=0x40;
               btuxct(usrnum,1,&value);
               iluser->rawbuf[iluser->rawcnt++]=value;
          }
          else {
               btuxct(usrnum,length,text);
          }
          iluser->sndque=que->number;
          dbgmsg("Sending packet queue %ld on channel %X...",que->number,
                 channel[usrnum]);
          dbgpkt(pkp,"");
          dbgraw((char *)pkp,pktsiz(pkp));
     }
}

char
lowbit(int count)                  /* mask with the lowest bits set        */
{
     char mask;
     int i;

     mask=0;
     for (i=0 ; i < count ; i++) {
          mask|=1<<i;
     }
     return(mask);
}

int
retry(void)                        /* count a try, hang up after too many  */
{
     if (iluser->ntries++ < MAXTRY) {
          return(0);
     }
     if (iluser->flags&ERTIME) {
          hangup("No response from node");
     }
     else {
          hangup("Communication failure");
     }
     return(1);
}

void
dbgpkt(                            /* debug message about a packet         */
struct packet *pkp,
char *text)
{
     dbgmsg("%-10.10s packet #%ld - %3s,%-3s C:%-2d T:%-2ld F:%d (%d bytes)",
            text,pkp->pktnum,pkp->tonode,pkp->frnode,pkp->cmd,pkp->task,
            pkp->flags,pktsiz(pkp));
}

struct pktque *
hldque(unsigned long task)         /* queue entry held for a task          */
{
     struct pktque *que;
     int i;

     if (task > 0L) {
          for (i=0 ; i < npktqs ; i++) {
               que=&pktqs[i];
               if (que->task == task && (que->flags&QFHOLD)) {
                    return(que);
               }
          }
     }
     return(NULL);
}

struct pktque *
nxtque(void)                       /* next packet for this channel         */
{
     struct pktque *que;
     int i;

     for (i=0 ; i < npktqs ; i++) {
          que=&pktqs[i];
          if (quechn(que)) {
               return(que);
          }
     }
     return(NULL);
}

int
quechn(struct pktque *que)         /* is it for this channel?              */
{
     if (!(que->flags&QFHOLD)
      && (que->chans[channel[usrnum]/8]&(1<<(7-channel[usrnum]%8)))) {
          return(1);
     }
     return(0);
}

struct task *
fndtsk(unsigned long number)       /* find a task                          */
{
     int i;

     if (number > 0L) {
          for (i=0 ; i < ntasks ; i++) {
               if (tasks[i].number == number) {
                    return(&tasks[i]);
               }
          }
     }
     dbgmsg("Unable to locate task %ld",number);
     return(NULL);
}

int
clrusr(void)                       /* forget all about the current user    */
{
     struct task *task;
     int i,count;

     count=0;
     for (i=0 ; i < ntasks ; i++) {
          task=&tasks[i];
          if (task->number > 0L) {
               if (task->unum == usrnum) {
                    clrtsk(i);
                    count++;
               }
               else if (task->chans[channel[usrnum]/8]
                       &(1<<(7-channel[usrnum]%8))) {
                    task->chans[channel[usrnum]/8]
                         &=~(1<<(7-channel[usrnum]%8));
                    if (nochan(task->chans)) {
                         tskout(i);
                    }
               }
          }
     }
     ackque(0L);
     return(count);
}

void
deltsk(unsigned long number)       /* a task is done                       */
{
     int i;

     if (number > 0L) {
          for (i=0 ; i < ntasks ; i++) {
               if (tasks[i].number == number) {
                    clrtsk(i);
                    return;
               }
          }
     }
}

void
clrtsk(int i)                      /* clear a task                         */
{
     struct task *task;

     task=&tasks[i];
     dbgmsg("Clearing task %ld",task->number);
     clrque(task->number);
     task->number=0L;
}

void
clrque(unsigned long task)         /* clear the entries held for a task    */
{
     struct pktque *que;
     int i;

     if (task > 0L) {
          for (i=0 ; i < npktqs ; i++) {
               que=&pktqs[i];
               if (que->task == task) {
                    dbgmsg("Clearing packet queue %ld allocated for task %ld",
                           que->number,task);
                    que->flags&=~QFHOLD;
                    if (!(que->flags&QFTASK)) {
                         clrchn(que->chans);
                    }
               }
          }
     }
}

void
ackque(unsigned long number)       /* this channel has the packet          */
{
     struct pktque *que;
     int i;

     for (i=0 ; i < npktqs ; i++) {
          que=&pktqs[i];
          if (quechn(que) && (number == 0L || que->number == number)) {
               que->chans[channel[usrnum]/8]&=~(1<<(7-channel[usrnum]%8));
               if (number > 0L) {
                    return;
               }
          }
     }
}

void
setio(int iostt)                   /* set the state of the link protocol   */
{
     if (iluser->flags&ERPKTC) {
          iostt=IOSENT;
     }
     if ((iluser->iostt=iostt) == IOIDLE) {
          iluser->timer=0;
     }
     else {
          iluser->timer=WAITIM;
     }
     iluser->ipbcnt=0;
     iluser->flags&=~ERPKTC;
     iluser->bits=0;
     iluser->carry=0;
     iluser->nrecvd=0;
     iluser->rawcnt=0;
}

int
script(void)                       /* next line of the script file         */
{
     char *word;
     int time;

     if (iluser->fp == NULL) {
          screrr("Unable to continue");
          return(0);
     }
     if (iluser->timer > 0) {
          if (!(iluser->flags&ERWAIT) || !(iluser->flags&ERFOUN)) {
               return(1);
          }
          iluser->timer=0;
     }
     if (iluser->flags&ERWAIT) {
          iluser->flags&=~ERWAIT;
          if (!(iluser->flags&ERFOUN)) {
               if (!gotolb(iluser->label)) {
                    screrr(strf("WAITFOR label \"%s\" not found",
                                iluser->label));
                    return(0);
               }
          }
          iluser->flags&=~ERFOUN;
     }
     if ((word=scrwrd(SCRWRD)) == NULL || sameas(word,"exit")) {
          clsfil(&iluser->fp);
          setsub(AWTQRY);
          iluser->contim=0L;
     }
     else if (sameas(word,"audit")) {
          if ((word=scrwrd(SCRTXT)) == NULL) {
               screrr("Nothing to report to Audit Trail");
               return(0);
          }
          shocst("IL: Script File Report","%.62s",word);
     }
     else if (sameas(word,"goto")) {
          if ((word=scrwrd(SCRWRD)) == NULL) {
               screrr("No label for GOTO");
               return(0);
          }
          stzcpy(iluser->label,strf(":%s",word),9);
          if (!gotolb(iluser->label)) {
               screrr(strf("GOTO label \"%s\" not found",iluser->label));
               return(0);
          }
     }
     else if (sameas(word,"hangup")) {
          hangup("Script hangup");
          return(0);
     }
     else if (sameas(word,"pause")) {
          if ((word=scrwrd(SCRWRD)) == NULL || !isdigit(*word)
           || (time=atoi(word)) < 1) {
               screrr("Bad PAUSE time");
               return(0);
          }
          iluser->timer=time;
     }
     else if (sameas(word,"send")) {
          if ((word=scrwrd(SCRTXT)) == NULL) {
               screrr("Nothing to SEND");
               return(0);
          }
          ctrls(word);
          btuxct(usrnum,strlen(word),word);
     }
     else if (sameas(word,"waitfor")) {
          if ((word=scrwrd(SCRWRD)) == NULL || !isdigit(*word)
           || (time=atoi(word)) < 1) {
               screrr("Bad WAITFOR time");
               return(0);
          }
          iluser->timer=time;
          if ((word=scrwrd(SCRWRD)) == NULL) {
               screrr("Bad WAITFOR label");
               return(0);
          }
          stzcpy(iluser->label,strf(":%s",word),9);
          if ((word=scrwrd(SCRTXT)) == NULL) {
               screrr("Nothing to WAITFOR");
               return(0);
          }
          ctrls(word);
          stzcpy(iluser->ipbuf,word,INPSIZ);
          iluser->ipbcnt=0;
          iluser->flags|=ERWAIT;
     }
     else if (*word != ':') {
          screrr(strf("Bad command \"%s\"",word));
          return(0);
     }
     return(1);
}

void
ctrls(char *text)                  /* replace ^A and so on                 */
{
     while (*text != '\0') {
          if (*text == '^' && isalpha(text[1])) {
               movmem(&text[1],text,strlen(text));
               *text=toupper(*text)-'@';
          }
          text++;
     }
}

int
gotolb(char *label)                /* go to a label in the script file     */
{
     char *word;

     if (fseek(iluser->fp,0L,SEEK_SET)) {
          screrr("fseek error");
          return(0);
     }
     while ((word=scrwrd(SCRWRD)) != NULL) {
          if (sameas(label,word)) {
               return(1);
          }
     }
     return(0);
}

void
screrr(char *text)                 /* error in the script file             */
{
     clsfil(&iluser->fp);
     hangup(strf("Script Error: %s",text));
}

char *
scrwrd(int whole)                  /* next word of the script file         */
{
     return(gettok(iluser->fp,whole));
}

char *
gettok(                            /* next word of a file, NULL at the end */
FILE *fp,
int whole)                         /*   take a text in quotes?             */
{
     int last,commnt,leadin;
     int length,quoted,c;

     length=0;
     leadin=1;
     quoted=0;
     commnt=0;
     last=0;
     while ((c=fgetc(fp)) != EOF && length < INPSIZ) {
          if (!(leadin && isspace(c))) {
               leadin=0;
               if (commnt) {
                    if (c == '\r' || c == '\n') {
                         commnt=0;
                         leadin=1;
                    }
               }
               else if (c == ';' && !quoted) {
                    commnt=1;
               }
               else {
                    if (isspace(c) && !quoted) {
                         break;
                    }
                    if (c == '"' && whole) {
                         if (last == '\\') {
                              length--;
                         }
                         else {
                              if (quoted) {
                                   break;
                              }
                              quoted=1;
                              c=0;
                         }
                    }
                    if (c) {
                         toktxt[length++]=c;
                    }
               }
          }
          last=c;
     }
     toktxt[length]='\0';
     if (toktxt[0] == '\0') {
          return(NULL);
     }
     return(toktxt);
}

void
linkcy(void)                       /* cycle of a link                      */
{
     struct pktque *que;

     switch (usrptr->substt) {
     case PRCSCR:
          if (script()) {
               lnkinp();
          }
          break;
     case SERCON:
     case SPXCON:
     case X25CON:
          break;
     default:
          switch (iluser->iostt) {
          case IOSENT:
          case IOLEAD:
          case IODATA:
               if (iluser->timer > 0) {
                    lnkinp();
                    break;
               }
               switch (iluser->iostt) {
               case IOSENT:
                    dbgmsg("Send time-out");
                    break;
               case IOLEAD:
               case IODATA:
                    dbgmsg("Receive time-out");
                    dbgraw(iluser->ipbuf,iluser->ipbcnt);
                    break;
               }
               iluser->flags|=ERTIME;
               setio(IOIDLE);
          case IOIDLE:
               if (!lnkinp() && sndok()) {
                    if ((que=nxtque()) != NULL) {
                         sndlnk(que);
                    }
                    else {
                         lnkerr();
                    }
               }
               break;
          }
     }
     btuinj(usrnum,CYCLE);
}

void
lnkerr(void)                       /* hang up when the link is refused     */
{
     switch (iluser->errcod) {
     case 1:
          hangup("Negotiation data error");
          break;
     case 2:
          hangup("Incompatible software version");
          break;
     case 3:
          hangup("Duplicate Node-ID on network");
          break;
     case 4:
          hangup("Node-ID is blocked");
          break;
     }
}

int
lnkinp(void)                       /* handle the bytes that have come in   */
{
     char c,value;
     char *buffer,*text;
     int count;
     int done,length;

     done=0;
     count=0;
     buffer=iluser->ipbuf;
     while (!done && btuica(usrnum,&c,1)) {
          count++;
          switch (usrptr->substt) {
          case PRCSCR:
               if (match(c,buffer)) {
                    iluser->flags|=ERFOUN;
                    done=1;
               }
               break;
          case HDWCON:
               if (match(c,"CONNECT")) {
                    linkng();
                    done=1;
               }
               break;
          case AWTQRY:
               if (match(c,hello)) {
                    if (iluser->flags&ER7BIT) {
                         text=reply7;
                    }
                    else {
                         text=reply8;
                    }
                    btuxct(usrnum,strlen(text),text);
                    setsub(BGNNEG);
                    done=1;
               }
               break;
          default:
               switch (iluser->iostt) {
               case IOIDLE:
                    setio(IOLEAD);
               case IOLEAD:
                    if (c == ILSTX) {
                         setio(IODATA);
                    }
                    break;
               case IODATA:
                    if (iluser->flags&ER7BIT) {
                         iluser->rawbuf[iluser->rawcnt++]=c;
                         c&=lowbit(6);
                         value=iluser->carry<<iluser->bits;
                         iluser->carry=c&lowbit(6-iluser->bits);
                         value|=c>>(6-iluser->bits);
                         buffer[iluser->ipbcnt]=value;
                         if (iluser->bits > 0) {
                              iluser->ipbcnt++;
                         }
                         iluser->bits+=2;
                         if (iluser->bits > 6) {
                              iluser->bits=0;
                         }
                         if (++iluser->nrecvd < len7bt(FLPSIZ)) {
                              break;
                         }
                         length=len7bt(pktsiz((struct packet *)iluser->ipbuf));
                         if (length <= len7bt(PKTSIZ)
                          && iluser->nrecvd < length) {
                              break;
                         }
                    }
                    else {
                         buffer[iluser->ipbcnt++]=c;
                         if (iluser->ipbcnt < FLPSIZ) {
                              break;
                         }
                         length=pktsiz((struct packet *)iluser->ipbuf);
                         if (length <= PKTSIZ && iluser->ipbcnt < length) {
                              break;
                         }
                    }
                    if (!iluser->errcod) {
                         gotpkt();
                    }
                    setio(IOIDLE);
                    done=1;
                    break;
               case IOSENT:
                    if (iluser->ipbcnt == 0) {
                         if (c == ILSTX) {
                              dbgmsg("PPX");
                              iluser->ntries--;
                              setio(IODATA);
                              iluser->flags|=ERPKTC;
                              break;
                         }
                         if (c != ILACK && c != ILNAK) {
                              break;
                         }
                    }
                    buffer[iluser->ipbcnt++]=c;
                    if (buffer[0] != c) {
                         dbgmsg("???");
                    }
                    else {
                         if (iluser->ipbcnt < 3) {
                              break;
                         }
                         iluser->flags&=~ERTIME;
                         if (c == ILACK) {
                              dbgmsg("ACK");
                              ackque(iluser->sndque);
                              if (++iluser->sndnum <= 0L) {
                                   iluser->sndnum=1L;
                              }
                              iluser->ntries=0;
                         }
                         else {
                              dbgmsg("NAK");
                         }
                    }
                    setio(IOIDLE);
                    done=1;
                    break;
               }
          }
     }
     return(count);
}

int
len7bt(int length)                 /* number of 6-bit groups for data      */
{
     int count;

     count=length*8/6;
     if (count*6 < length*8) {
          count++;
     }
     return(count);
}

int
match(                             /* does the input match this text yet?  */
char c,
char *text)
{
     if (toupper(c) != toupper(text[iluser->ipbcnt++])) {
          iluser->ipbcnt=0;
     }
     else if (strlen(text) == iluser->ipbcnt) {
          iluser->ipbcnt=0;
          return(1);
     }
     return(0);
}

void
gotpkt(void)                       /* a packet has come in                 */
{
     struct packet *pkp;

     pkp=(struct packet *)iluser->ipbuf;
     if (goodpk(pkp) && !errpkt(pkp)) {
          if (islink(usrnum,2)) {
               route(pkp);
          }
          else {
               negpkt(pkp);
          }
     }
}

int
errpkt(struct packet *pkp)         /* does the packet end the link?        */
{
     if (pkp->flags&PFDATA) {
          iluser->errcod=1;
     }
     else if (pkp->flags&PFVERS) {
          iluser->errcod=2;
     }
     else if ((pkp->flags&PFDUPE) || sameas(mynode,pkp->frnode)) {
          iluser->errcod=3;
     }
     else if (pkp->flags&PFBLKD) {
          iluser->errcod=4;
     }
     if (iluser->errcod) {
          return(1);
     }
     return(0);
}

void
negpkt(struct packet *pkp)         /* packet of the negotiation            */
{
     if (iluser->flags&ERCALL) {
          switch (pkp->cmd) {
          case PKRESP:
               if (gettsk(pkp)) {
                    if (vfynod(pkp)) {
                         linkup();
                         putinf();
                         sndcmd(SPLINK,iluser->node,PKINFO);
                    }
                    else {
                         bldpkt(pkp->frnode,PKNEGO,0L,pkp->flags);
                         sndpkt(SPLINK,usrnum,outpkp);
                    }
                    deltsk(rsptsk->number);
               }
          }
     }
     else {
          switch (pkp->cmd) {
          case PKHELO:
               putinf();
               sndrsp(pkp->frnode,pkp->task,PFLAST);
               break;
          case PKINFO:
               if (vfynod(pkp)) {
                    linkup();
               }
               break;
          }
     }
}

void
putinf(void)                       /* put the information on this system   */
{
     putstr(ilvers);
     putint(pfnalw);
     putint(cntlnk(usrnum)+1);
     putint(cntusr(usrnum));
}

void
route(struct packet *pkp)          /* where does this packet go?           */
{
     if (isreq(pkp)) {
          dorqst(pkp);
     }
     else if (isrsp(pkp)) {
          dorsp(pkp);
     }
     else if (toall(pkp) || tome(pkp)) {
          if (ishere(usrnum,1)) {
               usrpk(pkp);
          }
          else {
               switch (pkp->cmd) {
               case PKLINK:
               case PKUNLK:
                    lnkpkt(pkp);
                    break;
               case PKUSIN:
               case PKUSUT:
                    nuspkt(pkp);
                    break;
               default:
                    sndpkt(SPALL,usrnum,pkp);
               }
          }
     }
     else {
          relay(pkp);
     }
}

int
isreq(struct packet *pkp)          /* is it a request?                     */
{
     if (pkp->task > 0L && !isrsp(pkp)) {
          return(1);
     }
     return(0);
}

int
isrsp(struct packet *pkp)          /* is it a response?                    */
{
     if (pkp->cmd == PKRESP) {
          return(1);
     }
     return(0);
}

void
dorqst(struct packet *pkp)         /* handle a request                     */
{
     int last;

     last=1;
     if (toall(pkp) || !tome(pkp)) {
          if (fwdreq(pkp)) {
               if (!toall(pkp)) {
                    return;
               }
               last=0;
          }
          else if (!toall(pkp)) {
               bldpkt(pkp->frnode,PKRESP,pkp->task,PFLAST|PFNONE);
               movmem(pkp->tonode,outpkp->frnode,NODSIZ);
               sndpkt(SPLINK,usrnum,outpkp);
               return;
          }
     }
     switch (pkp->cmd) {
     case PKNETS:
     case PKNETD:
          netrqs(pkp);
          break;
     case PKSCAN:
          scnrqs(pkp);
          break;
     case PKCHAN:
          chnrqs(pkp);
          break;
     case PKFIND:
          fndrqs(pkp);
          break;
     case PKUSRS:
          usrrqs(pkp);
          break;
     case PKREGI:
          regrqs(pkp);
          break;
     case PKPING:
          getini(pkp);
          if (islink(usrnum,0)) {
               putint(getint()+1);
               putstr(iluser->node);
          }
          else {
               putint(0);
               putstr(NULL);
          }
          break;
     }
     sndrsp(pkp->frnode,pkp->task,last);
}

int
fwdreq(struct packet *pkp)         /* pass a request on to other systems   */
{
     if (islink(usrnum,0)) {
          cpypkt(pkp);
          if (fwdpkp->cmd == PKPING) {
               getini(fwdpkp);
               putint(getint()+1);
               filpkt(fwdpkp);
          }
          fwdpkp->task=nxttsk(0);
          if (sndpkt(SPLNKS,usrnum,fwdpkp)) {
               newtsk=addtsk(pkp->cmd);
               newtsk->client=pkp->task;
               movmem(outque->chans,newtsk->chans,CHBYTS);
               return(1);
          }
     }
     return(0);
}

void
regrqs(struct packet *pkp)         /* request: Registry of Users           */
{
     char saved[UIDSIZ];
     int i;

     if (regmod) {
          movmem(usaptr->userid,saved,UIDSIZ);
          stzcpy(usaptr->userid,"InterLink",UIDSIZ);
          stzcpy(input,strf("/R %s",pkp->data),INPSIZ);
          parsin();
          for (i=0 ; i < nglobs ; i++) {
               clrprf();
               prfptr=&prfbuf[1];
               if ((*globs[i])()) {
                    prfptr=&prfbuf[1];
                    while (strlen(prfptr) > PDTSIZ-1) {
                         putdat(prfptr,PDTSIZ-1);
                         sndrsp(pkp->frnode,pkp->task,0);
                         prfptr+=PDTSIZ-1;
                    }
                    putstr(prfptr);
                    break;
               }
          }
          clrprf();
          movmem(saved,usaptr->userid,UIDSIZ);
     }
     setmbk(ilmsg);
}

void
netrqs(struct packet *pkp)         /* request: about this system           */
{
     int i,nusers;
     int ncnfus;

     putstr(bbsttl);
     putstr(trmcty(addres2));
     nusers=ncnfus=0;
     for (i=0 ; i < nterms ; i++) {
          if (ishere(i,0)) {
               nusers++;
          }
          if (inilnk(i,0)) {
               ncnfus++;
          }
     }
     putint(nusers);
     putint(ncnfus);
     putint(nterms);
     if (islink(usrnum,0)) {
          putlng(iluser->contim);
     }
     else {
          putlng(-1L);
     }
     if (pkp->cmd == PKNETD) {
          putstr(svcdsc);
     }
}

void
scnrqs(struct packet *pkp)         /* request: who is on this channel?     */
{
     char *chan;
     int start;
     int i,again;

     getini(pkp);
     chan=getstr();
     if (!geterr) {
          for (i=0 ; i < nterms ; i++) {
               if (inchan(i,chan,0)) {
                    do {
                         again=0;
                         start=putlen;
                         putstr(othuap->userid);
                         if (putful) {
                              putlen=start;
                              sndrsp(pkp->frnode,pkp->task,0);
                              again=1;
                         }
                    } while (again);
               }
          }
     }
}

void
chnrqs(struct packet *pkp)         /* request: list the users of a channel */
{
     char *chan;
     int i;

     getini(pkp);
     chan=getstr();
     if (!geterr) {
          for (i=0 ; i < nterms ; i++) {
               if (inchan(i,chan,0)) {
                    putusr(pkp);
               }
          }
     }
}

void
usrrqs(struct packet *pkp)         /* request: list all users              */
{
     int i;

     for (i=0 ; i < nterms ; i++) {
          if (ishere(i,0)) {
               putusr(pkp);
          }
     }
}

void
putusr(struct packet *pkp)         /* put the other user in the response   */
{
     int start;
     int again;

     do {
          again=0;
          start=putlen;
          putstr(othuap->userid);
          putstr(othuap->usrnam);
          putstr(trmcty(othuap->usrad3));
          putchr(othuap->sex);
          putchr(othuap->age);
          putint(othusp->baud);
          putint(othusp->minut4);
          putstr(othuap->curcls);
          putstr(whrusr(othusn));
          putstr(othil->chan);
          if (putful) {
               putlen=start;
               sndrsp(pkp->frnode,pkp->task,0);
               again=1;
          }
     } while (again);
}

char *
trmcty(char *text)                 /* city and state, without the ZIP code */
{
     int i;

     stzcpy(ctytxt,text,50);
     i=strlen(ctytxt);
     while (--i >= 0 && !isalpha(ctytxt[i])) {
          ctytxt[i]='\0';
     }
     return(ctytxt);
}

void
fndrqs(struct packet *pkp)         /* request: look for a user             */
{
     char *name,*chan;
     int found,cmd;

     if (getini(pkp)) {
          switch (cmd=getint()) {
          case PKPAGE:
          case PKREGI:
          case PKSQUE:
               break;
          default:
               chan=getstr();
          }
          nxtcmd=getstr();
          switch (cmd) {
          case PKPAGE:
          case PKREGI:
          case PKSQUE:
               name=cncusr(fndany,&found);
               break;
          default:
               usrinf.chan=chan;
               name=cncusr(fndchu,&found);
          }
          putint(found);
          if (found > 0) {
               putint(strlen(name));
               putstr(othuap->userid);
               putchr(othuap->sex);
               putlng(othusp->flags);
          }
     }
}

int
goodpk(struct packet *pkp)         /* is the packet good? answer it        */
{
     int nbytes;

     nbytes=pktsiz(pkp);
     if (nbytes < FLPSIZ || nbytes > PKTSIZ || iluser->ipbcnt != nbytes
      || pkthsh(pkp) != pkp->hashv) {
          sndchr(ILNAK,3);
          dbgmsg("Bad packet");
          if (nbytes < FLPSIZ) {
               dbgmsg("     ... nbytes < FLPSIZ");
          }
          else if (nbytes > PKTSIZ) {
               dbgmsg("     ... nbytes > PKTSIZ");
          }
          else if (iluser->ipbcnt != nbytes) {
               dbgmsg("     ... iluser->ipbcnt != nbytes");
          }
          else if (pkthsh(pkp) != pkp->hashv) {
               dbgmsg("     ... pkp->hashv != pkthsh(pkp)");
          }
          dbgraw((char *)pkp,iluser->ipbcnt);
          return(0);
     }
     sndchr(ILACK,3);
     addnod(pkp->frnode);
     if (pkp->pktnum > iluser->rcvnum) {
          iluser->rcvnum=pkp->pktnum;
          dbgpkt(pkp,"Received");
          return(1);
     }
     dbgpkt(pkp,"Duplicate");
     return(0);
}

void
dbgraw(                            /* debug message with the bytes         */
char *data,
int length)
{
     char *at;
     int i;

     if (dbgon(3)) {
          at=data;
          clrprf();
          prf("Packet data (%d bytes):\r",length);
          for (i=0 ; i < length ; i++) {
               prf("%02x",at[i]);
               if ((i+1)%26 == 0) {
                    prf("\r");
               }
               else {
                    prf(" ");
               }
          }
          dbgmsg(prfbuf);
          clrprf();
          prf("Raw packet data (%d bytes):\r",iluser->rawcnt);
          for (i=0 ; i < iluser->rawcnt ; i++) {
               prf("%02x",iluser->rawbuf[i]);
               if ((i+1)%26 == 0) {
                    prf("\r");
               }
               else {
                    prf(" ");
               }
          }
          dbgmsg(prfbuf);
          clrprf();
     }
}

void
addnod(char *node)                 /* remember the way to a system         */
{
     if (!sameas(node,mynode) && !fndnod(node,1)) {
          if (nnodes >= NODMAX) {
               nnodes--;
               movmem(&nodes[1],nodes,nnodes*sizeof(struct nodinf));
          }
          stzcpy(nodes[nnodes].node,node,NODSIZ);
          nodes[nnodes].unum=usrnum;
          nnodes++;
     }
}

int
fndnod(                            /* find the way to a system             */
char *node,
int update)                        /*   it is this channel now             */
{
     struct nodinf *info;
     int i;

                                   /* Original: the same test, twice       */
     if (*node != '\0' && node[0] != '\0') {
          for (i=0 ; i < nnodes ; i++) {
               info=&nodes[i];
               if (sameas(node,info->node)) {
                    if (update) {
                         info->unum=usrnum;
                         return(1);
                    }
                    if (islink(info->unum,2)) {
                         return(1);
                    }
               }
          }
     }
     return(0);
}

void
dorsp(struct packet *pkp)          /* handle a response                    */
{
     if (gettsk(pkp)) {
          if (ishere(usrnum,1)) {
               rsppkt(pkp);
               if (pkp->flags&PFLAST) {
                    deltsk(rsptsk->number);
               }
          }
          else {
               if (rsptsk->cmd == PKPING) {
                    getini(pkp);
                    putint(getint());
                    putstr(getstr());
                    putlng(clock()-rsptsk->info.start);
                    filpkt(pkp);
               }
               sndpkt(SPLINK,rsptsk->unum,pkp);
          }
     }
}

int
gettsk(struct packet *pkp)         /* find the task of a response          */
{
     if ((rsptsk=fndtsk(pkp->task)) != NULL) {
          if (rsptsk->client == 0L) {
               return(1);
          }
          dbgmsg("Forwarding response packet for client...");
          rspchn(pkp,rsptsk);
          pkp->task=rsptsk->client;
          sndpkt(SPLINK,rsptsk->unum,pkp);
          if (pkp->flags&PFLAST) {
               deltsk(rsptsk->number);
          }
     }
     return(0);
}

void
lstque(unsigned long task)         /* all responses for a task are there   */
{
     struct pktque *que;
     int i;

     if (task > 0L) {
          for (i=0 ; i < npktqs ; i++) {
               que=&pktqs[i];
               if (que->task == task && !(que->flags&QFHOLD)) {
                    que->flags|=QFTASK;
               }
          }
     }
}

int
nochan(char *chans)                /* is the set of channels empty?        */
{
     int i;

     for (i=0 ; i < CHBYTS ; i++) {
          if (chans[i]) {
               return(0);
          }
     }
     return(1);
}

void
clrchn(char *chans)                /* make a set of channels empty         */
{
     setmem(chans,CHBYTS,0);
}

int
toall(struct packet *pkp)          /* is it for all systems?               */
{
     if (pkp->tonode[0] == '\0') {
          return(1);
     }
     return(0);
}

int
tome(struct packet *pkp)           /* is it for this system?               */
{
     if (sameas(pkp->tonode,mynode)) {
          return(1);
     }
     return(0);
}

void
lnkpkt(struct packet *pkp)         /* a system was linked or disconnected  */
{
     int level,nlinks,nusers;

     if (getini(pkp)) {
          level=getint();
          nlinks=getint();
          nusers=getint();
          if (!geterr) {
               pfnalw=level;
               iluser->nlinks=nlinks;
               iluser->nusers=nusers;
               tellnd(pkp->frnode,pkp->cmd);
          }
     }
}

void
nuspkt(struct packet *pkp)         /* a user came in or went out           */
{
     char *userid,*chan;
     int nlinks,nusers;

     if (getini(pkp)) {
          userid=getstr();
          chan=getstr();
          nlinks=getint();
          nusers=getint();
          if (!geterr) {
               iluser->nlinks=nlinks;
               iluser->nusers=nusers;
               telus2(pkp->frnode,userid,chan,pkp->cmd);
          }
     }
}

void
joipkt(struct packet *pkp)         /* show who came in or went out         */
{
     getini(pkp);
     usrinf.userid=getstr();
     usrinf.chan=getstr();
     if (!geterr && inchan(usrnum,usrinf.chan,1)) {
          usrinf.node=pkp->frnode;
          prfmsg(pkp->cmd == PKUSIN ? USRJNC : USREXC);
     }
}

void
swipkt(struct packet *pkp)         /* show who joins or leaves the channel */
{
     getini(pkp);
     usrinf.userid=getstr();
     usrinf.chan=getstr();
     if (!geterr && inchan(usrnum,usrinf.chan,1)) {
          usrinf.node=pkp->frnode;
          prfmsg(pkp->cmd == PKCHJN ? USRJCH : USRXCH);
     }
}

void
msgpkt(struct packet *pkp)         /* show a message                       */
{
     char *text;

     getini(pkp);
     usrinf.userid=getstr();
     usrinf.chan=getstr();
     text=getstr();
     if (!geterr && pfnlev(text) <= 0 && inchan(usrnum,usrinf.chan,1)) {
          usrinf.node=pkp->frnode;
          prfmsg(MSGFMU,text);
     }
}

void
whspkt(struct packet *pkp)         /* show a whisper                       */
{
     char *text;

     getini(pkp);
     othinf.userid=getstr();
     othinf.node=getstr();
     usrinf.userid=getstr();
     usrinf.chan=getstr();
     text=getstr();
     if (!geterr) {
          usrinf.node=pkp->frnode;
          if (isme(&othinf) && inchan(usrnum,usrinf.chan,0)) {
               prfmsg(WHSFMU,text);
          }
     }
}

void
pagpkt(struct packet *pkp)         /* show a page                          */
{
     char *text;

     getini(pkp);
     othinf.userid=getstr();
     othinf.node=getstr();
     usrinf.userid=getstr();
     usrinf.chan=getstr();
     text=getstr();
     if (!geterr) {
          usrinf.node=pkp->frnode;
          if (isme(&othinf)) {
               if (*text != '\0') {
                    if (*usrinf.chan != '\0') {
                         prfmsg(PMSFMU,text);
                    }
                    else {
                         prfmsg(GPMFMU,text);
                    }
               }
               else if (*usrinf.chan != '\0') {
                    prfmsg(PAGFMU);
               }
               else {
                    prfmsg(GLPFMU);
               }
          }
     }
}

void
sndchr(                            /* send a control character             */
char c,
int count)
{
     int i;

     for (i=0 ; i < count ; i++) {
          btuxct(usrnum,1,&c);
     }
}

int
abttsk(int cmd)                    /* forget requests, returns how many    */
{
     int i;
     int count;

     count=0;
     while ((i=pndtsk(cmd)) > 0) {
          clrtsk(i-1);
          count++;
     }
     return(count);
}

int
pndtsk(int cmd)                    /* find a request of this user (0=any)  */
{
     struct task *task;
     struct lookup *lookup;
     int i;

     for (i=0 ; i < ntasks ; i++) {
          task=&tasks[i];
          if (task->number > 0L && task->unum == usrnum) {
               if (!cmd || task->cmd == cmd) {
                    return(i+1);
               }
               if (task->cmd == PKFIND
                && (lookup=getlkp(task->number)) != NULL
                && lookup->cmd == cmd) {
                    return(i+1);
               }
          }
     }
     return(0);
}

struct lookup *
getlkp(unsigned long task)         /* result of the search of a task       */
{
     struct pktque *que;

     if ((que=hldque(task)) != NULL) {
          return((struct lookup *)que->pkp);
     }
     return(NULL);
}

void
hangup(char *reason)               /* hang up a link                       */
{
     if (islink(usrnum,0) && usrptr->substt != DISCON) {
          usrptr->substt=DISCON;
          btulok(usrnum,1);
          btucli(usrnum);
          btuclo(usrnum);
          btucls(usrnum);
          btuinj(usrnum,1);
          if (iluser->sesnum > 0) {
               sesend(iluser->sesnum,reason);
          }
          else {
               shocst("IL: Disconnecting...","%.62s",reason);
          }
     }
}

void
clrilu(void)                       /* clear the record of the current user */
{
     setmem(iluser,sizeof(struct iluser),0);
}

int
cntlnk(int unum)                   /* systems, not counting that link      */
{
     int i,count;

     count=0;
     for (i=0 ; i < nterms ; i++) {
          if (i != unum && islink(i,2)) {
               count+=othil->nlinks;
          }
     }
     return(count);
}

int
cntusr(int unum)                   /* users, not counting that link        */
{
     int i,count;

     count=0;
     for (i=0 ; i < nterms ; i++) {
          if (i != unum) {
               if (islink(i,2)) {
                    count+=othil->nusers;
               }
               else if (inilnk(i,0)) {
                    count++;
               }
          }
     }
     return(count);
}

int
cnthre(void)                       /* users in the conference here         */
{
     int i,count;

     count=0;
     for (i=0 ; i < nterms ; i++) {
          if (inilnk(i,0)) {
               count++;
          }
     }
     return(count);
}

char *
tvnode(void)                       /* text variable: this system           */
{
     return(mynode);
}

char *
tvnlnk(void)                       /* text variable: number of systems     */
{
     int count;

     if ((count=cntlnk(-1)) > 0) {
          count++;
     }
     return(strf("%d",count));
}

char *
tvnusr(void)                       /* text variable: users in conference   */
{
     return(strf("%d",cntusr(-1)));
}

char *
tvchnn(void)                       /* text variable: channel               */
{
     return(iluser->chan);
}

char *
tvchnt(void)                       /* text variable: type of the channel   */
{
     if (isprv(iluser->chan)) {
          return(pvtchs);
     }
     return(pubchs);
}

char *
tvbnid(void)                       /* text variable: Node-ID of a system   */
{
     return(bbsinf.node);
}

char *
tvbnam(void)                       /* text variable: its name              */
{
     return(bbsinf.name);
}

char *
tvbcty(void)                       /* text variable: its city              */
{
     return(bbsinf.city);
}

char *
tvbsvd(void)                       /* text variable: its description       */
{
     return(bbsinf.svcdsc);
}

char *
tvbnlu(void)                       /* text variable: its users on-line     */
{
     return(strf("%d",bbsinf.nusers));
}

char *
tvbncu(void)                       /* text variable: users in conference   */
{
     return(strf("%d",bbsinf.ncnfus));
}

char *
tvbntm(void)                       /* text variable: its lines             */
{
     return(strf("%d",bbsinf.nlines));
}

char *
tvbmlk(void)                       /* text variable: minutes linked        */
{
     if (bbsinf.contim < 0L) {
          return("N/A");
     }
     return(strf("%lu",bbsinf.contim/60L));
}

char *
tvbctm(void)                       /* text variable: time linked           */
{
     if (bbsinf.contim < 0L) {
          return("N/A");
     }
     return(mmss(bbsinf.contim));
}

char *
tvunid(void)                       /* text variable: system of a user      */
{
     return(usrinf.node);
}

char *
tvuuid(void)                       /* text variable: User-ID               */
{
     return(usrinf.userid);
}

char *
tvunam(void)                       /* text variable: name                  */
{
     return(usrinf.name);
}

char *
tvucty(void)                       /* text variable: city                  */
{
     return(usrinf.city);
}

char *
tvuchn(void)                       /* text variable: channel               */
{
     if (isprv(usrinf.chan)) {
          return(pvtchs);
     }
     return(usrinf.chan);
}

char *
tvusex(void)                       /* text variable: sex                   */
{
     return(strf("%c",toupper(usrinf.sex)));
}

char *
tvuage(void)                       /* text variable: age                   */
{
     return(strf("%d",usrinf.age));
}

char *
tvubrt(void)                       /* text variable: baud rate             */
{
     return(strf("%u",usrinf.baud));
}

char *
tvumol(void)                       /* text variable: minutes on-line       */
{
     return(strf("%d",usrinf.minuts/4));
}

char *
tvuctm(void)                       /* text variable: time on-line          */
{
     return(mmss(15L*usrinf.minuts));
}

char *
tvucls(void)                       /* text variable: class                 */
{
     return(usrinf.class);
}

char *
tvuloc(void)                       /* text variable: where on the BBS      */
{
     return(usrinf.loc);
}

char *
tvunod(void)                       /* text variable: user@system           */
{
     atnode=&usrinf;
     return(useran());
}

char *
tvonod(void)                       /* text variable: other user@system     */
{
     atnode=&othinf;
     return(useran());
}

char *
useran(void)                       /* user at atnode, and the system       */
{
     if (atnode->node == NULL || sameas(mynode,atnode->node)) {
          return(atnode->userid);
     }
     return(strf(uidtmp,atnode->userid,atnode->node));
}

char *
tvcmdw(void)                       /* text variable: command word          */
{
     return(strupr(strf(curcmd->word)));
}

void
ilstat(void)                       /* status of a channel                  */
{
     setmbk(ilmsg);
     setusr(usrnum);
     switch (status) {
     case OUTMT:
          if (usrptr->substt == HLPFSDL2) {
               btuoes(usrnum,0);
               prpfsd(SEDFSDL2,0);
               gofsd();
               outprf(usrnum);
               return;
          }
          break;
     case CYCLE:
          switch (usrptr->substt) {
          case RDFILE:
               if (!shofil(&iluser->fp)) {
                    shomnu(issyso() ? SOPPMT : USRPMT);
                    outprf(usrnum);
               }
               return;
          case INCONF2:
               usrque();
               btuinj(usrnum,CYCLE);
               return;
          default:
               if (islink(usrnum,0)) {
                    linkcy();
                    return;
               }
          }
          break;
     case 35:
          if (insub(usrnum,SPXCON)) {
               usrptr->lcstat=LSSESTB;
               linkng();
               return;
          }
          break;
     case 77:
          if (insub(usrnum,X25CON)) {
               linkng();
               return;
          }
          break;
     default:
          if (!isuidc(usaptr->userid[0])) {
               ilhang();
               rstchn();
               return;
          }
     }
     dfsthn();
}

int
insub(                            /* is this user at that substate?       */
int unum,
int substt)
{
     if (user[unum].state == ilstt && user[unum].substt == substt) {
          return(1);
     }
     return(0);
}

void
ilhang(void)                       /* user or link hangs up                */
{
     unsigned long minuts;

     usrptr->flags&=~CONCEX;
     setmbk(ilmsg);
     setusr(usrnum);
     clsfil(&iluser->fp);
     btuclo(usrnum);
     if (inilnk(usrnum,0)) {
          cncall();
          xcmd();
     }
     else {
          if (islink(usrnum,0)) {
               usrptr->substt=DISCON;
               if (iluser->node[0] != '\0') {
                    minuts=iluser->contim/60L;
                    shocst("IL: Node disconnected",
                           "Node-ID: %-6.6s   Connect time (HH:MM): %d:%02d",
                           iluser->node,(int)(minuts/60L),(int)(minuts%60L));
                    tellnd(iluser->node,PKUNLK);
               }
          }
          clrusr();
     }
     clrilu();
     if (usrnum == dbgusr) {
          dbglvl=0;
          dbgusr=-1;
     }
}

void
savses(void)                       /* save the auto-sessions               */
{
     setbtv(ilbtv);
     getbtv(NULL,NULL,0,12);
     updbtv(sesfil);
     rstbtv();
}

void
ilfin(void)                        /* shutdown                             */
{
     if (logfil != NULL) {
          fclose(logfil);
          logfil=NULL;
     }
     clsact();
     savses();
     clsmsg(ilmsg);
     clsbtv(ilbtv);
}
