/***************************************************************************
 *                                                                         *
 *   ILINK.H                                                               *
 *                                                                         *
 *   InterLink: conference and paging link between Major BBS systems.      *
 *                                                                         *
 ***************************************************************************/

#ifndef __ILINK_H
#define __ILINK_H

#define NODSIZ 7                   /* size of a Node-ID                    */
#define CHNSIZ 18                  /* size of a conference channel name    */
#define TELSIZ 25                  /* size of a phone number or address    */
#define NUMSES 9                   /* number of auto-sessions              */
#define NUMCMD 20                  /* number of slash commands             */
#define NODMAX 100                 /* nodes remembered                     */
#define PDTSIZ 512                 /* data of a packet                     */
#define FLPSIZ 32                  /* front of a packet, before the data   */
#define PKTSIZ (FLPSIZ+PDTSIZ)     /* a whole packet                       */
#define CHBYTS 32                  /* bytes in a set of 256 channels       */

                                   /* packet types                         */
#define PKNEGO 0                   /*   refusal of a link                  */
#define PKRESP 1                   /*   response to a request              */
#define PKHELO 2                   /*   first packet of the caller         */
#define PKINFO 3                   /*   this node's version and counts     */
#define PKSCAN 4                   /*   who is on my channel?              */
#define PKNETS 5                   /*   list of systems                    */
#define PKNETD 6                   /*   details of one system              */
#define PKCHAN 7                   /*   list the users of a channel        */
#define PKLINK 8                   /*   a system was linked                */
#define PKUNLK 9                   /*   a system was disconnected          */
#define PKUSIN 10                  /*   a user came in                     */
#define PKUSUT 11                  /*   a user went out                    */
#define PKTEXT 12                  /*   conference message                 */
#define PKWHIS 13                  /*   whisper                            */
#define PKFIND 14                  /*   look for a user                    */
#define PKCHLV 15                  /*   user leaves a channel              */
#define PKCHJN 16                  /*   user joins a channel               */
#define PKUSRS 17                  /*   list all users of a system         */
#define PKPAGE 18                  /*   page a user                        */
#define PKPGMS 19                  /*   page a user, with a message        */
#define PKREGI 20                  /*   look in the Registry of Users      */
#define PKACTN 21                  /*   action word                        */
#define PKSQUE 22                  /*   squelch a user                     */
#define PKPING 23                  /*   time the way to each system        */

                                   /* packet flags                         */
#define PFLAST 1                   /*   last response of this system       */
#define PFNONE 2                   /*   no way to the system               */
#define PFDATA 4                   /*   bad data                           */
#define PFVERS 8                   /*   wrong version                      */
#define PFDUPE 16                  /*   Node-ID is already in use          */
#define PFBLKD 32                  /*   Node-ID is blocked                 */
#define PFABRT 64                  /*   request timed out                  */

struct packet {                    /* packet between two systems           */
     unsigned long hashv;          /*   hash of all that follows           */
     unsigned long pktnum;         /*   number of the packet on this link  */
     char tonode[NODSIZ];          /*   to this system ("" for all)        */
     char frnode[NODSIZ];          /*   from this system                   */
     int cmd;                      /*   type of the packet                 */
     unsigned long task;           /*   task that wants the responses      */
     int flags;                    /*   packet flags                       */
     int datlen;                   /*   length of the data                 */
     char data[PDTSIZ];            /*   data                               */
};

#define QFHOLD 1                   /* held for a task                      */
#define QFTASK 2                   /* last response for a task             */

struct pktque {                    /* packet waiting to go out             */
     unsigned long number;         /*   number of this entry               */
     unsigned long task;           /*   task it belongs to                 */
     struct packet *pkp;           /*   the packet                         */
     char chans[CHBYTS];           /*   channels that still have to get it */
     int flags;                    /*   queue flags                        */
};

#define TFRESP 1                   /* there was a response                 */
#define TFNODE 2                   /* the request went to one system       */

