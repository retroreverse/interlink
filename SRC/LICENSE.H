/***************************************************************************
 *                                                                         *
 *   LICENSE.H                                                             *
 *                                                                         *
 *   Constants of the activation check (LOGUTL.C).                         *
 *   They stand in a file of their own so that they can be left out of a   *
 *   published copy.  Do not publish or commit this file.                  *
 *                                                                         *
 ***************************************************************************/

#ifndef __LICENSE_H
#define __LICENSE_H

#define ACTKEY     149             /* key of the old hash */
#define ACTPROD    187146520L      /* number of this product */
#define ACTVER0    0               /* versions that a code can activate */
#define ACTVER1    2               
#define ACTVER2    8               
#define CODDIV     26              /* letters of an activation code */
#define CODBAS     'A'             /* the first of them */
#define CODBAD1    'I'             /* letters not used, and what stands for them */
#define CODGOOD1   'J'             
#define CODBAD2    'O'             
#define CODGOOD2   'P'             
#define HSHEND     '.'             /* the name ends here */
#define DFTBASE    112256L         /* the serial number that needs no code */
#define DFTLESS    12092L          
#define RNDWARM    4294967295L     /* first use of the random numbers */

#endif