struct task {                      /* request waiting for its responses    */
     unsigned long orgnum;         /*   number when it was made            */
     int unum;                     /*   user number that asked             */
     unsigned long number;         /*   number, 0 when done                */
     int cmd;                      /*   type of the request                */
     unsigned long client;         /*   task of the system that asked us   */
     int age;                      /*   seconds since the last response    */
     int count;                    /*   lines or users counted             */
     char chans[CHBYTS];           /*   links that still have to respond   */
     union {
          char text[40];           /*   channel, or last user and node     */
          long start;              /*   clock() when a ping was sent       */
     } info;
     int flags;                    /*   task flags                         */
};

                                   /* control characters of the link       */
#define ILACK 1                    /*   packet was good                    */
#define ILNAK 2                    /*   send the packet again              */
#define ILSTX 3                    /*   lead-in of a packet                */

                                   /* states of the link protocol          */
#define IOIDLE 0                   /*   nothing going on                   */
#define IOSENT 1                   /*   waiting for ACK or NAK             */
#define IOLEAD 2                   /*   receiving the lead-in              */
#define IODATA 3                   /*   receiving the packet               */

#define EREXIT 1                   /* on the way out of the module         */
#define ERLINK 2                   /* channel is a link                    */
#define ERCALL 4                   /* the other system called us           */
#define ERINVI 8                   /* user has gone invisible              */
#define ERPKTC 16                  /* packet came where an ACK should be   */
#define ERCONC 32                  /* commands were concatenated           */
#define ERWAIT 64                  /* script is waiting for a text         */
#define ERFOUN 128                 /* the text has come                    */
#define ERTIME 256                 /* no response to the last packet       */
#define ERSQUE 512                 /* user has been squelched              */
#define ERSYSO 1024                /* conference sysop                     */
#define ER7BIT 2048                /* link has seven data bits             */

struct iluser {                    /* what we know of a user or a link     */
     char node[NODSIZ];            /*   Node-ID at the other end           */
     int nlinks;                   /*   systems behind this link           */
     int nusers;                   /*   users behind this link             */
     unsigned long sndnum;         /*   number of the next packet to send  */
     unsigned long rcvnum;         /*   number of the last packet received */
     char ipbuf[PKTSIZ];           /*   input buffer                       */
     unsigned long sndque;         /*   queue entry on its way             */
     int ipbcnt;                   /*   bytes in the input buffer          */
     int ntries;                   /*   times the packet has been sent     */
     int iostt;                    /*   state of the link protocol         */
     int timer;                    /*   seconds left                       */
     unsigned long contim;         /*   seconds connected                  */
     char chan[CHNSIZ];            /*   conference channel                 */
     char spare[51];
     char whsuid[UIDSIZ];          /*   last user whispered to             */
     char whsnod[NODSIZ];          /*     and that user's system           */
     char dftopt;                  /*   default option of the prompt       */
     int cncstt;                   /*   menu where concatenation stopped   */
     int pfncnt;                   /*   profanity count                    */
     char phone[TELSIZ];           /*   phone number to dial               */
     char label[9];                /*   script label to go to              */
     FILE *fp;                     /*   script or help file                */
     int bits;                     /*   bits left over, 7-bit input        */
     char carry;                   /*     and their value                  */
     int nrecvd;                   /*   bytes received, 7-bit input        */
     int rawcnt;                   /*   raw bytes kept for the log         */
     char rawbuf[1088];            /*     and the bytes                    */
     unsigned long curtsk;         /*   task whose responses are on screen */
     int errcod;                   /*   reason to hang up                  */
     int sesnum;                   /*   auto-session, 0 for none           */
     int flags;                    /*   user and link flags                */
     char fsdans[1];               /*   full screen answers (more follow)  */
};

#define SFSCRP 1                   /* use a script file                    */
#define SFKEEP 2                   /* call back when the link is lost      */
#define SFDIAL 4                   /* on the way to a link                 */

struct autoses {                   /* auto-session                         */
     char name[UIDSIZ];            /*   name or notes                      */
     char phone[TELSIZ];           /*   phone number or address            */
     int lowchn;                   /*   first channel to dial with         */
     int hichn;                    /*   last channel to dial with          */
     int ntries;                   /*   times to try                       */
     int minuts;                   /*   minutes to stay, 0 for no limit    */
     char days[8];                 /*   X for each day of the week         */
     char hours[25];               /*   X for each hour                    */
     int countr;                   /*   tries or minutes left              */
     int flags;                    /*   session flags                      */
};

struct sesfil {                    /* record of LOGIL.DAT                  */
     char vers[10];                /*   version (key)                      */
     struct autoses ses[NUMSES];   /*   auto-sessions                      */
     char spare[108];
};

struct ilcmd {                     /* slash command                        */
     char *word;                   /*   the word                           */
     int sopcmd;                   /*   for sysops only?                   */
     int invsok;                   /*   can it be used while invisible?    */
     int anywhr;                   /*   can it be used all over the BBS?   */
     int (*rou)();                 /*   routine, returns 1, 0 or -1        */
     int hlpmsg;                   /*   help message                       */
};

struct nodinf {                    /* system on the network                */
     char node[NODSIZ];            /*   Node-ID                            */
     int unum;                     /*   link that leads there              */
};

struct person {                    /* user shown by the text variables     */
     char *node;                   /*   Node-ID                            */
     char *userid;                 /*   User-ID                            */
     char *name;                   /*   name                               */
     char *city;                   /*   city                               */
     char *chan;                   /*   conference channel                 */
     char *class;                  /*   class                              */
     char *loc;                    /*   where on the BBS                   */
     char sex;                     /*   sex                                */
     int age;                      /*   age                                */
     int minuts;                   /*   quarter minutes on-line            */
     unsigned baud;                /*   speed                              */
     long spare;
};

struct bbsinf {                    /* system shown by the text variables   */
     char *node;                   /*   Node-ID                            */
     char *name;                   /*   name                               */
     char *city;                   /*   city                               */
     char *svcdsc;                 /*   description of the service         */
     int nusers;                   /*   users on-line                      */
     int ncnfus;                   /*   users in conference                */
     int nlines;                   /*   lines                              */
     long contim;                  /*   seconds connected, -1=unknown      */
};

struct lookup {                    /* result of a search for a user        */
     int nfound;                   /*   users found                        */
     int length;                   /*   length of the name typed           */
     char userid[UIDSIZ];          /*   User-ID found                      */
     char node[NODSIZ];            /*     on this system                   */
     char sex;                     /*   sex                                */
     long flags;                   /*   user flags                         */
     int cmd;                      /*   what to do with the user           */
     char typed[UIDSIZ];           /*   name typed                         */
     char chan[CHNSIZ];            /*   conference channel                 */
     int cmdofs;                   /*   where in the input was the name?   */
     char input[446];              /*   input                              */
};

#define AFPRIV 2                   /* action is seen by one user only      */
#define AFSIMP 1                   /* simple action                        */
#define AFALL 4                    /* action is meant for everyone         */

struct action {                    /* record of GALACT.DAT                 */
     char list[16];                /*   list                               */
     char word[16];                /*   action word                        */
     char simple[300];             /*   text of the simple action          */
     char complx[300];             /*   text of the complex action         */
     char respns[300];             /*   response to the user               */
     int txtflg;                   /*   expects a text, not a User-ID?     */
     char key[16];                 /*   key required                       */
};

extern char mynode[];              /* Node-ID of this system               */
extern struct iluser *iluser;      /* record of the current user           */
extern struct person usrinf;       /* the user who does it                 */
extern struct person othinf;       /* the user something happens to        */
extern struct person *atnode;      /* user shown by useran()               */
extern struct packet *outpkp;      /* packet being made                    */

                                   /* ACTWRD.C                             */
void iniact(void);
int hdlact(void);
int fndact(char *word);
int isempt(char *text);
int hlpact(char *word);
void sndact(int flags,char *text,char *param);
void simact(void);
void cpxact(void);
void prvact(void);
char *expact(int flags,char *text,char *param);
char *pronou(char code,int flags);
int lstact(void);
char *actwrd(void);
void clsact(void);

                                   /* ILINK.C, used by ACTWRD.C            */
void cmdmsg(int msgnum);
int fndrmt(int cmd);
void putstr(char *text);
void putchr(char value);
void putint(int value);
int sndpkt(int mode,int unum,struct packet *pkp);
void bldpkt(char *node,int cmd,unsigned long task,int flags);
int isme(struct person *person);
char *useran(void);

#endif
